// PC 0x00c3da50, 0x00442650, 0x00c44980. One file worker, a
// separate clone worker, and (on a multicore configuration) one helper
// sharing the caller's array task. No inherited 32-bit lock/queue storage.
#include "fnv_world_loading.h"
#include "fnv_setting_globals.h"
#include "fnv_native_allocator.h"
#include "fnv_model_loader.h"
#include "IOManager.h"
#include "QueuedFile.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <exception>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <utility>
#include <unordered_map>

IOManager* DAT_01202d98 = nullptr;
ModelLoader* g_modelLoader = nullptr;

namespace {
using Lock = std::unique_lock<std::mutex>;
using Guard = std::lock_guard<std::mutex>;
constexpr int all = IO_TASK_PRIORITY_IO_TASK_PRIORITY_LOWEST;
constexpr int normal = IO_TASK_PRIORITY_IO_TASK_PRIORITY_COUNT;

struct Context {
    int old;
    explicit Context(int value) : old(FnvMemory::SetContext(value)) {}
    ~Context() { FnvMemory::SetContext(old); }
};

class ParallelWorker {
    std::mutex mutex;
    std::condition_variable changed;
    bool stopping = false;
    struct Work {
        FnvStartup::WorkItem call;
        void* data;
        unsigned count;
        std::atomic<unsigned long long> next{0};
        std::exception_ptr error;
        bool finished = false;
        void Run() {
            for (unsigned long long i; (i = next.fetch_add(1)) < count; )
                call(data, static_cast<unsigned>(i));
        }
    };
    Work* slot = nullptr;
    std::thread thread;

    void Loop()
    {
        Lock lock(mutex);
        for (;;) {
            changed.wait(lock, [&] { return stopping || slot; });
            if (stopping)
                return;
            auto* task = slot;
            lock.unlock();
            try { task->Run(); }
            catch (...) { task->error = std::current_exception(); }
            lock.lock();
            task->finished = true;
            slot = nullptr;
            changed.notify_all();
        }
    }
public:
    ParallelWorker() : thread(&ParallelWorker::Loop, this) {}
    ~ParallelWorker()
    {
        { Guard lock(mutex); stopping = true; }
        changed.notify_all();
        thread.join();
    }

    void Run(FnvStartup::WorkItem call, void* data, unsigned count)
    {
        Work work{call, data, count};
        Lock lock(mutex);
        if (slot) {
            lock.unlock();
            return work.Run();
        }
        slot = &work;
        changed.notify_all();
        lock.unlock();
        std::exception_ptr failure;
        try { work.Run(); }
        catch (...) { failure = std::current_exception(); }
        lock.lock();
        changed.wait(lock, [&] { return work.finished; });
        if (failure || work.error)
            std::rethrow_exception(failure ? failure : work.error);
    }
};

struct ReleaseTask {
    void operator()(IOTask* task) const { task->BSTask_int64_DecRefCount(); }
};
using Ref = std::unique_ptr<IOTask, ReleaseTask>;
Ref Hold(IOTask* task)
{
    task->AcquireReference();
    return Ref(task);
}
using Queue = std::deque<Ref>;
auto Position(Queue& q, IOTask* task)
{
    return std::find_if(q.begin(), q.end(), [task](const Ref& item) { return item.get() == task; });
}
Ref Take(Queue& q)
{
    // The original buckets group by priority first and archive index
    // second. Prefer adjacent file offsets within the same archive.
    auto best = std::min_element(q.begin(), q.end(), [](const Ref& a, const Ref& b) {
        if (a->GetPriority() != b->GetPriority())
            return a->GetPriority() < b->GetPriority();
        return static_cast<unsigned long long>(a->Key) < static_cast<unsigned long long>(b->Key);
    });
    Ref result = std::move(*best);
    q.erase(best);
    return result;
}
}

struct IOManager::State {
    std::mutex mutex;
    std::condition_variable changed;
    Queue waiting, clones, finished, failed, post;
    std::unordered_map<IOTask*, FnvStartup::Clone> cloneCalls;
    IOTask* running[2]{};
    unsigned pauses = 0;
    int drain = normal;
    bool closing = false, canceling = false, updating = false;
    std::exception_ptr fault;
    std::unique_ptr<ParallelWorker> parallel;
    std::thread threads[2];

    unsigned Count(int priority = all) const
    {
        auto eligible = [priority](const Ref& task) { return task->GetPriority() <= priority; };
        unsigned count = 0;
        for (auto q : {&waiting, &clones, &finished, &failed, &post})
            count += static_cast<unsigned>(std::count_if(q->begin(), q->end(), eligible));
        for (auto* task : running)
            if (task && task->GetPriority() <= priority)
                ++count;
        return count;
    }

