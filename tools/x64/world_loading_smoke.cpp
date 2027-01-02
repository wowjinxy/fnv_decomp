// Run the production loader workers against a temporary loose file and,
// optionally, a real read-only animation from the installed Meshes archive.
#include "fnv_world_loading.h"
#include "fnv_animation_paths.h"
#include "fnv_model_loader.h"
#include "fnv_native_allocator.h"
#include "IOManager.h"
#include "MEM_CONTEXT.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "QueuedFileEntry.h"
#include "fnv_cell_requests.h"
#include "fnv_cell_water.h"
#include "BSFile.h"
#include "BSFileEntry.h"
#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <future>
#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

extern IOManager* DAT_01202d98;

namespace {
using namespace FnvStartup;
#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "World loading check failed at %d: %s\n", \
    __LINE__, #test); return false; } } while (0)
std::atomic<int> live{0};
struct Job : QueuedFileEntry {
    explicit Job(int priority, int id = 0) : QueuedFileEntry(priority), id(id) { ++live; }
    ~Job() override { --live; }
    int id;
    std::vector<int>* order = nullptr;
    unsigned runs = 0, finishes = 0, posts = 0, clones = 0, size = 0;
    bool fail = false, wantPost = false, wantClone = false;
#if defined(_M_IX86)
    bool finishedDuringDrain = false;
#endif
    char header[32]{};
    void Run() override
    {
        ++runs;
        if (fail)
            throw std::runtime_error("read error");
        if (order)
            order->push_back(id);
        if (pFileName) {
            std::unique_ptr<BSFile> file(GetFile(0, 1));
            if (file)
                size = file->Read(header, sizeof header);
        }
    }
    void Finish() override
    {
        ++finishes;
#if defined(_M_IX86)
        finishedDuringDrain = DAT_01202d98->DrainingPriority();
#endif
        QueuedFile::Finish();
        if (wantPost)
            AddToPostProcessQueue();
        if (wantClone)
            QueueBackgroundClone(this, [](QueuedFile* file) {
                ++static_cast<Job*>(file)->clones;
                return true;
            });
    }
    void ProcessLoadedAnimIdle() override { ++posts; }
};

struct Scope {
    explicit Scope(bool parallel) { StartWorldLoadingServices(parallel); }
    ~Scope() { StopWorldLoadingServices(); }
};

bool RunJobs(IOManager& io, const char* archivePath)
{
    CHECK(!io.Outstanding());
    {
        BSFileEntry borrowed{};
        Job task(2, 0x12345678);
        task.SetFileEntry(&borrowed);
        CHECK(task.GetFileEntry() == &borrowed && !task.GetFileIndex());
        const char* path = archivePath ? archivePath : "absent.kf";
        task.SetFileName(path);
        CHECK(!task.GetFileEntry() && !task.GetFileIndex());
        task.SetFileName(task.GetFileName());
        CHECK(!std::strcmp(task.GetFileName(), path));
        task.LookupFileEntry(0);
        if (archivePath) {
            auto* owned = task.GetFileEntry();
            CHECK(owned && owned != &borrowed && task.GetFileIndex() >= 4);
            task.SetFileEntry(owned);
            CHECK(task.GetFileEntry() == owned && task.GetFileIndex() >= 4);
            task.SetFileEntry(&borrowed);
            CHECK(!task.GetFileIndex() && task.GetFileEntry() == &borrowed);
            task.LookupFileEntry(0);
            CHECK(task.GetFileEntry() && task.GetFileIndex() >= 4);
        }
        task.SetFileName(static_cast<const char*>(nullptr));
        CHECK(!task.GetFileName() && !task.GetFileIndex() && !task.GetFileEntry());
        CHECK(task.id == 0x12345678);
        task.SetFileEntry(&borrowed);
    }
    NiPointer<Job> parent(new Job(2)), child(new Job(7));
    parent->eState = BS_TASK_STATE_COMPLETED;
    CHECK(!SubmitNewFile(io, child.m_pObject, parent.m_pObject));
    CHECK(!parent->GetChildCount() && !child->spParent.m_pObject && !io.Outstanding());
    child->ChangePriority(static_cast<IO_TASK_PRIORITY>(2));
    CHECK(SubmitNewFile(io, child.m_pObject, parent.m_pObject));
    LoadAllQueuedPriorities();
    CHECK(child->runs == 1 && parent->GetChildCountFinished() == 1);
    CHECK(parent->GetAllChildrenFinished() && !child->spParent.m_pObject);
    std::vector<int> order;
    NiPointer<Job> low(new Job(5, 1)), high(new Job(2, 2)), mid(new Job(3, 3));
    low->order = high->order = mid->order = &order;
    low->wantPost = true;
    high->wantClone = true;
    PauseWorldLoading();
    PauseWorldLoading();
    CHECK(io.AddTask(low.m_pObject) && io.AddTask(high.m_pObject) && io.AddTask(mid.m_pObject));
    CHECK(!io.AddTask(low.m_pObject));
    ResumeWorldLoading();
    CHECK(io.Outstanding() == 3 && order.empty());
    ResumeWorldLoading();
    // Ordinary frame updates preserve priority. LoadQueuedPriority, by
    // contrast, promotes the whole eligible range to critical (0xc3e1b0).
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (io.Outstanding() && std::chrono::steady_clock::now() < end)
    {
        UpdateWorldLoading();
        std::this_thread::yield();
    }
    CHECK(!io.Outstanding());
    CHECK(order == std::vector<int>({2, 3, 1}));
    CHECK(high->clones == 1 && high->posts == 1 && low->posts == 1);
    CHECK(high->finishes == 1 && low->finishes == 1 && mid->finishes == 1);
#if defined(_M_IX86)
    CHECK(!high->finishedDuringDrain && !low->finishedDuringDrain && !mid->finishedDuringDrain);
#endif
    CHECK(!io.Outstanding());

    NiPointer<Job> first(new Job(2)), second(new Job(2)), read(new Job(2));
    first->eState = second->eState = BS_TASK_STATE_COMPLETED;
    read->SetParent(first.m_pObject);
    read->AddAdditionalParent(second.m_pObject);
    read->AddAdditionalParent(second.m_pObject);
    CHECK(first->GetChildCount() == 1 && second->GetChildCount() == 1);
    if (archivePath)
        read->SetFileName(archivePath);
    else {
        std::ofstream("Data/Meshes/test-read.kf", std::ios::binary) << "loose";
        read->SetFileName("DATA/Meshes/Test-Read.KF");
    }
    read->LookupFileEntry(0);
    CHECK(bool(read->GetFileEntry()) == bool(archivePath));
    CHECK(ModelKey("DATA/Meshes/Test-Read.KF") == "test-read.kf");
    CHECK(ModelKey("../escape.kf").empty());
    PauseWorldLoading();
    CHECK(io.AddTask(read.m_pObject));
    io.RequeuePrioritiesToNewPriority(2, 0);
    CHECK(read->GetPriority() == 0);
    io.Cancel(first.m_pObject);
    CHECK(first->BSTask_int64_GetTaskCanceled() && io.Outstanding() == 1);
    ResumeWorldLoading();
    io.LoadQueuedPriority(2);
    CHECK(read->runs == 1 && read->finishes == 1);
#if defined(_M_IX86)
    CHECK(read->finishedDuringDrain && !io.DrainingPriority());
#endif
    CHECK(second->GetChildCountFinished() == 1 && first->GetChildCountFinished() == 0);
    CHECK(!read->spParent.m_pObject && !read->pAdditionalParents);
    if (archivePath)
    {
        CHECK(read->size == sizeof read->header);
        CHECK(std::memcmp(read->header, "Gamebryo File Format", 20) == 0);
        CHECK(read->GetFileIndex() >= 4);
        CHECK((static_cast<unsigned long long>(read->Key) >> 56) == read->GetFileIndex());
    }
    else
        CHECK(read->size == 5 && std::memcmp(read->header, "loose", 5) == 0);
    NiPointer<Job> canceled(new Job(0)), bad(new Job(0)), recovery(new Job(0));
    PauseWorldLoading();
    CHECK(io.AddTask(canceled.m_pObject));
    CancelWorldFiles();
    ResumeWorldLoading();
    CHECK(!io.Outstanding() && !canceled->runs && canceled->BSTask_int64_GetTaskCanceled());
    bad->fail = true;
    CHECK(io.AddTask(bad.m_pObject));
    bool failed = false;
    try { LoadAllQueuedPriorities(); }
    catch (const std::runtime_error&) { failed = true; }
    CHECK(failed && bad->BSTask_int64_GetTaskCanceled() && !bad->finishes);
    CHECK(io.AddTask(recovery.m_pObject));
    LoadAllQueuedPriorities();
    CHECK(recovery->finishes == 1 && !io.Outstanding());
    return true;
}

struct GridJob : Job
{
    explicit GridJob(CellRequests& table) : Job(0), table(table) {}
    CellRequests& table;
    unsigned cancels = 0;
    std::promise<void> entered;
    std::shared_future<void> release;
    void Run() override
    {
        entered.set_value();
        if (fail)
            throw std::runtime_error("cell worker failed");
        if (release.valid() && release.wait_for(std::chrono::seconds(5)) != std::future_status::ready)
            throw std::runtime_error("cell worker timed out");
        ++runs;
    }
    void Finish() override { ++finishes; AddToPostProcessQueue(); }
    void ProcessLoadedAnimIdle() override { ++posts; table.Remove(-2, 17, this); }
    void Cancel(BS_TASK_STATE state, void* owner) override
    {
        ++cancels;
        IOTask::Cancel(state, owner);
        table.Remove(-2, 17, this);
    }
};

bool RunWaterChecks()
{
    CHECK(WaterOrigin(-2) == -6144 && WaterOrigin(17) == 71680);
    CHECK(WaterEdgeMask(-2, 17, -2048, -2048) == 9);
    CHECK(WaterEdgeMask(-2, 17,  2048, -2048) == 10);
    CHECK(WaterEdgeMask(-2, 17, -2048,  2048) == 5);
    CHECK(WaterEdgeMask(-2, 17,  2048,  2048) == 6);
    CHECK(WaterEdgeMask(-2, 17, 0, -2048) == 8);
    CHECK(WaterEdgeMask(-2, 17, 2048, 0) == 2);
    CHECK(WaterEdgeMask(-2, 17, 2047, -2047) == 0);
    const float level = -40.0f;
    CHECK(ExteriorWaterHeight(false, false, 1, &level) == -FLT_MAX);
    CHECK(ExteriorWaterHeight(true, true, 1, &level) == -FLT_MAX);
    CHECK(ExteriorWaterHeight(true, false, -18, &level) == -18);
    CHECK(ExteriorWaterHeight(true, false, FLT_MAX, &level) == level);
    CHECK(ExteriorWaterHeight(true, false, FLT_MAX, nullptr) == 0);
    unsigned char flags = 0xb6, done = 0;
    int calls = 0;
    auto generate = [&] { ++calls; };
    CheckExteriorWater(flags, done, level, level, true, generate);
    CHECK(flags == 0xb4 && done && !calls);
    done = 0;
    CheckExteriorWater(flags, done, level - 1, level, true, generate);
    CHECK(flags == 0xb6 && done && calls == 1);
    CheckExteriorWater(flags, done, level + 1, level, true, generate);
    CHECK(flags == 0xb6 && calls == 1);
    done = 0;
    CheckExteriorWater(flags, done, level - 1, level, false, generate);
    CHECK(flags == 0xb6 && done && calls == 1);
    return true;
}

bool RunGrid(IOManager& io)
{
    CellRequests table;
    std::promise<void> gate;
    NiPointer<GridJob> first(new GridJob(table)), second(new GridJob(table)), last(new GridJob(table));
    PauseWorldLoading();
    CHECK(!table.Submit(io, -65538, 17, new GridJob(table)));
    CHECK(table.Submit(io, -2, 17, first.m_pObject));
    CHECK(!table.Submit(io, -2, 17, new GridJob(table)));
    CHECK(table.Count() == 1 && !table.TryCancel(io));
    CHECK(!table.Count() && !first->runs && first->BSTask_int64_GetTaskCanceled());
    second->release = gate.get_future().share();
    auto entered = second->entered.get_future();
    CHECK(table.Submit(io, -2, 17, second.m_pObject));
    table.Remove(-2, 17, first.m_pObject);
    CHECK(table.Has(-2, 17));
    ResumeWorldLoading();
    const auto ready = entered.wait_for(std::chrono::seconds(5));
    int stillRunning = table.TryCancel(io);
    gate.set_value();
    CHECK(ready == std::future_status::ready && stillRunning == 1);
    LoadAllQueuedPriorities();
    CHECK(second->runs == 1 && second->finishes == 1 && second->posts == 1);
    CHECK(!table.Count() && !io.ProcessReady(second.m_pObject));
    CHECK(table.Submit(io, -2, 17, last.m_pObject));
    table.Clear(io);
    CHECK(!table.Count() && !io.Outstanding() && !last->posts);
    // Fail on the worker, then remove the cell before any main-thread
    // update can dispatch the failure. Pause waits for Run to return.
    for (int mode = 0; mode != 3; ++mode)
    {
        NiPointer<GridJob> bad(new GridJob(table));
        bad->fail = true;
        auto started = bad->entered.get_future();
        CHECK(table.Submit(io, -2, 17, bad.m_pObject));
        CHECK(started.wait_for(std::chrono::seconds(5)) == std::future_status::ready);
        PauseWorldLoading();
        if (mode == 0)
            table.Clear(io);
        else if (mode == 1)
            CancelWorldFiles();
        else
            CHECK(table.TryCancel(io) == 0);
        ResumeWorldLoading();
        CHECK(!table.Count() && !io.Outstanding() && bad->cancels == 1);
        bool threw = false;
        try { LoadAllQueuedPriorities(); }
        catch (const std::runtime_error&) { threw = true; }
        CHECK(threw && !bad->finishes && !bad->posts);
    }
    return true;
}

#if defined(_M_IX86)
bool RunWorkerExit(IOManager& io)
{
    NiPointer<Job> file(new Job(2)), clone(new Job(2)), late(new Job(1));
    PauseWorldLoading();
    CHECK(io.AddTask(file.m_pObject));
    QueueBackgroundClone(clone.m_pObject, [](QueuedFile* task) {
        ++static_cast<Job*>(task)->clones;
        return true;
    });
    CHECK(io.Outstanding() == 2);
    RequestWorldLoadingExit();
    RequestWorldLoadingExit();
    ResumeWorldLoading();
    CHECK(!io.AddTask(late.m_pObject));
    LoadAllQueuedPriorities();
    CHECK(!io.DrainingPriority() && io.Outstanding() == 2);
    CHECK(!file->runs && !clone->clones);
    CHECK(!file->BSTask_int64_GetTaskCanceled() && !clone->BSTask_int64_GetTaskCanceled());
    PauseWorldLoading();
    return true; // StopWorldLoadingServices owns cancellation and join.
}
#endif

bool RunParallel()
{
    std::atomic<unsigned> errors{0};
    auto invoke = [&](bool fail) {
        for (unsigned trial = 0; trial != 50; ++trial)
        {
            struct Data {
                std::array<std::atomic<unsigned>, 128> values{};
                bool fail;
            } data{};
            data.fail = fail;
            for (auto& v : data.values)
                v = 0;
            bool threw = false;
            try {
                ParallelFor(128, [](void* arg, unsigned i) {
                    auto& d = *static_cast<Data*>(arg);
                    if (d.fail && i == 47)
                        throw std::runtime_error("parallel error");
                    ++d.values.at(i);
                }, &data);
            }
            catch (const std::runtime_error&) { threw = true; }
            if (threw != fail)
                ++errors;
            if (!fail)
                for (auto& v : data.values)
                    if (v != 1)
                        ++errors;
        }
    };
    std::thread other(invoke, true);
    invoke(false);
    other.join();
    CHECK(!errors);
    return true;
}
}

bool CheckWorldLoading(const char* archivePath)
{
    CHECK(RunWaterChecks());
    for (bool parallel : {false, true}) {
        {
            Scope loading(parallel);
            CHECK(g_modelLoader && DAT_01202d98);
            CHECK(RunJobs(*DAT_01202d98, archivePath));
            CHECK(RunGrid(*DAT_01202d98));
            CHECK(RunParallel());
#if defined(_M_IX86)
            CHECK(RunWorkerExit(*DAT_01202d98));
#endif
        }
        CHECK(!DAT_01202d98 && !g_modelLoader && !live);
    }
    std::printf("World loading: %s bytes, grid, priority, shared child, cancellation, post, clone and parallel recovery passed.\n",
                archivePath ? "BSA" : "loose");
    return true;
}
