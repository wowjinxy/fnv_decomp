// Use the real AI worker, scheduler, allocator, TLS router and queue predicate.
// Only the file-preparation and per-frame game callbacks are test probes.
#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_native_process_array.inl"
#include "fnv_native_actor_cache.h"
#include "fnv_native_ai.h"
#include "fnv_native_actor_messages.inl"
#include "fnv_native_task_interface.h"
#include "fnv_native_media_threads.h"
#include "fnv_native_allocator.h"
#include "fnv_native_havok_system.h"
#include "AILinearTaskThread.h"
#include "BSWin32TaskletManager.h"
#include "BSWin32TaskletData.h"
#include "BSTaskletManagerCallback.h"
#include "fnv_native_paths.h"
#include "fnv_native_obstacle_batch.h"
#include <windows.h>
#include <atomic>
#include <thread>
#include <stdexcept>
#include <cstdio>
#include <cstdlib>

#define CHECK(x) do { if (!(x)) { \
    std::fprintf(stderr, "AI test line %d: %s failed\n", __LINE__, #x); \
    std::exit(1); \
} } while (false)

namespace {
using namespace FnvAI;
unsigned mainId;
std::atomic<int> prepared{0}, firstFrames{0}, secondFrames{0}, finished{0};
bool injectFailure;
void* stacks[2];
int recorded;

BSLinearTaskThread* Make(Task callback) { return new AILinearTaskThread(callback); }

void CheckWorker(unsigned slot) {
    auto* router = hkMemoryRouter::getInstancePtr();
    CHECK(router && router->stack().m_start.val() == stacks[slot]);
    CHECK(GetCurrentThreadId() != mainId);
    CHECK((FirstThreadId() == GetCurrentThreadId()) == (slot == 0));
    CHECK(Running());
    if (slot == 0)
        TaskQueueInterface::GetInstance()->ProcessPackedTask(FnvTasks::Make(1, stacks[slot]));
}

void Combined() {
    CheckWorker(0);
    CHECK(ShouldQueue3DTask(mainId, true));
    ++firstFrames;
    SignalStage(0, 1);
    SetStage(1, 6);
    WaitMainRendering();
    CHECK(!MainRendering());
    SetStage(0, 11);
    SetStage(1, 7);
    ++finished;
}

void First() {
    CheckWorker(0);
    ++firstFrames;
    SignalStage(0, 1);
    WaitForStage(1, 3);
    CHECK(firstFrames == secondFrames);
    SignalStage(0, 8);
    WaitForStage(1, 7);
    WaitMainRendering();
    CHECK(!MainRendering());
    SignalStage(0, 11);
    ++finished;
}

void Second() {
    CheckWorker(1);
    WaitForStage(0, 1);
    CHECK(firstFrames == ++secondFrames);
    SignalStage(1, 3);
    WaitForStage(0, 8);
    SignalStage(1, 7);
    WaitForStage(0, 11);
}

void CheckStopped() {
    CHECK(!FirstThreadId() && !Running() && !MainRendering());
    CHECK(!hkMemoryRouter::getInstancePtr());
    for (auto*& stack : stacks) {
        if (stack && FnvMemory::Size(stack))
            std::fprintf(stderr, "retained %zu bytes after %d file preparations and %d frames\n",
                         FnvMemory::Size(stack), prepared.load(), finished.load());
        CHECK(!stack || !FnvMemory::Size(stack));
        stack = nullptr;
    }
    DestroyThreads();
}

// Probe 008C7AA0 without queued work masking the worker-stage checks.
void GateWorker() {
    CHECK(MainRendering() && ShouldQueue3DTask(mainId, true));
    SignalStage(0, 1);
    WaitMainRendering();
    SetStage(1, 5);
    CHECK(ShouldQueue3DTask(mainId, true));
    SetStage(1, 6);
    CHECK(!ShouldQueue3DTask(mainId, true));
    SetStage(1, 0xffffffffu);
    CHECK(!ShouldQueue3DTask(mainId, true));
    SignalStage(0, 11);
}

void QueueGate() {
    FnvTasks::MainQueues queues;
    queues.Start();
    prepared = 0;
    CreateWorkers(Make, GateWorker, nullptr, 3, 4);
    SetMainRendering(true);
    StartThreads();
    WaitForStage(0, 1);
    CHECK(!ShouldQueue3DTask(mainId, true));
    SetMainRendering(false);
    WaitForStage(0, 11);
    CHECK(!ShouldQueue3DTask(mainId, true));
    SetStage(1, 6);
    CHECK(ShouldQueue3DTask(mainId, true));
    SetStage(1, 7);
    SetStage(0, 10);
    CHECK(ShouldQueue3DTask(mainId, true));
    SetStage(0, 11);
    CHECK(!ShouldQueue3DTask(mainId, true));
    auto* queue = TaskQueueInterface::GetInstance();
    queue->ProcessPackedTask(FnvTasks::Make(2));
    CHECK(ShouldQueue3DTask(mainId, true));
    FnvTasks::EndInput();
    FnvTasks::ProcessPrimary();
    FnvTasks::BeginInput();
    CHECK(!ShouldQueue3DTask(mainId, true));
    DestroyThreads();
    CheckStopped();
}

void Frames(bool split) {
    FnvTasks::MainQueues queues;
    queues.Start();
    recorded = 0;
    prepared = firstFrames = secondFrames = finished = 0;
    CreateWorkers(Make, split ? First : Combined, split ? Second : nullptr, 3, 4);
    CHECK(prepared == (split ? 2 : 1));
    CHECK(!Running() && !ShouldQueue3DTask(mainId, true));
    for (int n = 1; n <= 64; ++n) {
        SetMainRendering(true);
        StartThreads();
        WaitForStage(0, 1);
        CHECK(firstFrames == n && Running());
        CHECK(ShouldQueue3DTask(mainId, true));
        CHECK(!ShouldQueue3DTask(mainId, false));
        CHECK(finished == n - 1);
        SetMainRendering(false);
        SetMainRendering(false); // the falling edge must release exactly once
        WaitForThreads();
        FnvTasks::EndInput();
        FnvTasks::ProcessPrimary();
        FnvTasks::BeginInput();
        FnvTasks::EndSecondaryInput();
        FnvTasks::ProcessSecondary();
        FnvTasks::BeginSecondaryInput();
        CHECK(recorded == n);
        CHECK(!Running() && firstFrames == n && finished == n);
        CHECK(secondFrames == (split ? n : 0));
        CHECK(CurrentStage(0) == 11 && CurrentStage(1) == 7);
    }
    // Closing mid-frame must wake the rendering waiter before joining workers.
    SetMainRendering(true);
    StartThreads();
    WaitForStage(0, 1);
    DestroyThreads();
    CHECK(finished == 65);
    CHECK(recorded == 64);
    CheckStopped();
}
}

