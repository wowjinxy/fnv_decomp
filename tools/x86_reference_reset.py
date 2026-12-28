"""Win32 01017440 and 01017464: distinct queues with common task storage."""
from x86_doors import block, edit

LIBRARY = 'src/bsmain/threadsafestructures.inl'
INTERFACE = 'src/unmapped/threadsafestructures.cpp'
SLOTS = 'src/fallout/misc/saveload/bgssaveloadformidmap.cpp'

INCLUDES = '''#include "fnv_win32_reference_queue.h"
#include "fnv_win32_interface_manager.h"
#include "MEM_CONTEXT.h"
#include "AutoMemContext.h"
#include "NiPointer.h"
#include "LockFreeQueue.h"

class QueuedReference;
class AttachDistant3DTask;
using CloneQueue = LockFreeQueue<NiPointer<QueuedReference>>;
using AttachQueue = LockFreeQueue<NiPointer<AttachDistant3DTask>>;
'''


def constructors(text):
    # Both types allocate 0044DFC0's two-word sentinel, not an arbitrary
    # Gamebryo smart pointer. 006C73B0 is also used by the obstacle queue.
    clone = 'LockFreeQueue<NiPointer<QueuedReference> >::LockFreeQueue('
    begin = text.index(clone)
    old = text[begin:text.index('\n}', begin) + 2]
    ctor = edit(old, 'pHead = new LockFreeQueueEntry;',
                'pHead = reinterpret_cast<LockFreeQueueEntry*>(new FnvReferenceQueue::Node);')
    manager = 'ThreadInterfaceManager<LockFreeQueue<bhkRigidBody*>::QueueDeleteManagerTag>::ThreadInterfaceManager('
    begin = text.index(manager)
    body = text[begin:text.index('\n}', begin) + 2]
    extra = ''
    for kind in ('QueuedReference', 'AttachDistant3DTask'):
        tag = 'LockFreeQueue<NiPointer<' + kind + '> >::Manager'
        extra += f'''
template<> {tag}::ThreadInterfaceEntry::ThreadInterfaceEntry()
    : uiThreadID(0), pInterface(nullptr) {{}}

template<> {body.replace("LockFreeQueue<bhkRigidBody*>", "LockFreeQueue<NiPointer<" + kind + "> >")}
'''
    text = '#include "fnv_win32_reference_queue.h"\nclass AttachDistant3DTask;\n' + edit(text, old, ctor) + extra
    # PC 0044B750/BA10/BBE0/BE80 initialize every bucket via 0044DEE0
    # and all four managers via 006C73B0. No string map specialization.
    refs = ''
    for kind in ('ReferenceTaskMap', 'IdleTaskMap', 'ReplacementTaskMap', 'HelmetTaskMap'):
        refs += f'''
template<> template<>
{kind}::ThreadSafePointer<{kind}::ThreadSafeHashTableNode>::ThreadSafePointer()
    : pPointer(nullptr) {{}}
template<> {kind}::Manager::ThreadInterfaceEntry::ThreadInterfaceEntry()
    : uiThreadID(0), pInterface(nullptr) {{}}
template<> {body.replace(manager, kind + "::Manager::ThreadInterfaceManager(")}
'''
    return edit(text, 'template<>\n// @fnv 0x0044B750',
                '#include "fnv_win32_task_map_keys.inl"\n' + refs + '\ntemplate<>\n// @fnv 0x0044B750')


def methods(kind):
    return r'''
static_assert(sizeof(TYPE) == 0x40 && offsetof(TYPE, kLock) == 0x20);
static_assert(offsetof(TYPE, pHead) == 4 && offsetof(TYPE, pTail) == 8);
static_assert(offsetof(TYPE, m_uiDeleteBatchSize) == 0xc && offsetof(TYPE, m_ppDeletedNodeBuffers) == 0x10);
static_assert(offsetof(TYPE, pMenuInterfaceManager) == 0x14 && offsetof(TYPE, iCount) == 0x18);
static_assert(sizeof(TYPE::Manager) == 0x10 && sizeof(TYPE::Manager::ThreadInterfaceEntry) == 8);

// @fnv 0x0044b660
template<> void* TYPE::AllocateInterface(unsigned int index)
{
    using namespace FnvReferenceQueue;
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true,
                           R"(d:\_fallout3\platforms\common\code\bsmain\ThreadSafeStructures.h)", 0x95);
    auto** pair = reinterpret_cast<Node**>(m_ppDeletedNodeBuffers) + index * 2;
    return new Worker{reinterpret_cast<Queue*>(this), pair, pair + 1, 0, nullptr};
}

// @fnv 0x0044bbc0
template<> void TYPE::IncrementCount()
{
    _InterlockedIncrement(reinterpret_cast<volatile long*>(&iCount));
}

// @fnv 0x0044b730
template<> void TYPE::DecrementCount()
{
    _InterlockedDecrement(reinterpret_cast<volatile long*>(&iCount));
}

// @fnv 0x009611e0
template<> unsigned int TYPE::GetCount() const
{
    return iCount;
}
'''.replace('TYPE', kind)


