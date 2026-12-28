"""Win32 task map deletion: mark the successor link before unlinking a node."""
from x86_doors import block, edit
from x86_task_map import LOADER, DISPOSE, INTERFACE, ALLOCATE, MANAGER


def task_map_remove(text, path):
    if path == MANAGER:
        # 0044BDB0 must dispatch the typed Remove(index, value) slot. Its
        # concrete definitions now live beside the other template adapters.
        return block(text, 'class GlobalObject_00528cb0\n', 'void __cdecl FormHeapFreeAndLog_00401030(void* apMemory);', '')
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
    text = remove_value(text)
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


def remove_value(text):
    text = block(text, 'namespace fnv_00906320 {', 'struct FUN_009157c0\n', '''// @fnv 0x00906320
bool FnvTaskMap::Map::RemoveValue(unsigned index, const Ptr& task)
{
    lock.Lock(nullptr);
    bool ok = FnvThreadInterface::Get<Worker>(this)->RemoveValue(index, task);
    lock.Unlock();
    return ok;
}

''')
    text = block(text, 'namespace fnv_009066d0 {', 'class B43D100Object\n', '''// @fnv 0x009066d0
bool FnvTaskMap::Worker::RemoveValue(unsigned index, const Ptr& task)
{
    while (FindValue(index, task)) {
        if (!Mark())
            continue;
        if (!Unlink())
            FindValue(index, task);
        // Unlike 00528CE0, the PC value path does not decrement the count.
        Clear();
        return true;
    }
    Clear();
    return false;
}

''')
    return block(text, 'struct MatchNode;\n', 'struct FUN_00ae78e0_Class\n', '''// @fnv 0x00906820
bool FnvTaskMap::Worker::FindValue(unsigned index, const Ptr& task)
{
    auto* head = map->buckets + index;
    for (;;) {
        previous = head;
        current = *previous;
        *hpCurrent = Decode(current);
        ProgramFlow();
        if (*previous != (current & ~1u))
            continue;
        while (Node* node = Decode(current)) {
            next = node->next;
            *hpNext = Decode(next);
            ProgramFlow();
            if (next != node->next)
                break;
            // 0090695B takes a reference even for a marked node. Keep it
            // until after publishing the next hazard on the advance path.
            FnvReferenceQueue::Local observed(node->value.p);
            unsigned expected = current & ~1u;
            if (*previous != expected)
                break;
            if (!(next & 1)) {
                if (observed.p == task.p)
                    return true;
                previous = &node->next;
                *hpPrevious = node;
                ProgramFlow();
            } else if (!Unlink()) {
                break;
            }
            current = next;
            *hpCurrent = Decode(next);
            ProgramFlow();
        }
        if (!Decode(current))
            return false;
    }
}

''')