void TaskQueueInterface::TaskUnpackFunc(const BSPackedTask& task) {
    CHECK(GetCurrentThreadId() == mainId);
    if (task.m_akPackedTaskVariantData[0].iData == 2) {
        CHECK(FnvTasks::ProcessingThread() == mainId);
        CHECK(!ShouldQueue3DTask(mainId, true));
        std::thread other([] { CHECK(ShouldQueue3DTask(mainId, true)); });
        other.join();
        return;
    }
    CHECK(task.m_akPackedTaskVariantData[0].iData == 1);
    CHECK(task.m_akPackedTaskVariantData[1].pData == stacks[0]);
    ++recorded;
}

// The worker test supplies the opaque actor job callback, not the AI
// simulation. Keep full pointers, including the upper bits on Win64.
namespace {
struct ProbeJob { std::atomic<unsigned> hits{0}; };
ProbeJob actorJobs[10];
MobileObjectTaskletData* batch[10];
std::atomic<unsigned> actorStarted{0};
void* actorStacks[3]{};
bool testingActors = false;
bool renderingActors = false;
MessageQueue* activeQueues[3]{};
std::atomic<unsigned> workersAtBarrier{0};
}

void FnvAI::ProcessActorJob(MobileObjectTaskletData* job, unsigned id) {
    CHECK(id == 1 || id == 3 || id == 5);
    CHECK(!renderingActors || id == 5);
    CHECK(GetCurrentThreadId() != mainId);
    auto* router = hkMemoryRouter::getInstancePtr();
    CHECK(router && router->stack().m_start.val() == actorStacks[id / 2]);
    for (unsigned i = 0; i < 10; ++i) {
        if (job == batch[i]) {
            if (i < 3 && activeQueues[i]) {
                // Force three simultaneous consumers. One fast worker must
                // not drain the entire batch before the others wake up.
                workersAtBarrier.fetch_or(1u << (id / 2));
                while (workersAtBarrier.load() != 7)
                    std::this_thread::yield();
                Message msg;
                for (unsigned n = 0; n < 1024; ++n) {
                    CHECK(activeQueues[i]->Pop(msg));
                    CHECK(msg.eType == Message::START && msg.uiObjectCount == 1024 * i + n);
                }
                CHECK(!activeQueues[i]->TryPop(msg));
            }
            ++actorJobs[i].hits;
            return;
        }
    }
    CHECK(false);
}

