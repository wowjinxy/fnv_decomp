"""Win32 remove-on-success iteration for the model loader's task map."""
from x86_doors import block, edit
from x86_task_map import LOADER, MANAGER, INTERFACE


def task_map_iterator(text, path):
    if path == MANAGER:
        return block(text, 'struct Ptr_44e550\n', 'struct ShutdownList\n', '''// @fnv 0x0044e550
bool FnvTaskMap::Worker::First(unsigned index, unsigned& key, Ptr& task)
{
    ProgramFlow();
    for (;;) {
        previous = map->buckets + index;
        current = *previous;
        Node* node = Decode(current);
        *hpCurrent = node;
        if (*previous != (current & ~1u))
            continue;
        if (node) {
            map->CopyKeyDirect(node->key, key);
            task.Assign(node->value.p);
            if (node->next & 1)
                continue;
        }
        Clear();
        return node != nullptr;
    }
}

// @fnv 0x0044e680
bool FnvTaskMap::Worker::Next(unsigned index, unsigned& key, Ptr& task)
{
    ProgramFlow();
    for (;;) {
        // Find leaves current at the lower bound on a miss. Only advance
        // to next when the previous key is actually still present.
        bool present = Find(index, key);
        Node* node = Decode(present ? next : current);
        if (node) {
            if (node->next & 1)
                continue;
            map->CopyKeyDirect(node->key, key);
            task.Assign(node->value.p);
            if (node->next & 1) {
                task.Assign(nullptr);
                continue;
            }
        }
        Clear();
        return node != nullptr;
    }
}

''')
    if path == INTERFACE:
        text = block(text, 'struct FUN_0044de20_cls\n', 'struct FUN_006661e0 : InterfacedClass', '')
        return block(text, 'struct Item\n', '// @fnv 0x0044c000', '''// @fnv 0x0044b8d0
bool FnvTaskMap::Map::Take(Iterator& it, unsigned& key, Ptr& task, bool switchBuckets)
{
    lock.Lock(nullptr);
    bool success = false;
    while (!it.Finished()) {
        auto* worker = FnvThreadInterface::Get<Worker>(this);
        if (!it.Started()) {
            success = worker->First(it.index, it.key, task);
            it.flags |= 1;
        } else {
            success = worker->Next(it.index, it.key, task);
        }
        if (success) {
            key = it.key;
            unsigned selected = key;
            success = FnvThreadInterface::Get<Worker>(this)->RemoveKey(selected);
            break;
        }
        if (++it.index >= numBuckets) {
            it.flags |= 2;
            break;
        }
        if (!switchBuckets)
            break;
        it.flags &= ~1u;
    }
    lock.Unlock();
    return success;
}

''')
    if path != LOADER:
        return text
    start = text.index('namespace fnv_00448cc0 {')
    part = text[start:text.index('}  // namespace fnv_00448cc0', start)]
    revised = block(part, 'struct FUN_004499c0\n', 'struct QueuedTask_00448cc0\n', '')
    revised = block(revised, 'struct Queue_00448cc0\n', 'struct ModelLoaderStand_00448cc0\n', '')
    revised = block(revised, 'struct ModelLoaderStand_00448cc0\n', '// Initializes a timer,', '')
    revised = edit(revised, 'bool ModelLoaderStand_00448cc0::ProcessQueuedTasks()',
                   'bool ProcessQueuedTasks(ModelLoader* loader)')
    revised = block(revised, '        FUN_0044cc10 kTaskList;', '\n    }\n}', '''        FnvTaskMap::Iterator it;
        auto& tasks = ModelLoader::Secondary::Get(loader).Tasks();
        while (!it.Finished() && !BSPrecisionTimer_Check(&kTimer.iStart)) {
            unsigned key = 0;
            FnvReferenceQueue::Local task;
            if (tasks.Take(it, key, task, true))
                reinterpret_cast<QueuedTask_00448cc0*>(task.p)->Run(); // slot +20h, not BSTask::Run
        }
        return it.Finished();''')
    text = edit(text, part, revised)
    text = edit(text, 'namespace fnv_00448c10 {', '''#include "fnv_win32_secondary_tasks.inl"
namespace fnv_00448c10 {''')
    text = edit(text, 'bool __fastcall ReleaseAllObjects(char* self)', 'bool __fastcall ReleaseAllObjects(ModelLoader* self)')
    text = edit(text, 'auto& q = *reinterpret_cast<FnvReferenceQueue::Queue**>(self + 0x1c);',
                'auto* q = &ModelLoader::Secondary::Get(self).Queue();')
    # Both calls are unconditional. Reload the global after draining the
    # attachment queue; a task callback can replace the loader.
    return block(text, 'struct Loader_S\n{\n    unsigned char ReleaseAllObjects();', 'struct S_0044dbc0\n', '''// @fnv 0x00446e40
char ModelLoader_UpdateSecondaryQueueCallback()
{
    bool drained = fnv_00448c10::ReleaseAllObjects(g_modelLoader);
    bool processed = fnv_00448cc0::ProcessQueuedTasks(g_modelLoader);
    return drained && processed;
}

''')
