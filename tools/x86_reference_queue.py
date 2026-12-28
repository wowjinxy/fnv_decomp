"""Win32: owning task queues reached through 00449210/40/80."""
from x86_doors import block, edit
from x86_thread_interface import LOADER, MANAGER
from x86_reference_reset import LIBRARY, INTERFACE, SLOTS, constructors, cleanup, interface, slots

IO = 'src/unmapped/iomanager.cpp'
HEADER = '#include "fnv_win32_reference_queue.h"\n'


def loader(text):
    text = block(text, 'struct E_00449210\n{\n    void LockFreeQueue_NiPointer_IOTask_Push(int);',
                 'extern int DAT_0101732c;', '''// @fnv 0x00449210
void FnvReferenceQueue::Priority::Push(int index, const Ptr& task)
{
    items[index]->Push(task);
    OnPush();
}

// @fnv 0x00449280
bool FnvReferenceQueue::Queue::Pop(Ptr& output)
{
    lock.Lock(nullptr);
    bool ok = FnvThreadInterface::Get<Worker>(this)->Pop(output);
    lock.Unlock();
    return ok;
}

''')
    text = block(text, 'struct LockedResult\n', 'void _Deallocate(void*);', '''// @fnv 0x00449240
void FnvReferenceQueue::Queue::Push(const Ptr& task)
{
    lock.Lock(nullptr);
    FnvThreadInterface::Get<Worker>(this)->Push(task);
    lock.Unlock();
}

''')
    text = block(text, 'struct NodeX;\n', 'struct Item44F950;', '''// @fnv 0x0044cec0
bool FnvReferenceQueue::Worker::Pop(Ptr& output)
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
            output.Assign(nullptr);
            return false;
        }
        if (head == tail) {
            ::CompareAndSwapEx(reinterpret_cast<volatile long*>(&queue->tail),
                               reinterpret_cast<long>(next), reinterpret_cast<long>(tail));
            continue;
        }
        output.Assign(next->value.p);
        if (::CompareAndSwapEx(reinterpret_cast<volatile long*>(&queue->head),
                               reinterpret_cast<long>(next), reinterpret_cast<long>(head))) {
            queue->OnPop();
            next->value.Assign(nullptr);
            break;
        }
    }
    *hp0 = nullptr;
    *hp1 = nullptr;
    Retire(head);
    return true;
}

''')
    text = block(text, 'namespace fnv_00442580 {', 'struct ML2\n', 'namespace fnv_00442580 {\n')
    text = edit(text, '    char pad[0x38];\n    Sub* p;', '    char pad[0x38];\n    FnvReferenceQueue::Queue* p;')
    text = edit(text, '''        GlobalObject_00528cb0 g(apQueuedReference);
        p->LockFreeQueue_NiPointer_IOTask_Push(&g);''', '''        FnvReferenceQueue::Local ref(reinterpret_cast<FnvTaskReference::Task*>(apQueuedReference));
        p->Push(ref);''')
    text = block(text, 'namespace fnv_00440710 {', 'struct FUN_00440710_t\n', 'namespace fnv_00440710 {\n')
    text = edit(text, '    E_00449210* q;', '    FnvReferenceQueue::Queue* q;')
    text = edit(text, '    QueueObj o(aiValue);\n    q->LockFreeQueue_NiPointer_IOTask_Push(&o);',
                '''    FnvReferenceQueue::Local task(reinterpret_cast<FnvTaskReference::Task*>(aiValue));
    q->Push(task);''')
    text = block(text, 'namespace fnv_00448c10 {', 'struct Obj\n', 'namespace fnv_00448c10 {\n')
    text = block(text, '    GlobalObject_00528cb0 iter(0);\n    ((Q449*)', '    return true;', '''    FnvReferenceQueue::Local iter;
    auto& q = *reinterpret_cast<FnvReferenceQueue::Queue**>(self + 0x1c);
    q->Pop(iter);
    while (iter.p) {
        reinterpret_cast<Obj*>(iter.p)->Release();
        q->Pop(iter);
    }
''')
    text = block(text, 'struct QHeadPtr\n{\n    void* p;\n    QHeadPtr(int);', 'struct VTask\n', '')
    text = edit(text, 'fnv_00442350::QHeadPtr spqueuedReference(0);', 'FnvReferenceQueue::Local spqueuedReference;')
    text = edit(text, 'pCloneReferencesQueue->LockFreeQueue_NiPointer_IOTask_Pop(&spqueuedReference);',
                'reinterpret_cast<FnvReferenceQueue::Queue*>(pCloneReferencesQueue)->Pop(spqueuedReference);', 2)
    text = edit(text, '(QueuedReference*)(unsigned int)*(fnv_00442350::Flt*)&spqueuedReference',
                'reinterpret_cast<QueuedReference*>(spqueuedReference.p)')
    return edit(text, '*(fnv_00442350::Flt*)&spqueuedReference', 'spqueuedReference.p', 2)