static void WorldLock() {
    std::atomic<bool> started{false}, entered{false};
    std::thread other;
    {
        WorldUpdateGuard outer(true);
        {
            WorldUpdateGuard nested(true);
            other = std::thread([&]() {
                WorldUpdateGuard single(false);
                started = true;
                WorldUpdateGuard inner(true);
                entered = true;
            });
            while (!started)
                std::this_thread::yield();
            CHECK(!entered);
        }
        CHECK(!entered);
    }
    other.join();
    CHECK(entered);
    std::puts("World: recursive update lock, single-thread bypass and release passed");
}

static void Messages() {
    BSTStaticFreeList<MobileObjectTaskletContext, 4096> pool;
    using Queue = BSTCommonLLMessageQueue<MobileObjectTaskletContext>;
    using Msg = MobileObjectTaskletContext;
    Queue a(&pool);
    Msg out;
    CHECK(!a.TryPop(out));
    {
        Queue b(&pool);
        for (unsigned i = 0; i < 4096; ++i)
            CHECK((i % 2 ? a : b).TryPush(Msg(i)));
        CHECK(!a.TryPush(Msg()));
        CHECK(!b.TryPush(Msg()));
    }
    for (unsigned i = 1; i < 4096; i += 2) {
        CHECK(a.Pop(out));
        CHECK(out.eType == Msg::START && out.uiObjectCount == i && !out.pObject);
    }
    CHECK(!a.TryPop(out));
    auto* tag = reinterpret_cast<MobileObject*>(&pool);
    CHECK(a.Push(Msg(tag)));
    CHECK(a.Push(Msg()));
    CHECK(a.Pop(out) && out.eType == Msg::EXECUTE && out.pObject == tag);
    CHECK(a.Pop(out) && out.eType == Msg::END && !out.pObject);
    for (unsigned i = 0; i < 4096; ++i)
        CHECK(a.Push(Msg(i)));
    CHECK(!a.TryPush(Msg()));
    std::puts("Actor messages: 4096 nodes, FIFO, pointer roundtrip, destructor drain and refill passed");
}

static void ConcurrentMessages() {
    BSTStaticFreeList<Message, 4096> pool;
    MessageQueue first(&pool), second(&pool), third(&pool);
    activeQueues[0] = &first;
    activeQueues[1] = &second;
    activeQueues[2] = &third;
    for (unsigned n = 0; n < 1024; ++n)
        for (unsigned i = 0; i < 3; ++i)
            CHECK(activeQueues[i]->Push(Message(1024 * i + n)));
    DispatchActors(batch, 3, false);
    CHECK(workersAtBarrier == 7);
    for (unsigned i = 0; i < 3; ++i) {
        activeQueues[i] = nullptr;
        CHECK(actorJobs[i].hits.exchange(0) == 1);
    }
    for (unsigned i = 0; i < 4096; ++i)
        CHECK(first.Push(Message(i)));
    CHECK(!first.TryPush(Message()));
    std::puts("Actors: 3072 concurrent message returns, three distinct workers, full refill passed");
}

