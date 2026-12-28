"""Win32 secondary queue callback with real attachment queue, task map and timer."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from test_x86_reference_queue import queue_methods, queue_storage
from test_x86_task_map import implementation
from x86_precision_timer import HEADER
from x86_task_map import LOADER, MANAGER


def run():
    code, headers = implementation()
    model, worker = map(source, (LOADER, MANAGER))
    native = source('tools/x64/fnv_native_model_loader.cpp')
    world = source('tools/x64/fnv_native_world_loading.cpp')
    parts = [code, queue_methods(model, worker), queue_storage(worker), HEADER, SETUP,
             native[native.index('struct ModelLoader::Cache {'):native.index('void ModelLoader::CancelAllFiles_00448420()')],
             method(world, 'bool IOManager::DrainingPriority() const'),
             method(model, 'void FnvPrecision::Timer::Reset('),
             method(model, 'bool FnvPrecision::Timer::Expired()')]
    for namespace in ('fnv_00448c10', 'fnv_00448cc0'):
        end = '}  // namespace ' + namespace
        parts.append(model[model.index('namespace ' + namespace + ' {'):model.index(end) + len(end)])
    parts.extend([method(model, 'char ModelLoader_UpdateSecondaryQueueCallback()'), TEST])
    check('secondary_queue', '\n'.join(parts), headers + (
        'include/LockFreeQueue.h', 'include/LockFreeQueue_LockFreeQueueNode.h'), native_allocator=True)


SETUP = r'''
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include "fnv_model_loader.h"
#include "fnv_win32_secondary_tasks.inl"
// No animation models enter this cache in the queue test.
void KFModel::DecRefCount() { assert(false); }
static int initialContext, sequence, drops;
static unsigned __int64 clockValue;
float DAT_011ac39c = 1.0f;
unsigned __int64 BSPrecisionTimer_GetTimer() { return clockValue; }
using Guard = std::lock_guard<std::mutex>;
constexpr int normal = 6;
struct IOManager {
    struct State { std::mutex mutex; int drain = normal; } storage;
    State* state = &storage;
    bool DrainingPriority() const;
} io{};
static IOManager* DAT_01202d98 = &io;
ModelLoader* g_modelLoader;
static ModelLoader* nextLoader;
'''


TEST = r'''
struct Job final : FnvTaskReference::Task {
    unsigned kind;
    explicit Job(unsigned k) : kind(k) {}
    ~Job() override { assert(!BackgroundTask); ++drops; }
    void Run() override { assert(false); }
    void Finish() override { assert(false); }
    virtual void Slot14() {
        assert(kind == 1 && sequence == 0 && BackgroundTask == 1);
        g_modelLoader = nextLoader;
        ++sequence;
    }
    virtual void Slot18() { assert(false); }
    virtual void Slot1C() { assert(false); }
    virtual void Slot20() {
        assert(kind == sequence + 1 && BackgroundTask == 1);
        assert(!ModelLoader::Secondary::Get(g_modelLoader).Tasks().lock.m_uiRecursionCount);
        assert(FnvMemory::Context() == initialContext);
        ++sequence;
        clockValue += 6;
    }
};
int main()
{
    initialContext = FnvMemory::Context();
    {
        ModelLoader original, replacement;
        g_modelLoader = &original;
        nextLoader = &replacement;
        auto& src = ModelLoader::Secondary::Get(&original);
        auto& dest = ModelLoader::Secondary::Get(&replacement);
        assert(&src != &dest && &src == &ModelLoader::Secondary::Get(&original));
        assert(!(reinterpret_cast<uintptr_t>(&src.Queue().lock) & 31));
        assert(!(reinterpret_cast<uintptr_t>(&dest.Tasks().lock) & 31));
        assert(FnvMemory::Size(&src) >= sizeof(src));
        auto& tasks = dest.Tasks();
        src.Queue().Push(FnvReferenceQueue::Local(new Job(1)));
        assert(tasks.Insert(1, FnvTaskMap::Ptr{new Job(2)}, false));
        assert(tasks.Insert(4, FnvTaskMap::Ptr{new Job(3)}, false));
        assert(!ModelLoader_UpdateSecondaryQueueCallback());
        assert(sequence == 2 && drops == 2 && tasks.count == 1 && !src.Queue().Count());
        io.storage.drain = 5;
        assert(ModelLoader_UpdateSecondaryQueueCallback());
        assert(sequence == 3 && drops == 3 && !tasks.count);
        assert(ModelLoader_UpdateSecondaryQueueCallback() && sequence == 3);
    }
    assert(FnvMemory::Context() == initialContext && drops == 3);
}
'''


if __name__ == '__main__':
    run()
