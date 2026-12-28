"""Win32 pointer-key, owning-task maps: locked insertion and replacement."""
from x86_doors import block
from x86_task_map import LOADER, MANAGER, INTERFACE, DISPOSE, ALLOCATE


def task_map_insert(text, path):
    if path == LOADER:
        return block(text, 'class FUN_0044df40_PtrHolder\n', 'class LoaderNode;', '''// @fnv 0x0044df40
FnvTaskMap::Node::Node(unsigned copied, const Ptr& task)
    : key(copied), value{nullptr}, next(0)
{
    value.Assign(task.p);
}

''')
    if path == DISPOSE:
        return block(text, 'struct FUN_00449f80_Class\n', 'extern int DAT_0102d078;', '''// @fnv 0x00528b60
bool FnvTaskMap::Map::Insert(unsigned key, const Ptr& task, bool replace)
{
    lock.Lock(nullptr);
    bool ok = FnvThreadInterface::Get<Worker>(this)->Insert(key, task, replace);
    lock.Unlock();
    return ok;
}

''')
    if path == ALLOCATE:
        return block(text, 'struct FUN_00449f80_Class\n', 'struct S5460\n', '''// @fnv 0x009063b0
bool FnvTaskMap::Map::InsertAtBucket(unsigned index, unsigned key, const Ptr& task, bool replace)
{
    lock.Lock(nullptr);
    bool ok = FnvThreadInterface::Get<Worker>(this)->InsertAtBucket(index, key, task, replace);
    lock.Unlock();
    return ok;
}

''')
    if path == INTERFACE:
        return block(text, 'struct FUN_0044c000_Target\n', 'struct FUN_0044c270 :', '''// @fnv 0x0044c000
bool FnvTaskMap::Worker::Insert(unsigned key, const Ptr& task, bool replace)
{
    return InsertAtBucket(map->Bucket(key), key, task, replace);
}

''')
    if path != MANAGER:
        return text
    text = block(text, 'struct QHeadPtr\n', '// @fnv 0x0044cd40', '')
    return block(text, 'struct TSMapNode\n', '// @fnv 0x0044d840', '''// @fnv 0x0044d070
bool FnvTaskMap::Worker::InsertAtBucket(unsigned index, unsigned key, const Ptr& task, bool replace)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x187);
    Node* pending = nullptr;
    for (;;) {
        if (Find(index, key)) {
            // An unpublished node owns its task, but never entered the map.
            delete pending;
            if (replace)
                Decode(current)->value.Assign(task.p);
            Clear();
            return replace;
        }
        if (!pending)
            pending = new Node(map->CopyKey(key), task);
        // Reuse the retained node on retry; only its successor changes.
        pending->next = current & ~1u;
        if (::CompareAndSwapEx(reinterpret_cast<volatile long*>(previous),
                                reinterpret_cast<long>(pending), static_cast<long>(pending->next))) {
            map->IncrementCount();
            Clear();
            return true;
        }
    }
}

''')