static void Actors() {
    testingActors = true;
    injectFailure = true;
    try {
        CreateActorWorkers();
        CHECK(false);
    } catch (const std::runtime_error&) {
        CHECK(actorStarted == 2);
    }
    DestroyActorWorkers();
    for (auto* p : actorStacks)
        CHECK(!p || FnvMemory::Size(p) == 0);
    injectFailure = false;
    actorStarted = 0;
    for (unsigned i = 0; i < 10; ++i)
        batch[i] = reinterpret_cast<MobileObjectTaskletData*>(&actorJobs[i]);
    CreateActorWorkers();
    CreateActorWorkers();
    CHECK(actorStarted == 3);
    ConcurrentMessages();
    try {
        DispatchActors(batch, 11, false);
        CHECK(false);
    } catch (const std::invalid_argument&) {}
    for (unsigned frame = 1; frame <= 64; ++frame) {
        renderingActors = false;
        DispatchActors(batch, 10, false);
        renderingActors = true;
        DispatchActors(batch, 2, true);
        try {
            DispatchActors(batch, 1, false);
            CHECK(false);
        } catch (const std::logic_error&) {}
        if (frame == 64)
            DestroyThreads();
        else
            WaitForActors();
        for (unsigned i = 0; i < 10; ++i)
            CHECK(actorJobs[i].hits == (i < 2 ? 2 * frame : frame));
    }
    for (auto* p : actorStacks)
        CHECK(FnvMemory::Size(p) == 0);
    testingActors = false;
    std::puts("Actors: 640 batch + 128 render jobs, rollback, drain, overlap and capacity checks passed");
}

void FnvAI::PrepareWorkerFiles() {
    if (testingActors) {
        const unsigned index = actorStarted++;
        CHECK(index < 3);
        auto* router = hkMemoryRouter::getInstancePtr();
        CHECK(router && router->stack().m_start.val());
        actorStacks[index] = router->stack().m_start.val();
        CHECK(FnvMemory::Size(actorStacks[index]) >= 0x16800);
        if (index == 1 && injectFailure)
            throw std::runtime_error("injected actor startup failure");
        return;
    }
    const int slot = prepared++;
    CHECK(slot >= 0 && slot < 2);
    auto* router = hkMemoryRouter::getInstancePtr();
    CHECK(router && router->stack().m_start.val());
    stacks[slot] = router->stack().m_start.val();
    CHECK(FnvMemory::Size(stacks[slot]) >= 0x32000);
    if (slot == 1 && injectFailure)
        throw std::runtime_error("injected startup failure");
}

static HANDLE delivered[2];
static int ids[2], seen[2];
static unsigned mediaWorker[2];
int __cdecl FalloutAudioMedia_ThreadProc(int* command) {
    const int slot = command[1];
    CHECK(slot == 0 || slot == 1);
    CHECK(command[0] == ids[slot]);
    auto* router = hkMemoryRouter::getInstancePtr();
    CHECK(router && FnvMemory::Size(router->stack().m_start.val()) >= 0x5000);
    CHECK(GetCurrentThreadId() != mainId);
    mediaWorker[slot] = GetCurrentThreadId();
    ++seen[slot];
    CHECK(SetEvent(delivered[slot]));
    return 0;
}

static void Media() {
    FalloutAudioMedia_Startup();
    FalloutAudioMedia_Shutdown();
    FalloutAudioMedia_Startup();
    for (auto& event : delivered) {
        event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        CHECK(event);
    }
    for (int i = 0; i < 32; ++i) {
        for (int side = 0; side < 2; ++side) {
            ids[side] = FnvMedia::NextTrack();
            CHECK(ids[side] == i * 2 + side + 1);
            FnvMedia::Signal(ids[side], side);
        }
        CHECK(WaitForMultipleObjects(2, delivered, TRUE, 5000) == WAIT_OBJECT_0);
        CHECK(mediaWorker[0] != mediaWorker[1]);
    }
    FalloutAudioMedia_Shutdown();
    CHECK(seen[0] == 32 && seen[1] == 32);
    for (auto event : delivered)
        CHECK(CloseHandle(event));
    std::puts("Media: 64 track commands, two workers, idle shutdown passed");
}

