"""Win32 navigation obstacle queues, not the owning I/O task specialization."""
from x86_doors import block, edit
from x86_obstacle_reset import managers, reset, reset_calls

MANAGER = 'src/fallout_shared/pathfinding/navmeshobstaclemanager.cpp'
DEACTIVATE = 'src/fallout_shared/pathfinding/navmeshobstaclemanager_nogf_variant.cpp'
WORKER = 'src/staging/blk_006c0000_od.cpp'
SCAN = 'src/fallout_shared/speedtree/bstreemanager.cpp'
HEADER = '#include "fnv_win32_obstacle_queue.h"\n'


def manager(text):
    text = block(text, 'struct FUN_006c5ff0_cls\n', 'struct FUN_006c1c70_shell\n', '')
    text = block(text, 'struct FUN_006c5ff0_shell\n{\n    void __thiscall', 'struct FUN_006c1c90_shell\n', '')
    text = edit(text, '((FUN_006c5ff0_cls*)((char*)this + 0x60))->LockFreeQueue_bhkRigidBody_Push(&apRigidBody);',
                'reinterpret_cast<FnvObstacleQueue::Queue*>((char*)this + 0x60)->Push(reinterpret_cast<void*>(apRigidBody));')
    text = edit(text, '((FUN_006c5ff0_shell*)((char*)this + 0xa0))->LockFreeQueue_bhkRigidBody_Push(&apArg);',
                'reinterpret_cast<FnvObstacleQueue::Queue*>((char*)this + 0xa0)->Push(apArg);')
    text = block(text, 'struct C006c6fe0\n', 'namespace fnv_006c0260 {', '''// @fnv 0x006c6030
bool FnvObstacleQueue::Queue::Pop(void** out)
{
    lock.Lock(nullptr);
    bool ok = FnvThreadInterface::Get<Worker>(this)->Pop(out);
    lock.Unlock();
    return ok;
}

''')
    return block(text, 'namespace fnv_006c5ff0 {', 'struct PendingRefs0c80\n', '''// @fnv 0x006c5ff0
void FnvObstacleQueue::Queue::Push(void* const& body)
{
    lock.Lock(nullptr);
    FnvThreadInterface::Get<Worker>(this)->Push(body);
    lock.Unlock();
}

''')


def worker(text):
    text = block(text, 'struct FUN_006c75f0_Class\n', 'extern int DAT_0106c814;',
                 '''// @fnv 0x006c75f0
void FnvObstacleQueue::Worker::Drain()
{
    while (retiredCount)
        Scan();
}

''')
    text = block(text, 'struct FUN_006c75c0_Class : public FUN_006c75f0_Class',
                 'void __cdecl Deallocate(void*);\nstruct M24', '''// @fnv 0x006c75c0
void* FnvObstacleQueue::Worker::Dispose(unsigned int flags)
{
    Drain();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')
    text = block(text, 'namespace fnv_006c6e60 {', 'struct DummyRef\n', '''bool __cdecl CompareAndSwapEx(long volatile*, long, long);

namespace FnvObstacleQueue {
static bool Swap(Node* volatile* address, Node* value, Node* expected)
{
    return ::CompareAndSwapEx(reinterpret_cast<volatile long*>(address),
                              reinterpret_cast<long>(value), reinterpret_cast<long>(expected));
}

// @fnv 0x006c6e60
void Worker::Push(void* const& body)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x76);
    auto* node = new Node{nullptr, {body}};
    Node* tail;
    for (;;) {
        tail = queue->tail;
        *hp0 = tail;
        if (tail != queue->tail)
            continue;
        Node* next = tail->next;
        if (tail != queue->tail)
            continue;
        if (next) {
            Swap(&queue->tail, next, tail);
            continue;
        }
        if (Swap(&tail->next, node, nullptr)) {
            queue->OnPush();
            break;
        }
    }
    Swap(&queue->tail, node, tail);
    *hp0 = nullptr;
}

// @fnv 0x006c6fe0
bool Worker::Pop(void** out)
{
    Node* head;
    for (;;) {
        head = queue->head;
        *hp0 = head;
        if (head != queue->head)
            continue;
        Node* tail = queue->tail;
        Node* next = head->next;
        *hp1 = next;
        if (head != queue->head)
            continue;
        if (!next) {
            *hp0 = nullptr;
            *out = nullptr;
            return false;
        }
        if (head == tail) {
            Swap(&queue->tail, next, tail);
            continue;
        }
        *out = next->body;
        if (Swap(&queue->head, next, head)) {
            queue->OnPop();
            next->body = nullptr;
            break;
        }
    }
    *hp0 = nullptr;
    *hp1 = nullptr;
    Retire(head);
    return true;
}
}

''')
    text = block(text, 'struct AlchEquip\n', 'struct FUN_006c7850\n', '''// @fnv 0x006c7560
void FnvObstacleQueue::Worker::Retire(Node* node)
{
    node->body = nullptr;
    node->retiredNext = retired;
    retired = node;
    if (++retiredCount == queue->retireLimit)
        Scan();
}

''')
    return block(text, 'void __cdecl _TlsFree(void* pvMem);\n\nclass FUN_006c75c0',
                 'struct NavMeshEdgeData;', '''void __cdecl _TlsFree(unsigned long);

// @fnv 0x006c74a0
void FnvThreadInterface::Manager::DestroyObstacleEntries()
{
    for (unsigned i = 0; i < capacity; ++i) {
        auto* worker = static_cast<FnvObstacleQueue::Worker*>(entries[i].value);
        if (worker)
            worker->Dispose(1);
    }
    ::operator delete(entries);
    _TlsFree(tlsIndex);
}

''')


def obstacle_queue(text, path):
    if path == MANAGER:
        text = reset_calls(manager(text))
    elif path == DEACTIVATE:
        text = block(text, 'struct S006c4ad0_Queue\n', 'struct S006c4ad0_Body\n', '')
        text = block(text, '    S006c4ad0_Queue queueA0;', '    S006c4ad0_Map mapE0;',
                     '    alignas(32) unsigned char queueA0[sizeof(FnvObstacleQueue::Queue)];\n')
        text = edit(text, '// @fnv 0x006c4ad0', '''static_assert(offsetof(ObsMgr, queueA0) == 0xa0 && offsetof(ObsMgr, mapE0) == 0xe0);
// @fnv 0x006c4ad0''')
        text = edit(text, '    unsigned int count = queueA0.Count();',
                    '''    auto& queue = *reinterpret_cast<FnvObstacleQueue::Queue*>(queueA0);
    unsigned int count = queue.Count();''')
        text = edit(text, '        S006c4ad0_Body* body;\n        queueA0.LockFreeQueue_bhkRigidBody_Pop(&body);',
                    '''        void* borrowed;
        queue.Pop(&borrowed);
        auto* body = static_cast<S006c4ad0_Body*>(borrowed);''')
    elif path == WORKER:
        text = reset(worker(text))
    elif path == SCAN:
        text = block(text, 'void* CopyMemoryBlock(void* dst, const void* src, unsigned int size);',
                     'void __cdecl SetMode664(', '''// @fnv 0x006c7610
void FnvObstacleQueue::Worker::Scan()
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0xd0);
    unsigned int slots = queue->manager->capacity * 2;
    Node** active = new Node*[slots];
    memmove(active, queue->hazards, slots * sizeof(Node*));
    Node* kept = nullptr;
    unsigned int count = 0;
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
            node->retiredNext = nullptr;
            delete node;
        }
    }
    delete[] active;
    retired = kept;
    retiredCount = count;
}

''')
    else:
        return managers(text, path)
    return HEADER + text
