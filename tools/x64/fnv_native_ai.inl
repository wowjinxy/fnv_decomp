// PC manager: 008c71d0, 008c7290, 008c73a0, 008c78c0, 008c7990.
// A frame owns two tables of manual-reset events, not task or semaphore IDs.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <cstddef>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include "fnv_native_ai.h"
#include "fnv_native_havok_system.h"
#include "fnv_native_havok_memory.h"
#include "fnv_native_tasks.h"
#include "BSLinearTaskThread.h"

namespace FnvAI {
namespace {
struct Manager {
    BSLinearTaskThread* workers[3]{};
    std::atomic<int> stages[3]{};
    CountingSemaphore pending[3];
    HANDLE first[12]{};
    HANDLE second[8]{};
    HANDLE* events[2]{first, second};

    Manager() = default;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager() { DestroyThreads(); }
};
static_assert(offsetof(Manager, first) == (sizeof(void*) == 4 ? 0x3c : 0x70), "first milestones");
static_assert(offsetof(Manager, second) == (sizeof(void*) == 4 ? 0x6c : 0xd0), "second milestones");
static_assert(sizeof(Manager) == (sizeof(void*) == 4 ? 0x94 : 0x120), "AI manager");

std::atomic<bool> running{false};
std::atomic<bool> rendering{false};
std::atomic<unsigned> firstId{0};
CountingSemaphore renderDone;
// PC 008c9a80 / 008c9cf0: only the main thread publishes jobs, all before
// signaling. Workers claim a unique index; no pointer is packed in a word.
// Completion of every signaled worker is the barrier before batch reuse.
struct ActorBatch {
    BSLinearTaskThread* workers[3]{};
    unsigned count = 0;
    MobileObjectTaskletData* jobs[10]{};
    std::atomic<unsigned> next{0};
    unsigned size = 0;
    bool rendering = false;
};
static_assert(offsetof(ActorBatch, count) == 3 * sizeof(void*), "actor worker table");
ActorBatch actors;
Manager manager;

template<class F> void EachEvent(F action) {
    for (auto& h : manager.first)
        action(h);
    for (auto& h : manager.second)
        action(h);
}

HANDLE Event(unsigned worker, unsigned stage) {
    if (worker > 1 || stage >= (worker == 0 ? 12u : 8u))
        throw std::out_of_range("AI thread milestone");
    return manager.events[worker][stage];
}

void Require(BOOL ok, const char* what) {
    if (!ok)
        throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), what);
}
void Launch(BSLinearTaskThread& worker, unsigned cpu, const char* name) {
    worker.acknowledgeStartup = true;
    worker.Initialize(BSThread::LARGE_STACK_SIZE, name, false);
    worker.SetSchedulingPriority(cpu);
    worker.SetThreadPriority(THREAD_PRIORITY_NORMAL);
    // The worker publishes a startup completion only after OnStartup
    // succeeds. A failure exits the OS thread instead of hanging a peer.
    const HANDLE handles[] = {worker.completion.handle, worker.m_pThreadHandle};
    if (WaitForMultipleObjects(2, handles, FALSE, INFINITE) != WAIT_OBJECT_0)
        throw std::runtime_error("AI worker failed to initialize");
    InterlockedDecrement(&worker.completion.count);
}

void Join(BSLinearTaskThread* worker) {
    worker->stopping = true;
    worker->request.Signal();
    // The shutdown callback releases per-worker Havok state before the
    // last completion. Join the OS thread before deleting its semaphores.
    worker->completion.Wait();
    Require(WaitForSingleObject(worker->m_pThreadHandle, INFINITE) == WAIT_OBJECT_0, "AI join");
    delete worker;
}
}