void ActorCache() {
    struct Cache {
        int* m_apActorCache[50]{};
        int m_iActorCount = 0;
        unsigned sentinel = 0x12345;
    } cache;
    int actors[51];
    auto insert = [&](int i, int limit) {
        FnvAI::InsertCloseActor(cache, actors + i, limit, [=](int* other) { return i < *other; });
    };
    for (int i = 50; i >= 0; --i) {
        actors[i] = i;
        insert(i, 60);
    }
    CHECK(cache.m_iActorCount == 50 && cache.sentinel == 0x12345);
    for (int i = 0; i < 50; ++i)
        CHECK(cache.m_apActorCache[i] == actors + i);
    insert(0, 50);
    CHECK(cache.m_iActorCount == 50 && cache.m_apActorCache[1] == actors + 1);
    FnvAI::RemoveCloseActor(cache, actors + 27);
    FnvAI::RemoveCloseActor(cache, actors + 27);
    CHECK(cache.m_iActorCount == 49 && cache.m_apActorCache[27] == actors + 28 && !cache.m_apActorCache[49]);
    auto reverse = [](int* a, int* b) { return *b - *a; };
    FnvAI::SortCloseActors(cache, 20, reverse);
    CHECK(cache.m_iActorCount == 20 && *cache.m_apActorCache[0] == 49 && *cache.m_apActorCache[19] == 30);
    CHECK(!cache.m_apActorCache[20]);
    FnvAI::SortCloseActors(cache, -1, reverse);
    CHECK(!cache.m_iActorCount);
    for (int i = 0; i < 50; ++i)
        insert(i, 50);
    FnvAI::ClearCloseActors(cache);
    for (auto* slot : cache.m_apActorCache)
        CHECK(!slot);
    CHECK(!cache.m_iActorCount && cache.sentinel == 0x12345);
    std::puts("AI: 50 nearby slots, insertion, duplicate, removal, sorting, limits and full clear passed");
}

void ActorRanges() {
    MobileObjectProcessArray list;
    list.Init();
    auto& slots = list.m_kMobileObjectArray;
    CHECK(slots.m_usSize == 1000 && !slots.m_usESize && !list.GetSize());
    CHECK(FnvMemory::Size(slots.m_pBase) >= sizeof(MobileObject*) * 1000);
    // Only compare identities; no fake actor is dereferenced. On x64 a
    // truncated lookup would remove the wrong actor (identical low bits).
    auto* a = reinterpret_cast<MobileObject*>(uintptr_t(0x12340));
    auto* b = reinterpret_cast<MobileObject*>(uintptr_t(sizeof(void*) == 8 ? 0x100012340ull : 0x22340ull));
    auto* c = reinterpret_cast<MobileObject*>(uintptr_t(0x32340));
    list.AddActor(a, 3);
    list.AddActor(b, 3);
    list.AddActor(c, 2);
    CHECK(list.GetProcessLevelHead(3) == 1 && list.GetItem(1) == b && list.GetItem(2) == a);
    list.AddActor(c, 0);
    CHECK(list.GetItem(0) == c && list.GetItem(1) == c && list.GetItem(2) == a && list.GetItem(3) == b);
    CHECK(list.GetProcessLevelHead(3) == 2 && list.GetProcessLevelTail(3) == 4);
    list.m_auiNextUpdateIndices[3] = 3;
    list.RemoveActor(b, 3);
    CHECK(list.GetItem(2) == a && !list.GetItem(3) && list.m_auiNextUpdateIndices[3] == 2);
    CHECK(list.GetIndexFromActor(a, 3) == 2 && list.GetIndexFromActor(b, 3) == -1);
    list.RemoveActor(b, 3);
    list.RemoveActor(~0u);
    CHECK(slots.m_usESize == 3 && list.GetSize() == 3);
    list.AddActor(b, 3);
    list.RemoveActor(a, 3);
    CHECK(list.GetItem(2) == b && !list.GetItem(3) && slots.m_usESize == 3);
    list.RemoveActor(0u);
    CHECK(!list.GetItem(0) && list.GetSize() == 3 && list.GetProcessLevelFromIndex(0) == -1);
    CHECK(list.GetIndexFromActor(b, 0) == 2);
    list.Init();
    CHECK(!slots.m_usESize && !list.GetItem(2) && !list.GetSize());
    for (unsigned i = 0; i < 1001; ++i)
        list.AddActor(i & 1 ? a : b, 0);
    CHECK(slots.m_usSize == 1100 && slots.m_usESize == 1001 && list.GetSize() == 1001);
    CHECK(list.GetItem(999) == a && list.GetItem(1000) == b && !list.GetItem(1001));
    std::puts("AI: process ranges, pointer lookup, removal, cursor and 1000->1100 growth passed");
}