def worker(text):
    # The preceding QHeadPtr/Dest declarations also belong to the map.
    text = block(text, 'struct HandlerRegistration\n', 'struct MemoryScope\n', '''// @fnv 0x0044cd40
void FnvReferenceQueue::Worker::Push(const Ptr& task)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0x76);
    auto* node = new Node;
    node->value.Assign(task.p);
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
            ::CompareAndSwapEx(reinterpret_cast<volatile long*>(&queue->tail),
                               reinterpret_cast<long>(next), reinterpret_cast<long>(tail));
            continue;
        }
        if (::CompareAndSwapEx(reinterpret_cast<volatile long*>(&tail->next),
                               reinterpret_cast<long>(node), 0)) {
            queue->OnPush();
            break;
        }
    }
    ::CompareAndSwapEx(reinterpret_cast<volatile long*>(&queue->tail),
                       reinterpret_cast<long>(node), reinterpret_cast<long>(tail));
    *hp0 = nullptr;
}

''')
    text = block(text, 'struct X6f74f0\n', 'void __cdecl ProgramFlow();\nint __fastcall ClearLowBit', '''// @fnv 0x0044e4f0
void FnvReferenceQueue::Worker::Retire(Node* node)
{
    node->value.Assign(nullptr);
    node->retiredNext = retired;
    retired = node;
    if (++retiredCount == queue->retireLimit)
        Scan();
}

''')
    text = block(text, 'struct FUN_0044ed50_Class\n', 'void __cdecl operator delete(void*);\nstruct FUN_0044f200_Class', '')
    text = block(text, 'struct B44DD40HeadPtr\n', '// Thin cdecl wrapper that forwards directly to the kernel32 TLS allocator.',
                 '''// @fnv 0x0044dd40
FnvReferenceQueue::Node::~Node()
{
    if (value.p)
        FnvTaskReference::Release(value.p);
}

''')
    text = block(text, 'struct FUN_0044f400_class\n', 'extern int DAT_011afe88;', '''// @fnv 0x0044f400
void FnvReferenceQueue::Worker::Drain()
{
    while (retiredCount)
        Scan();
}

''')
    text = block(text, 'struct FUN_0044f3b0_Class : FUN_0044f400_class', 'namespace fnv_00450b90 {', '''// @fnv 0x0044f3b0
void* FnvReferenceQueue::Worker::Dispose(unsigned flags)
{
    Drain();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

''')
    return block(text, 'struct AutoMemX\n', 'struct FUN_0044e120_Class\n', '''// @fnv 0x0044eed0
void FnvReferenceQueue::Worker::Scan()
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_TASK_OVERHEAD, true, kThreadSafeStructuresSourceFile, 0xd0);
    unsigned slots = queue->manager->capacity * 2;
    Node** active = new Node*[slots];
    memmove(active, queue->hazards, slots * sizeof(Node*));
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
            // +4 is no longer an owning slot. Clear the link before the
            // deleting destructor (0044ED50) checks that word for a task.
            node->value = Ptr{nullptr};
            delete node;
        }
    }
    delete[] active;
    retired = kept;
    retiredCount = count;
}

''')


def reference_queue(text, path):
    if path == LOADER:
        text = loader(text)
        text = block(text, 'struct Cls4b500\n', 'struct Cls4c760\n', '')
        text = edit(text, 'm_1c = new Cls4b500(10, 8);', 'm_1c = new LockFreeQueue<NiPointer<AttachDistant3DTask> >(10, 8);')
        text = block(text, 'class C4422C0Object\n', '// @fnv 0x004422c0', '')
        text = edit(text, 'delete (C4422C0Object*)pCloneReferencesQueue;',
                    'delete reinterpret_cast<LockFreeQueue<NiPointer<QueuedReference> >*>(pCloneReferencesQueue);')
    elif path == MANAGER:
        return cleanup(worker(text))
    elif path == INTERFACE:
        return interface(text)
    elif path == SLOTS:
        return slots(text)
    elif path == LIBRARY:
        return constructors(text)
    elif path == IO:
        text = block(text, 'struct QHeadPtr\n', 'struct FUN_0043d6b0_shell\n', '')
        text = edit(text, '    QHeadPtr head(apTask);', '    FnvReferenceQueue::Local head(apTask);')
        text = edit(text, '(*(C_00449210**)((char*)this + 0x64))->LockFreePriorityQueue_NiPointer_IOTask_Push(apTask->GetPriority(), &head);',
                    '(*reinterpret_cast<FnvReferenceQueue::Priority**>((char*)this + 0x64))->Push(apTask->GetPriority(), head);')
    else:
        return text
    return HEADER + text