    State()
    {
        threads[0] = std::thread(&State::Run, this, 0);
        try { threads[1] = std::thread(&State::Run, this, 1); }
        catch (...) { Close(); throw; }
    }
    void RequestExit()
    {
        { Guard lock(mutex); closing = true; }
        changed.notify_all();
    }
    void Close()
    {
        RequestExit();
        for (auto& thread : threads)
            if (thread.joinable())
                thread.join();
    }
    ~State() { Close(); }

    void Run(unsigned lane)
    {
        auto& q = lane ? clones : waiting;
        Lock lock(mutex);
        for (;;)
        {
            changed.wait(lock, [&] { return closing || (!pauses && !canceling && !q.empty()); });
            if (closing)
                return;
            auto task = Take(q);
            auto clone = lane ? cloneCalls.extract(task.get()).mapped() : nullptr;
            running[lane] = task.get();
            task->eState = BS_TASK_STATE_RUNNING;
            lock.unlock();
            std::exception_ptr failure;
            bool needsPost = false;
            try
            {
                auto* file = dynamic_cast<QueuedFile*>(task.get());
                Context context(file ? static_cast<int>(file->eContext) : FnvMemory::Context());
                if (lane)
                    needsPost = clone(file);
                else
                    task->Run();
            }
            catch (...) { failure = std::current_exception(); }
            lock.lock();
            running[lane] = nullptr;
            if (failure) {
                if (!fault)
                    fault = failure;
                // Only the main thread can detach a failed task from its
                // owners. Until then Cancel must not consider it cleaned up.
                failed.push_back(std::move(task));
            } else if (task->eState == BS_TASK_STATE_CANCELED)
                finished.push_back(std::move(task));
            else if (!lane) {
                task->eState = BS_TASK_STATE_FINISHED;
                finished.push_back(std::move(task));
            } else {
                task->eState = BS_TASK_STATE_COMPLETED;
                if (needsPost)
                    post.push_back(std::move(task));
            }
            lock.unlock();
            task.reset();
            changed.notify_all();
            lock.lock();
        }
    }
};

IOManager::IOManager() : state(new State) {}
#if defined(_M_IX86)
bool IOManager::DrainingPriority() const
{
    Guard lock(state->mutex);
    return state->drain != normal;
}
void IOManager::RequestWorkerExit()
{
    // 00449030 -> 00442630 (clone), then 00877D30 (I/O). In this port
    // both workers are paused under the same lock and share the stop bit.
    // Leave pending references and the join to TES teardown.
    state->RequestExit();
}
#endif
IOManager::~IOManager()
{
    state->Close();
    CancelAllTasks();
    delete state;
}

bool IOManager::AddTask(IOTask* task)
{
    if (!task)
        return false;
    Guard lock(state->mutex);
    if (state->closing || state->canceling || task->GetPriority() > all ||
        task->eState != BS_TASK_STATE_PENDING ||
        Position(state->waiting, task) != state->waiting.end())
        return false;
    // PC 0x00c3de80. Subsequent eligible submissions join the active drain.
    if (state->drain != normal && task->GetPriority() <= state->drain)
        task->ChangePriority(0);
    task->GenerateKey();
    state->waiting.push_back(Hold(task));
    task->eState = BS_TASK_STATE_QUEUED;
    state->changed.notify_all();
    return true;
}

void IOManager::Post(IOTask* task)
{
    Guard lock(state->mutex);
    if (state->closing || state->canceling || task->eState == BS_TASK_STATE_CANCELED ||
        Position(state->post, task) != state->post.end())
        return;
    state->post.push_back(Hold(task));
    state->changed.notify_all();
}

void IOManager::AddClone(QueuedFile* task, FnvStartup::Clone clone)
{
    Guard lock(state->mutex);
    if (task && clone && !state->closing && !state->canceling &&
        task->eState != BS_TASK_STATE_CANCELED && state->cloneCalls.emplace(task, clone).second)
    {
        state->clones.push_back(Hold(task));
        state->changed.notify_all();
    }
}