namespace {
struct ThreadCheck final : BSTaskletManagerCallback {
    std::atomic<unsigned> calls{0};
    void vf01() override {
        CHECK(GetTaskletManager().IsTaskletThread(GetCurrentThreadId()));
        ++calls;
    }
};

struct TestTask final : BSWin32TaskletData {
    std::atomic<unsigned> started{0}, runs{0}, completed{0};
    std::atomic<bool> block{false};
    bool StartTaskThread() override {
        ++started;
        return true;
    }
    void Process() override {
        CHECK(GetCurrentThreadId() != mainId);
        unsigned pass = ++runs;
        while (block) std::this_thread::yield();
        if (pass % 2) TaskYield();
    }
    void OnComplete() override { ++completed; }
};

struct PathProbe final : FnvPathJob {
    struct Record {
        std::atomic<int> passes{0}, rays{0}, cancelled{0}, retired{0};
        std::atomic<bool> block{false};
    };
    Record& rec;
    PathProbe(Record& r) : FnvPathJob(reinterpret_cast<PathingRequest*>(&r)), rec(r) {}
    ~PathProbe() override { CHECK(!Busy()); ++rec.retired; }
    Result Search() override {
        CHECK(GetTaskletManager().IsTaskletThread(GetCurrentThreadId()));
        ++rec.passes;
        while (rec.block) std::this_thread::yield();
        return rec.rays ? Complete : AwaitRays;
    }
    unsigned ComputeRays() override {
        CHECK(GetCurrentThreadId() == mainId && !Busy());
        ++rec.rays;
        return 1;
    }
    void Cancel() override { CHECK(!Busy()); ++rec.cancelled; }
};

void Paths() {
    auto* pm = GetPathManager();
    CHECK(pm == GetPathManager() && pm->Initialize() && pm->Initialize() && pm->QIdle());
    PathProbe::Record first, cancelled, last;
    first.block = true;
    CHECK(pm->Queue(new PathProbe(first)));
    CHECK(!pm->Queue(new PathProbe(first)));
    while (!first.passes) std::this_thread::yield();
    pm->Pause();
    pm->Update();
    CHECK(!pm->QIdle() && !pm->QPaused());
    first.block = false;
    while (!pm->QPaused()) pm->Update();
    pm->Resume();
    CHECK(!pm->QIdle());
    while (first.retired < 2) pm->Update();
    CHECK(first.passes == 2 && first.rays == 1 && !first.cancelled && pm->QIdle());
    CHECK(pm->Queue(new PathProbe(cancelled)));
    while (!cancelled.passes) std::this_thread::yield();
    pm->CancelCurrentPathsAndPause();
    CHECK(pm->QPaused() && cancelled.cancelled == 1 && cancelled.retired == 1);
    pm->Resume();
    pm->Update();
    CHECK(pm->Queue(new PathProbe(last)));
    while (!last.retired) pm->Update();
    CHECK(last.passes == 2 && last.rays == 1 && !last.cancelled);
    pm->Release();
    pm->Release();
    CHECK(pm->Initialize());
    pm->Release();
    std::puts("Paths: pause during search, frame handoff, cancel, resume, restart and release passed");
}

void ObstacleBatches() {
    FnvObstacleBatch batch;
    std::atomic<bool> hold{true}, draining{false};
    std::atomic<int> retired{0};
    struct Job final : BSWin32TaskletData {
        FnvObstacleBatch& batch;
        std::atomic<bool>& hold;
        std::atomic<int>& retired;
        Job(FnvObstacleBatch& b, std::atomic<bool>& h, std::atomic<int>& r)
            : batch(b), hold(h), retired(r) {}
        void Process() override {
            batch.Complete(this);
            batch.Complete(this); // a duplicate result must not count twice
            while (hold) std::this_thread::yield();
        }
        ~Job() override {
            CHECK(!hold && !m_pTaskletGroupData && !kTaskDataLock.m_uiLockState);
            ++retired;
        }
    };
    Job* job = new Job(batch, hold, retired);
    CHECK(!batch.Submit(job, true));
    CHECK(batch.Initialize() && batch.Initialize());
    CHECK(batch.Submit(job, true) && !batch.Submit(job, true));
    while (!batch.Completed()) std::this_thread::yield();
    CHECK(batch.Submitted() == 1 && batch.Completed() == 1);
    std::thread release([&] {
        draining = true;
        CHECK(batch.Drain(true));
    });
    while (!draining) std::this_thread::yield();
    CHECK(!retired);
    hold = false;
    release.join();
    CHECK(retired == 1 && !batch.Submitted() && !batch.Completed());
    CHECK(batch.Submit(new Job(batch, hold, retired), false));
    CHECK(batch.Submitted() == 1 && batch.Completed() == 1);
    CHECK(batch.Drain(false) && batch.Drain(false) && retired == 2);
    CHECK(batch.Initialize());
    for (unsigned i = 0; i < 128; ++i) CHECK(batch.Submit(new Job(batch, hold, retired), true));
    CHECK(batch.Drain(false) && retired == 130);
    std::puts("Obstacles: duplicate results, return barrier, inline dispatch, restart and 130 releases passed");
}

void Tasklets() {
    BSWin32TaskletGroupData* data = nullptr;
    BSWin32TaskletManager disabled(0);
    CHECK(!disabled.CreateTaskletGroup(data) && !data);
    BSWin32TaskletManager cold(1);
    CHECK(cold.CreateTaskletGroup(data) && data);
    CHECK(!disabled.OpenTaskletGroup(data));
    CHECK(cold.OpenTaskletGroup(data));
    TestTask test;
    CHECK(!cold.AddTasklet(data, &test, false));
    cold.DeleteTaskletGroup(data);
    CHECK(!data);
    cold.ShutdownThreads();
    cold.ShutdownThreads();

    auto& pool = GetTaskletManager();
    ThreadCheck start, exit;
    CHECK(!pool.IsTaskletThread(mainId));
    CHECK(BSTaskletManager_RegisterOnStartupCallback(&start));
    CHECK(BSTaskletManager_RegisterOnExitCallback(&exit));
    CHECK(start.calls == 0 && exit.calls == 0);
    pool.SignalInstanceAvailable();
    pool.SignalInstanceAvailable();
    CHECK(!BSTaskletManager_RegisterOnStartupCallback(&start));
    BSTaskletGroup first, second;
    CHECK(first.Initialize() && second.Initialize());
    CHECK(!first.Initialize() && !first.Open());
    test.block = true;
    CHECK(first.AttachTask(&test));
    while (!test.runs) std::this_thread::yield();
    CHECK(!second.AttachTask(&test));
    CHECK(first.Close() && !first.AttachTask(&test));
    test.block = false;
    first.WaitForCompletion();
    CHECK(test.started == 1 && test.runs == 2 && test.completed == 1);
    CHECK(!test.m_pTaskletGroupData && !test.kTaskDataLock.m_uiLockState);
    CHECK(second.AttachTask(&test, true));
    CHECK(!second.AttachTask(&test));
    second.Release();
    CHECK(test.started == 1 && test.runs == 4 && test.completed == 2);
    TestTask jobs[64];
    for (unsigned frame = 0; frame < 32; ++frame) {
        CHECK(first.Open());
        for (auto& job : jobs) CHECK(first.AttachTask(&job));
        first.WaitForCompletion();
    }
    for (auto& job : jobs)
        CHECK(job.started == 1 && job.runs == 64 && job.completed == 32);
    first.Release();
    first.Release();
    Paths();
    ObstacleBatches();
    pool.ShutdownThreads();
    CHECK(!first.Initialize() && start.calls == 6 && exit.calls == 6);
    std::puts("Tasklets: cold stop, 6 workers, duplicate rejection, yielding, 2048 jobs and group reuse passed");
}
}

int main() {
    mainId = GetCurrentThreadId();
    CHECK(FnvMemory::Initialize());
    ActorRanges();
    ActorCache();
    CHECK(FnvHavok::StartMemorySystem());
    injectFailure = true;
    try {
        CreateWorkers(Make, First, Second, 3, 4);
        CHECK(false);
    } catch (const std::runtime_error&) {
        CHECK(prepared == 2);
    }
    CheckStopped();
    injectFailure = false;
    QueueGate();
    Frames(false);
    Frames(true);
    WorldLock();
    Messages();
    Actors();
    Media();
    Tasklets();
    FnvHavok::StopMemorySystem();
    std::puts("AI: 65 combined + 65 split frames; stage reset, render gate, startup rollback, worker cleanup passed");
}