def interface(text):
    text = block(text, 'typedef LockFreeQueue<bhkRigidBody*>::QueueDeleteManagerTag FUN_0044b500_LockFreeQueueInterface;',
                 'struct FUN_00906160 : InterfacedClass', '''// @fnv 0x0044b500
template<> AttachQueue::LockFreeQueue(unsigned int maxThreads, unsigned int deleteBatchSize)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0xfd);
    iCount = 0;
    pHead = reinterpret_cast<LockFreeQueueEntry*>(new FnvReferenceQueue::Node);
    pTail = pHead;
    m_uiDeleteBatchSize = deleteBatchSize;
    m_ppDeletedNodeBuffers = new LockFreeQueueEntry*[maxThreads * 2];
    pMenuInterfaceManager = new Manager(maxThreads);
}

''')
    return INCLUDES + block(text, 'extern const char g_pcFile44B[];', 'void* __cdecl FUN_00401460(void*, const void*, unsigned int);',
                            methods('CloneQueue') + methods('AttachQueue') + '\n')


def cleanup(text):
    # MSVC emits both scalar deleting destructors from the template vtables.
    text = block(text, 'struct FUN_0044d770_Class\n', 'struct FUN_0044d8c0_class\n', '')
    text = block(text, 'class FUN_0044d770_base\n', 'struct FUN_0044b4b0\n', '''// @fnv 0x0044d770
template<> CloneQueue::~LockFreeQueue()
{
    reinterpret_cast<FnvReferenceQueue::Queue*>(this)->RemoveAll(true);
    delete[] m_ppDeletedNodeBuffers;
}

''')
    text = block(text, 'struct Bucket44D\n{\n    int m_iKey;\n    int m_iValue;\n};\n\nclass MapBase44D\n{\n  public:\n    virtual ~MapBase44D();\n\n    int unk04;',
                 'namespace fnv_0044d8f0 {', '''// @fnv 0x0044d840
template<> AttachQueue::~LockFreeQueue()
{
    reinterpret_cast<FnvReferenceQueue::Queue*>(this)->RemoveAll(true);
    delete[] m_ppDeletedNodeBuffers;
}

''')
    text = block(text, 'namespace fnv_0044ed20 {', 'void __cdecl Deallocate(void*);', '''// @fnv 0x0044ed20
void* FnvThreadInterface::Manager::DisposeReference(unsigned flags)
{
    DestroyReferenceEntries();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')
    return INCLUDES + block(text, 'struct AutoMemQ\n', 'extern "C" __declspec(dllimport) int __stdcall TlsSetValue(', '''// @fnv 0x0044e170
void FnvReferenceQueue::Queue::RemoveAll(bool destroying)
{
    lock.Lock(nullptr);
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x115);
    unsigned capacity = manager->capacity;
    manager->DisposeReference(1);
    manager = nullptr;
    words18[0] = 0;
    while (Node* node = head) {
        Node* next = node->next;
        node->value.Assign(nullptr);
        delete node;
        head = next;
    }
    if (!destroying) {
        head = new Node;
        tail = head;
        manager = reinterpret_cast<FnvThreadInterface::Manager*>(new CloneQueue::Manager(capacity));
    }
    lock.Unlock();
}

''')


def slots(text):
    return '#include "fnv_win32_reference_queue.h"\n' + block(text, 'struct SlotItem\n', 'class BSFile;\nnamespace fnv_00846e00 {', '''void __cdecl _TlsFree(unsigned long);

// @fnv 0x0044ee40
void FnvThreadInterface::Manager::DestroyReferenceEntries()
{
    for (unsigned i = 0; i < capacity; ++i) {
        auto* worker = static_cast<FnvReferenceQueue::Worker*>(entries[i].value);
        if (worker)
            worker->Dispose(1);
    }
    ::operator delete(entries);
    _TlsFree(tlsIndex);
}

''')