void AttachWorker(hkMemoryRouter& router, void*& scratch, const char* name, int bytes) {
    auto* system = hkMemorySystem::GetMonitorStream();
    if (!system)
        throw std::logic_error("Havok memory system is not running");
    system->InitializeThreadRouter(&router, name, hkMemorySystem::Flags(1));
    if (hkBaseSystem_initThread(&router) != 0) {
        system->ThreadQuit(&router, hkMemorySystem::Flags(1));
        throw std::runtime_error("Could not attach the AI Havok router");
    }
    router.setTemp(router.m_heap);
    router.setSolver(router.m_heap);
    scratch = router.heap().blockAlloc(bytes);
    if (!scratch) {
        hkBaseSystem_quitThread();
        system->ThreadQuit(&router, hkMemorySystem::Flags(1));
        throw std::bad_alloc{};
    }
    FnvHavok::SetStackMemory(router.stack(), scratch, bytes);
    try {
        PrepareWorkerFiles();
    } catch (...) {
        DetachWorker(router, scratch, bytes);
        throw;
    }
}

void DetachWorker(hkMemoryRouter& router, void*& scratch, int bytes) {
    if (hkBaseSystem_quitThread() != 0)
        throw std::runtime_error("Could not detach the AI Havok router");
    router.heap().blockFree(scratch, bytes);
    scratch = nullptr;
    FnvHavok::SetStackMemory(router.stack(), nullptr, 0);
    hkMemorySystem::GetMonitorStream()->ThreadQuit(&router, hkMemorySystem::Flags(1));
}

namespace {
std::recursive_mutex worldUpdate;
}
WorldUpdateGuard::WorldUpdateGuard(bool enabled) : held(enabled) {
    if (held) worldUpdate.lock();
}
WorldUpdateGuard::~WorldUpdateGuard() {
    if (held) worldUpdate.unlock();
}

unsigned FirstThreadId() { return firstId.load(); }
bool Running() { return running.load(); }
bool MainRendering() { return rendering.load(); }
void SetMainRendering(bool value) {
    if (rendering.exchange(value) && !value)
        renderDone.Signal();
}
void WaitMainRendering() { renderDone.Wait(); }

void SetStage(unsigned worker, unsigned stage) {
    if (worker < 2)
        manager.stages[worker] = static_cast<int>(stage);
}
int CurrentStage(unsigned worker) {
    if (worker >= 2)
        return 0;
    auto* count = reinterpret_cast<volatile LONG*>(&manager.pending[worker].iCount);
    const unsigned stage = static_cast<unsigned>(manager.stages[worker].load());
    return static_cast<int>(stage + static_cast<unsigned>(InterlockedCompareExchange(count, 0, 0)));
}
void SignalStage(unsigned worker, unsigned stage) {
    if (worker < 2 && manager.workers[worker]) {
        SetStage(worker, stage);
        Require(SetEvent(Event(worker, stage)), "AI SetEvent");
    }
}
void WaitForStage(unsigned worker, unsigned stage) {
    Require(WaitForSingleObject(Event(worker, stage), INFINITE) == WAIT_OBJECT_0, "AI wait for stage");
}

// 008c7aa0: distinguish the main thread from the active queue consumer.
bool ShouldQueue3DTask(unsigned mainThread, bool threaded) {
    if (!threaded || !Running())
        return false;
    if (FnvTasks::ShouldQueueMore())
        return true;
    const auto caller = GetCurrentThreadId();
    // PC 008C7B1E/43/59 use unsigned comparisons on stage + pending.
    if (caller != mainThread) {
        if (MainRendering() || static_cast<unsigned>(CurrentStage(1)) < 6)
            return true;
    } else if (!MainRendering() && (static_cast<unsigned>(CurrentStage(0)) < 11 ||
                                   static_cast<unsigned>(CurrentStage(1)) < 7)) {
        return true;
    }
    const auto consumer = FnvTasks::ProcessingThread();
    return consumer && caller != consumer;
}

void StartThreads() {
    if (!manager.workers[0] || Running())
        throw std::logic_error("AI threads not ready for a new frame");
    EachEvent([](HANDLE& event) { Require(ResetEvent(event), "AI ResetEvent"); });
    SetStage(0, 0);
    SetStage(1, 0);
    running = true;
    for (auto* worker : manager.workers)
        if (worker)
            worker->request.Signal();
}

