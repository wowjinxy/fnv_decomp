"""Win32 owning map cleanup. A reset keeps buckets and the hazard array."""
from x86_doors import block


def reset(text):
    text = block(text, 'struct FUN_00529330_Class\n', '// @fnv 0x005293c0', '''// @fnv 0x00529300
void* FnvThreadInterface::Manager::DisposeMap(unsigned flags)
{
    DestroyMapEntries();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')
    text = block(text, 'extern "C" void _TlsFree(unsigned long);', 'extern const NiPoint3 DAT_011a9484;', '''void _TlsFree(unsigned long);

// @fnv 0x00529330
void FnvThreadInterface::Manager::DestroyMapEntries()
{
    for (unsigned i = 0; i < capacity; ++i) {
        auto* worker = static_cast<FnvTaskMap::Worker*>(entries[i].value);
        if (worker)
            worker->Dispose(1);
    }
    ::operator delete(entries);
    _TlsFree(tlsIndex);
}

''')
    return block(text, 'struct QueuedRefPtr\n', 'struct FloatSettings\n', '''// @fnv 0x00528e40
void FnvTaskMap::Map::RemoveAll(bool destroying)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x42c);
    if (!manager)
        return;
    lock.Lock(nullptr);
    unsigned capacity = manager->capacity;
    manager->DisposeMap(1);
    manager = nullptr;
    count = 0;
    for (unsigned i = 0; i < numBuckets; ++i) {
        Node* node = Worker::Decode(buckets[i]);
        buckets[i] = 0;
        while (node) {
            Node* next = Worker::Decode(node->next);
            node->next = 0;
            node->value.Assign(nullptr);
            DeleteNode(node);
            node = next;
        }
    }
    if (!destroying) {
        using Slots = LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference>>::Manager;
        manager = reinterpret_cast<FnvThreadInterface::Manager*>(new Slots(capacity));
    }
    lock.Unlock();
}

''')


INCLUDE = '''#include "fnv_win32_interface_manager.h"
#include "MEM_CONTEXT.h"
#include "LockFreeMap.h"
#include "NiPointer.h"
class TESObjectREFR;
class QueuedReference;
class AnimIdle;
class QueuedAnimIdle;
class Animation;
class QueuedReplacementKFList;
class QueuedHelmet;
'''


def destructors(text):
    # 0044D8C0/980/A40/B00 are deleting thunks, emitted from the BSMain
    # vtables. Do not replace the string map or adjacent base destructor.
    text = block(text, 'struct FUN_0044d8c0_class\n', 'namespace fnv_0044dbf0 {', '')
    text = block(text, 'namespace fnv_0044d8f0 {', 'void __cdecl ProgramFlow();\n\nstruct Ptr_44e550', '')
    result = ''
    for va, key, task in (
        ('0044d8f0', 'TESObjectREFR', 'QueuedReference'),
        ('0044d9b0', 'AnimIdle', 'QueuedAnimIdle'),
        ('0044da70', 'Animation', 'QueuedReplacementKFList'),
        ('0044db30', 'TESObjectREFR', 'QueuedHelmet'),
    ):
        result += f'''// @fnv 0x{va}
template<> LockFreeMap<{key}*, NiPointer<{task}>>::~LockFreeMap()
{{
    reinterpret_cast<FnvTaskMap::Map*>(this)->RemoveAll(true);
    delete[] m_pBuckets;
    delete[] m_ppDeletedNodeBuffers;
}}

'''
    return block(text, 'struct FUN_0044d9b0 : FUN_0044b4b0', '// @fnv 0x0044dd40', result)