void IOManager::Pause()
{
    Lock lock(state->mutex);
    ++state->pauses;
    state->changed.wait(lock, [&] { return !state->running[0] && !state->running[1]; });
}
void IOManager::IOManager_Resume()
{
    Guard lock(state->mutex);
    if (state->pauses && !--state->pauses)
        state->changed.notify_all();
}
void IOManager::Cancel(IOTask* task, void* owner)
{
    if (!task)
        return;
    auto keep = Hold(task);
    Pause();
    struct Resume { IOManager& io; ~Resume() { io.IOManager_Resume(); } } resume{*this};
    if (task->eState != BS_TASK_STATE_CANCELED)
        task->Cancel(task->eState, owner);
    if (task->eState == BS_TASK_STATE_CANCELED)
    {
        Guard lock(state->mutex);
        for (auto* q : {&state->waiting, &state->clones, &state->finished, &state->failed, &state->post})
        {
            auto it = Position(*q, task);
            if (it != q->end())
                q->erase(it);
        }
        state->cloneCalls.erase(task);
    }
}

// PC 0x00528870: background grid changes must not wait for active reads
// while trying to abandon work which has not yet started.
bool IOManager::TryCancel(IOTask* task)
{
    if (!task)
        return true;
    auto keep = Hold(task);
    BS_TASK_STATE previous;
    {
        Guard lock(state->mutex);
        previous = task->eState;
        if (previous == BS_TASK_STATE_CANCELED)
            return true;
        if (previous != BS_TASK_STATE_QUEUED && previous != BS_TASK_STATE_COMPLETED &&
            previous != BS_TASK_STATE_RUNNING)
            return false;
        // A running job is only removable once the worker has handed
        // its failure back. An actual in-flight read is not in this queue.
        auto& q = previous == BS_TASK_STATE_RUNNING ? state->failed :
            previous == BS_TASK_STATE_QUEUED ? state->waiting : state->post;
        auto it = Position(q, task);
        if (it == q.end())
            return false;
        q.erase(it);
        task->eState = BS_TASK_STATE_CANCELED;
    }
    task->Cancel(previous, nullptr);
    state->changed.notify_all();
    return true;
}

bool IOManager::ProcessReady(IOTask* task)
{
    Ref work;
    {
        Guard lock(state->mutex);
        auto it = Position(state->post, task);
        if (it == state->post.end() || task->eState != BS_TASK_STATE_COMPLETED)
            return false;
        work = std::move(*it);
        state->post.erase(it);
    }
    work->ProcessLoadedAnimIdle();
    return true;
}

void IOManager::CancelAllTasks()
{
    // 0x00448420, 0x00c3e380. Wait for both worker callbacks before
    // dropping parent links. Never destroy an engine object under the lock.
    Pause();
    Queue files, clones, finished, failed, post;
    {
        Guard lock(state->mutex);
        state->canceling = true;
        files.swap(state->waiting);
        clones.swap(state->clones);
        finished.swap(state->finished);
        failed.swap(state->failed);
        post.swap(state->post);
        state->cloneCalls.clear();
    }
    std::exception_ptr failure;
    for (auto* q : {&files, &clones, &finished, &failed, &post})
        for (auto& task : *q)
            if (task->eState != BS_TASK_STATE_CANCELED)
            {
                try { task->Cancel(task->eState, nullptr); }
                catch (...) { if (!failure) failure = std::current_exception(); }
            }
    {
        Guard lock(state->mutex);
        state->canceling = false;
        if (failure && !state->fault)
            state->fault = failure;
    }
    IOManager_Resume();
}

unsigned IOManager::Outstanding()
{
    Guard lock(state->mutex);
    return state->Count();
}
unsigned IOManager::QueuedCount()
{
    Guard lock(state->mutex);
    return static_cast<unsigned>(state->post.size());
}
unsigned IOManager::BackgroundCount()
{
    Guard lock(state->mutex);
    return state->Count() - static_cast<unsigned>(state->post.size());
}
int __fastcall GetBackgroundLoadingCount(IOManager* io) { return io ? io->BackgroundCount() : 0; }
int __fastcall GetPendingLoadingTaskCount(IOManager* io) { return io ? io->QueuedCount() : 0; }

