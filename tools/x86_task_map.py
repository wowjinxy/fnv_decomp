"""Win32 task-valued lock-free maps: PC bucket lookup and deleted-node scan."""
from x86_doors import block
from x86_reference_reset import INTERFACE
from x86_thread_interface import LOADER, MANAGER
from x86_task_map_reset import INCLUDE, destructors, reset

ALLOCATE = 'src/staging/blk_00900000_od.cpp'
DISPOSE = 'src/staging/blk_00520000_od.cpp'
TREE = 'src/staging/blk_00660000_od.cpp'
TREE_DECL = 'src/staging/blk_00660000_od_decl_variant.cpp'
HEADER = '#include "fnv_win32_task_map.h"\n'


def lookup(text):
    text = block(text, 'class C44D510Object;', 'struct Traversal : Worker', '''// @fnv 0x0044d510
bool FnvTaskMap::Worker::GetAtBucket(unsigned index, unsigned key, Ptr& out)
{
    bool found = Find(index, key);
    if (found) {
        out.Assign(Decode(current)->value.p);
        ProgramFlow();
        if (Decode(current)->next & 1)
            found = false;
    }
    Clear();
    return found;
}

''')
    text = block(text, 'class FUN_00529000_cls\n', 'struct Z_00626c50\n', '''// @fnv 0x00529000
void FnvTaskMap::Worker::Clear()
{
    *hpNext = nullptr;
    *hpCurrent = nullptr;
    *hpPrevious = nullptr;
}

''')
    text = block(text, 'struct SearchController\n', 'struct Form3;', '''// @fnv 0x00529030
bool FnvTaskMap::Worker::Find(unsigned index, unsigned key)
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
            unsigned candidate = node->key;
            unsigned expected = current & ~1u;
            if (*previous != expected)
                break;
            if (!(next & 1)) {
                if (map->AtLeast(candidate, key))
                    return map->Equal(candidate, key);
                previous = &node->next;
                *hpPrevious = node;
                ProgramFlow();
            } else {
                if (!::CompareAndSwapEx(reinterpret_cast<volatile long*>(previous),
                                        static_cast<long>(next & ~1u), static_cast<long>(expected)))
                    break;
                Retire(node);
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
    return block(text, 'namespace fnv_005292a0 {', 'namespace fnv_00666510 {', '''// @fnv 0x005292a0
void FnvTaskMap::Worker::Retire(Node* node)
{
    node->value.Assign(nullptr);
    node->retiredNext = retired;
    retired = node;
    if (++retiredCount == map->retireLimit)
        Scan();
}

// @fnv 0x0044f070
void FnvTaskMap::Worker::Scan()
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x362);
    unsigned slots = map->manager->capacity * 3;
    Node** active = new Node*[slots];
    memmove(active, map->hazards, slots * sizeof(Node*));
    Node* kept = nullptr;
    unsigned count = 0;
    while (retired) {
        Node* node = retired;
        retired = node->retiredNext;
        unsigned i = 0;
        while (i < slots && active[i] != node)
            ++i;
        if (i != slots) {
            node->retiredNext = kept;
            kept = node;
            ++count;
        } else {
            node->value = Ptr{nullptr};
            map->DeleteNode(node);
        }
    }
    delete[] active;
    retired = kept;
    retiredCount = count;
}

''')


def manager(text):
    text = block(text, 'struct FUN_00449f80_Class\n', 'struct FUN_0044d710_Class\n', '''// @fnv 0x0044bb90
bool FnvTaskMap::Map::LookupUnlocked(unsigned key, Ptr& out)
{
    return FnvThreadInterface::Get<Worker>(this)->Get(key, out);
}

void __cdecl Deallocate(void*);
''')
    text = block(text, 'struct CF_0081c630\n', '// @fnv 0x0044d5b0', '')
    text = block(text, 'struct FUN_0044f420_class\n', '// Setting.h has no float-value getter', '''// @fnv 0x0044f420
void FnvTaskMap::Worker::Drain()
{
    while (retiredCount)
        Scan();
}

''')
    return block(text, 'struct FUN_0044edd0_Disposable\n', 'extern float DAT_011dea30;', '''// @fnv 0x0044edd0
void FnvTaskMap::Map::DeleteNode(Node* node)
{
    DeleteKey(node->key);
    delete node;
}

''')


def task_map(text, path):
    if path in (TREE, TREE_DECL):
        body = '''struct FUN_00665e30_Class;
struct TreeMapNode;
using TreeMapWorker = FnvMapWorkerStorage<FUN_00665e30_Class, TreeMapNode>;
static_assert(sizeof(TreeMapWorker) == 0x24);
struct FUN_00665e30_Class {
    int pad;
    TreeMapNode** data;
    TreeMapWorker* LockFreeMap_TESObjectREFR_BSTreeNode_AllocateInterface(int index);
};
'''
        if path == TREE:
            body += r'''// @fnv 0x00665e30
TreeMapWorker* FUN_00665e30_Class::LockFreeMap_TESObjectREFR_BSTreeNode_AllocateInterface(int index)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true,
                           R"(..\BSMain\ThreadSafeStructures.h)", 0x18e);
    auto** first = data + index * 3;
    return new TreeMapWorker(this, first, first + 1, first + 2);
}

'''
        return '#include "fnv_win32_map_worker.h"\n#include "MEM_CONTEXT.h"\n#include "AutoMemContext.h"\n' + block(
            text, 'struct FUN_0044d000\n', 'void* __cdecl operator new(size_t);', body)
    if path == LOADER:
        text = 'extern "C" const char kThreadSafeStructuresSourceFile[];\n' + lookup(text)
    elif path == MANAGER:
        text = INCLUDE + destructors(manager(text))
    elif path == DISPOSE:
        text = block(text, 'struct FUN_005293c0_Class\n', 'extern GameTimerRecord g_timeGlobal;', '''// @fnv 0x005293c0
void* FnvTaskMap::Worker::Dispose(unsigned flags)
{
    Drain();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')
        text = INCLUDE + reset(text)
    elif path == INTERFACE:
        text += '\n#include "fnv_win32_task_map_lookup.inl"\n'
        text = block(text, 'struct FUN_0044bd60_Class\n', 'struct CF_0081c630\n', '''// @fnv 0x0044bd60
bool FnvTaskMap::Map::Lookup(unsigned key, Ptr& out)
{
    lock.Lock(nullptr);
    bool ok = LookupUnlocked(key, out);
    lock.Unlock();
    return ok;
}

''')
        text = block(text, 'class C44C8E0Hasher\n', 'void __cdecl FormHeapFreeAndLog_00401030(void* apMemory);', '''// @fnv 0x0044c8e0
bool FnvTaskMap::Worker::Get(unsigned key, Ptr& out)
{
    return GetAtBucket(map->Bucket(key), key, out);
}

''')
    elif path == ALLOCATE:
        text = '#include "MEM_CONTEXT.h"\n#include "AutoMemContext.h"\n' + block(
            text, 'struct FUN_00906400_Guard\n', 'struct Request9065\n', r'''// @fnv 0x00906400
void* FnvTaskMap::Map::AllocateWorker(unsigned index)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true,
                           R"(d:\_fallout3\platforms\common\code\bsmain\ThreadSafeStructures.h)", 0x18e);
    auto** first = hazards + index * 3;
    return new Worker(this, first, first + 1, first + 2);
}

''')
    else:
        return text
    return HEADER + text
