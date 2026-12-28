"""Win32 task map deletion: mark the successor link before unlinking a node."""
from x86_doors import block, edit
from x86_task_map import LOADER, DISPOSE, INTERFACE, ALLOCATE


def task_map_remove(text, path):
    if path == ALLOCATE:
        return block(text, 'struct FUN_00528bb0_Class\n', 'struct FUN_00528cb0_Guard\n', '''// @fnv 0x009062e0
bool FnvTaskMap::Map::RemoveKey(unsigned key)
{
    lock.Lock(nullptr);
    bool ok = FnvThreadInterface::Get<Worker>(this)->RemoveKey(key);
    lock.Unlock();
    return ok;
}

''')
    if path == DISPOSE:
        return block(text, 'struct FUN_00528bb0_class\n', 'namespace QueueReconstruction528be0 {', '''// @fnv 0x00528bb0
bool FnvTaskMap::Worker::RemoveKey(unsigned key)
{
    return RemoveKeyAtBucket(map->Bucket(key), key);
}

''')
    if path == INTERFACE:
        # 0044B9E8 consumes the key already pushed before the TLS getter.
        text = edit(text, '    Item* LockFreeMap_GetInterface_0(unsigned int);\n', '')
        text = edit(text, '    bool LockFreeMap_TESObjectREFR_NiPointer_QueuedReference_LockFreeMapInterface_RemoveAt();\n', '')
        return edit(text, 'success = LockFreeMap_GetInterface_0(*puiResult)->LockFreeMap_TESObjectREFR_NiPointer_QueuedReference_LockFreeMapInterface_RemoveAt();',
                    'unsigned key = *puiResult;\n        success = FnvThreadInterface::Get<FnvTaskMap::Worker>(this)->RemoveKey(key);')
    if path != LOADER:
        return text
    return block(text, 'namespace fnv_00528ce0 {', 'namespace fnv_00443270 {', '''bool FnvTaskMap::Worker::Mark()
{
    auto* link = &Decode(current)->next;
    return ::CompareAndSwapEx(reinterpret_cast<volatile long*>(link),
                              static_cast<long>(next | 1u), static_cast<long>(next & ~1u));
}

bool FnvTaskMap::Worker::Unlink()
{
    if (!::CompareAndSwapEx(reinterpret_cast<volatile long*>(previous),
                             static_cast<long>(next & ~1u), static_cast<long>(current & ~1u)))
        return false;
    Retire(Decode(current));
    return true;
}

// @fnv 0x00528ce0
bool FnvTaskMap::Worker::RemoveKeyAtBucket(unsigned index, unsigned key)
{
    while (Find(index, key)) {
        if (!Mark())
            continue;
        // Logical deletion won. If the predecessor changed, help finish
        // unlinking via a new search, but do not try to delete twice.
        if (!Unlink())
            Find(index, key);
        map->DecrementCount();
        Clear();
        return true;
    }
    Clear();
    return false;
}

''')