void WaitForThreads() {
    if (!Running())
        return;
    for (auto* worker : manager.workers)
        if (worker)
            worker->completion.Wait();
    running = false;
}

void DestroyThreads() {
    SetMainRendering(false);
    WaitForThreads();
    DestroyActorWorkers();
    for (auto*& worker : manager.workers) {
        if (!worker)
            continue;
        Join(worker);
        worker = nullptr;
    }
    EachEvent([](HANDLE& event) {
        if (event) {
            CloseHandle(event);
            event = nullptr;
        }
    });
    firstId = 0;
    while (renderDone.Test()) {}
}

void CreateWorkers(MakeWorker make, Task first, Task second, unsigned hw1, unsigned hw2) {
    if (manager.workers[0])
        return;
    if (!first || !make || !renderDone.hSemaphore)
        throw std::logic_error("Invalid AI worker setup");
    try {
        EachEvent([](HANDLE& event) {
            event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            Require(event != nullptr, "AI CreateEvent");
        });
        const auto add = [make](unsigned slot, Task task, unsigned cpu, const char* name) {
            std::unique_ptr<BSLinearTaskThread> worker(make(task));
            if (!worker)
                throw std::bad_alloc();
            Launch(*worker, cpu, name);
            manager.workers[slot] = worker.release();
        };
        add(0, first, hw1, second ? "AI Linear Task Thread 1" : "AI Linear Task Thread");
        if (second)
            add(1, second, hw2, "AI Linear Task Thread 2");
        firstId = manager.workers[0]->m_uiCreatedThreadId;
    } catch (...) {
        DestroyThreads();
        throw;
    }
}

namespace {

struct ActorWorker final : BSLinearTaskThread {
    explicit ActorWorker(unsigned index) : id(index) {}
    const unsigned id;
    hkMemoryRouter router;
    void* scratch = nullptr;

    void vfn_08() override { AttachWorker(router, scratch, "AITaskThread", 0x16800); }
    void vfn_0c() override { DetachWorker(router, scratch, 0x16800); }
    void vfn_10() override {
        for (;;) {
            const unsigned slot = actors.next.fetch_add(1);
            if (slot >= actors.size)
                return;
            ProcessActorJob(actors.jobs[slot], id);
        }
    }
};
}

void CreateActorWorkers() {
    if (actors.count == 3)
        return;
    try {
        for (unsigned id : {1u, 3u, 5u}) {
            auto worker = std::make_unique<ActorWorker>(id);
            Launch(*worker, id, "AI Task Thread");
            actors.workers[actors.count++] = worker.release();
        }
    } catch (...) {
        DestroyActorWorkers();
        throw;
    }
}

void WaitForActors() {
    if (!actors.rendering)
        return;
    actors.workers[2]->completion.Wait();
    actors.rendering = false;
}

void DestroyActorWorkers() {
    WaitForActors();
    while (actors.count) {
        auto*& worker = actors.workers[--actors.count];
        Join(worker);
        worker = nullptr;
    }
}

void DispatchActors(MobileObjectTaskletData* const* jobs, unsigned count, bool rendering) {
    if (actors.rendering)
        throw std::logic_error("Previous actor render batch not joined");
    if (!count)
        return;
    if (count > 10 || !jobs)
        throw std::invalid_argument("Invalid actor task batch");
    for (unsigned i = 0; i < count; ++i) {
        if (!jobs[i])
            throw std::invalid_argument("Missing actor task");
        actors.jobs[i] = jobs[i];
    }
    CreateActorWorkers();
    actors.size = count;
    actors.next = 0;
    if (rendering) {
        actors.workers[2]->request.Signal();
        actors.rendering = true;
    } else {
        for (auto* worker : actors.workers)
            worker->request.Signal();
        for (auto* worker : actors.workers)
            worker->completion.Wait();
    }
}
}