bool IOManager::UpdateQueue()
{
    // PC 0x00c3dbf0: two frame budgets, an explicit non-reentrant
    // postprocess loop, and at least one dispatch even at a zero budget.
    if (state->updating)
        return true;
    state->updating = true;
    struct EndUpdate { bool& flag; ~EndUpdate() { flag = false; } } done{state->updating};
    const int budget = *(state->drain == normal ? g_01202da8 : g_01202db4).Int();
    const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(budget);
    do
    {
        Ref task;
        bool process, failed;
        {
            Guard lock(state->mutex);
            failed = !state->failed.empty();
            process = !failed && state->finished.empty();
            if (process && state->post.empty())
            {
                if (state->fault)
                    std::rethrow_exception(std::exchange(state->fault, nullptr));
                return true;
            }
            task = Take(failed ? state->failed : process ? state->post : state->finished);
        }
        if (failed || task->BSTask_int64_GetTaskCanceled())
        {
            task->Cancel(BS_TASK_STATE_RUNNING, nullptr);
            continue;
        }
        if (process)
            task->ProcessLoadedAnimIdle();
        else {
            task->Finish();
            Guard lock(state->mutex);
            if (task->eState == BS_TASK_STATE_FINISHED)
                task->eState = BS_TASK_STATE_COMPLETED;
        }
    } while (std::chrono::steady_clock::now() < end);
    return true;
}
void IOManager::RequeuePrioritiesToNewPriority(int oldPriority, int newPriority)
{
    if (newPriority < 0 || oldPriority <= newPriority)
        return;
    Guard lock(state->mutex);
    for (auto& task : state->waiting)
        if (task->GetPriority() <= oldPriority && task->GetPriority() > newPriority)
            task->ChangePriority(newPriority);
}
void IOManager::LoadQueuedPriority(int priority)
{
    if (priority < 0 || priority > all || state->updating)
        return;
    unsigned total;
    {
        Guard lock(state->mutex);
        if (state->drain != normal || state->pauses || state->closing)
            return;
        total = state->Count(priority);
        state->drain = priority;
    }
    struct Reset { State& s; ~Reset() { Guard lock(s.mutex); s.drain = normal; } } reset{*state};
    RequeuePrioritiesToNewPriority(priority, 0);
    for (;;)
    {
        UpdateQueue();
        Lock lock(state->mutex);
        if (state->closing)
            return; // Queued work cannot finish once both workers exit.
        unsigned left = state->Count(priority);
        if (!left && !state->fault)
            break;
        total = (std::max)(total, left);
        if (m_progressFn && total)
        {
            lock.unlock();
            m_progressFn(100.0f * (total - left) / total);
            lock.lock();
        }
        state->changed.wait_for(lock, std::chrono::milliseconds(5), [&] {
            return !state->finished.empty() || !state->failed.empty() || !state->post.empty() ||
                   state->closing || state->fault || !state->Count(priority);
        });
    }
    if (m_progressFn && total)
        m_progressFn(100.0f);
}
void IOManager::IOManager_LoadAllQueuedPriorities() { LoadQueuedPriority(all); }
void IOManager::StartParallelWorker() { state->parallel = std::make_unique<ParallelWorker>(); }
void IOManager::ParallelFor(unsigned n, void (*fn)(void*, unsigned), void* data)
{
    if (!fn || !n)
        return;
    if (state->parallel)
        state->parallel->Run(fn, data, n);
    else
        for (unsigned i = 0; i < n; ++i)
            fn(data, i);
}

namespace FnvStartup {
void StartWorldLoadingServices(bool parallel)
{
    if (DAT_01202d98 || g_modelLoader)
        throw std::logic_error("world loading services already started");
    auto io = std::make_unique<IOManager>();
    auto models = std::make_unique<ModelLoader>();
    if (parallel)
        io->StartParallelWorker();
    g_modelLoader = models.release();
    DAT_01202d98 = io.release();
}
void StopWorldLoadingServices()
{
    // Stop all producers before destroying their model cache.
    delete DAT_01202d98;
    DAT_01202d98 = nullptr;
    delete g_modelLoader;
    g_modelLoader = nullptr;
}
void LoadAllQueuedPriorities()
{
    if (!DAT_01202d98)
        throw std::logic_error("world loading services not started");
    DAT_01202d98->IOManager_LoadAllQueuedPriorities();
}
bool UpdateWorldLoading() { return !DAT_01202d98 || DAT_01202d98->UpdateQueue(); }
void CancelWorldFiles() { if (g_modelLoader) g_modelLoader->CancelAllFiles_00448420(); }
void PauseWorldLoading() { if (DAT_01202d98) DAT_01202d98->Pause(); }
void ResumeWorldLoading() { if (DAT_01202d98) DAT_01202d98->IOManager_Resume(); }
#if defined(_M_IX86)
void RequestWorldLoadingExit()
{
    DAT_01202d98->RequestWorkerExit();
}
#endif
void ParallelFor(unsigned n, WorkItem fn, void* data)
{
    if (DAT_01202d98)
        DAT_01202d98->ParallelFor(n, fn, data);
    else if (fn)
        for (unsigned i = 0; i < n; ++i)
            fn(data, i);
}
void QueueBackgroundClone(QueuedFile* task, Clone clone)
{
    if (!DAT_01202d98)
        throw std::logic_error("clone before world startup");
    DAT_01202d98->AddClone(task, clone);
}
}
