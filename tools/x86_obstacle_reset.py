"""Win32 BSMain obstacle queue vtable, construction and reset."""
from x86_doors import block, edit

BSMAIN_HEADER = 'src/bsmain/threadsafestructures_ThreadSafeStructuresMatch.h'
UNMAPPED = 'src/unmapped/threadsafestructures.cpp'
INCLUDE = '#include "fnv_win32_interface_manager.h"\n'


def managers(text, path):
    if path == BSMAIN_HEADER:
        return block(text, 'template <class T> class ThreadInterfaceManager\n',
                     '#include "../../include/LockFreeQueue.h"', INCLUDE)
    if path == UNMAPPED:
        return block(text, 'template <class T> class ThreadInterfaceManager\n',
                     'struct FUN_0044c920 : InterfacedClass', INCLUDE)
    return text


def reset_calls(text):
    text = block(text, 'struct ObstacleTreeView\n', 'struct ManagerView\n', '')
    text = block(text, '    ObstacleTreeView treeA;', '    ClearMapView mapE0;', '''    alignas(32) unsigned char treeA[sizeof(FnvObstacleQueue::Queue)];
    alignas(32) unsigned char treeB[sizeof(FnvObstacleQueue::Queue)];
''')
    text = edit(text, 'void ManagerView::NavMeshObstacleManager_ClearAllObstacles()', '''static_assert(offsetof(ManagerView, treeA) == 0x60);
static_assert(offsetof(ManagerView, treeB) == 0xa0 && offsetof(ManagerView, mapE0) == 0xe0);
void ManagerView::NavMeshObstacleManager_ClearAllObstacles()''')
    for field in ('treeA', 'treeB'):
        text = edit(text, f'    {field}.LockFreeQueue_bhkRigidBody_RemoveAll(false);',
                    f'    reinterpret_cast<FnvObstacleQueue::Queue*>({field})->RemoveAll(false);')
    return text


def reset(text):
    text = block(text, 'struct FUN_006c6680_Class\n', 'namespace fnv_006c71d0 {',
                 '''// 006C7170 is the compiler-generated deleting destructor of
// LockFreeQueue<bhkRigidBody*>. 006C71A0 deletes its manager, not its worker.
// @fnv 0x006c71a0
void* FnvThreadInterface::Manager::DisposeObstacle(unsigned int flags)
{
    DestroyObstacleEntries();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')
    text = block(text, 'extern const char str_0106649c[];', '// @fnv 0x006d32c0',
                 r'''// 0106C674: destructor, worker allocation, increment, decrement, count.
using RigidQueue = LockFreeQueue<bhkRigidBody*>;
static_assert(sizeof(RigidQueue) == 0x40 && offsetof(RigidQueue, kLock) == 0x20);
static_assert(offsetof(RigidQueue, pHead) == 4 && offsetof(RigidQueue, pTail) == 8);
static_assert(offsetof(RigidQueue, m_uiDeleteBatchSize) == 0xc && offsetof(RigidQueue, m_ppDeletedNodeBuffers) == 0x10);
static_assert(offsetof(RigidQueue, pMenuInterfaceManager) == 0x14 && offsetof(RigidQueue, iCount) == 0x18);
static_assert(sizeof(RigidQueue::Manager) == 16 && sizeof(RigidQueue::Manager::ThreadInterfaceEntry) == 8);

// The same empty pair initializer at 0096A2D0 is used for nodes and TLS slots.
template<> RigidQueue::LockFreeQueueEntry::LockFreeQueueEntry() : pNext(nullptr), tData(nullptr) {}
template<> RigidQueue::Manager::ThreadInterfaceEntry::ThreadInterfaceEntry()
    : uiThreadID(0), pInterface(nullptr) {}

// @fnv 0x006c65b0
template<> void* RigidQueue::AllocateInterface(unsigned int index)
{
    using namespace FnvObstacleQueue;
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true,
                           R"(..\BSMain\ThreadSafeStructures.h)", 0x95);
    auto** pair = reinterpret_cast<Node**>(m_ppDeletedNodeBuffers) + index * 2;
    return new Worker{reinterpret_cast<Queue*>(this), pair, pair + 1, 0, nullptr};
}

// @fnv 0x0044bbc0
template<> void RigidQueue::IncrementCount()
{
    _InterlockedIncrement(reinterpret_cast<volatile long*>(&iCount));
}

// @fnv 0x0044b730
template<> void RigidQueue::DecrementCount()
{
    _InterlockedDecrement(reinterpret_cast<volatile long*>(&iCount));
}

// @fnv 0x009611e0
template<> unsigned int RigidQueue::GetCount() const
{
    return iCount;
}

''')
    text = block(text, 'struct SpinLock6c67\n', 'struct FUN_006c6ae0_Base\n', '''// @fnv 0x006c6700
void FnvObstacleQueue::Queue::RemoveAll(bool destroying)
{
    lock.Lock(nullptr);
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x115);
    unsigned int capacity = manager->capacity;
    manager->DisposeObstacle(1);
    manager = nullptr;
    words18[0] = 0;
    while (Node* current = head) {
        Node* next = current->next;
        current->body = nullptr;
        delete current;
        head = next;
    }
    if (!destroying) {
        head = new Node{nullptr, {nullptr}};
        tail = head;
        manager = reinterpret_cast<FnvThreadInterface::Manager*>(new RigidQueue::Manager(capacity));
    }
    lock.Unlock();
}

''')
    text = block(text, '// Native LockFreeQueue<bhkRigidBody*> owns its pointer-array storage.',
                 'class FUN_006c6be0\n', '''// @fnv 0x006c6680
template<> RigidQueue::~LockFreeQueue()
{
    reinterpret_cast<FnvObstacleQueue::Queue*>(this)->RemoveAll(true);
    delete[] m_ppDeletedNodeBuffers;
}

''')
    return INCLUDE + '#include "LockFreeQueue.h"\nclass bhkRigidBody;\n' + text
