"""Exercise the owning PC clone/attachment/priority task operations on Win32."""
from test_x86_actor_stop import source, method
from test_x86_obstacle_queue import queue_support
from test_x86_pair_map import check
from x86_thread_interface import MANAGER, LOADER
from x86_curve_owners import definition
from x86_reference_reset import INCLUDES, INTERFACE, LIBRARY, SLOTS


def queue_methods(model, worker):
    return '\n'.join([
        method(model, 'void FnvReferenceQueue::Queue::Push('),
        method(model, 'void FnvReferenceQueue::Priority::Push('),
        method(model, 'bool FnvReferenceQueue::Queue::Pop('),
        method(model, 'bool FnvReferenceQueue::Worker::Pop('),
        method(worker, 'void FnvReferenceQueue::Worker::Push('),
        method(worker, 'FnvReferenceQueue::Node::~Node()'),
        method(worker, 'void FnvReferenceQueue::Worker::Retire('),
        method(worker, 'void FnvReferenceQueue::Worker::Drain('),
        method(worker, 'void* FnvReferenceQueue::Worker::Dispose('),
        method(worker, 'void FnvReferenceQueue::Worker::Scan()'),
    ])


def queue_storage(worker):
    interface, library = map(source, (INTERFACE, LIBRARY))
    return '\n'.join([
        INCLUDES,
        method(source(SLOTS), 'void FnvThreadInterface::Manager::DestroyReferenceEntries()'),
        method(worker, 'void* FnvThreadInterface::Manager::DisposeReference('),
        library[library.index('template<> LockFreeQueue<NiPointer<QueuedReference> >::Manager::ThreadInterfaceEntry'):],
        interface[interface.index('static_assert(sizeof(CloneQueue)'):interface.index('void* __cdecl FUN_00401460(void*, const void*, unsigned int);')],
        method(worker, 'void FnvReferenceQueue::Queue::RemoveAll('),
        method(worker, 'template<> CloneQueue::~LockFreeQueue()'),
        method(worker, 'template<> AttachQueue::~LockFreeQueue()'),
        'template<> ' + method(library, 'LockFreeQueue<NiPointer<QueuedReference> >::LockFreeQueue('),
        method(interface, 'template<> AttachQueue::LockFreeQueue('),
    ])


def run():
    model, worker, files = map(source, (LOADER, MANAGER, 'tools/x64/fnv_native_queued_files.cpp'))
    shared = '\n'.join([
        queue_support('fnv_win32_reference_queue.h'),
        files[files.index('template<class T> BSTask<T>::BSTask()'):files.index('template class BSTask<__int64>;')],
        queue_methods(model, worker),
    ])
    headers = ('include/BSTask.h', 'include/RecursiveSpinLock.h')
    check('reference_queue', shared + '\n' + TEST, headers)
    check('reference_reset', '\n'.join([
        shared, INCLUDES,
        definition(model, 'InterfacedClass::InterfacedClass()'),
        method(source(INTERFACE), 'InterfacedClass::~InterfacedClass()'),
        method(worker, 'unsigned int __cdecl _TlsAlloc()'),
        queue_storage(worker),
        'static int drops;',
        TEST[TEST.index('struct Job final'):TEST.index('struct Jobs final')],
        RESET,
    ]), headers + ('include/LockFreeQueue.h', 'include/InterfacedClass.h',
                   'include/LockFreeQueue_LockFreeQueueNode.h', 'include/NiPointer.h'))


TEST = r'''
using namespace FnvReferenceQueue;
static int depth, pushes, scans, drops;
AutoMemContext::AutoMemContext(MEM_CONTEXT n, bool track, const char* file, int line)
{
    assert(n == 6 && track && file == kThreadSafeStructuresSourceFile);
    if (line == 0x76) ++pushes;
    else { assert(line == 0xd0); ++scans; }
    ++depth;
}
AutoMemContext::~AutoMemContext() { assert(depth > 0); --depth; }
struct Job final : FnvTaskReference::Task {
    ~Job() override { assert(!BackgroundTask); ++drops; }
    void Run() override { assert(false); }
    void Finish() override { assert(false); }
};
struct Jobs final : Queue {
    Worker worker{};
    unsigned count = 0;
    void* CreateInterface(unsigned i) override {
        assert(!i && lock.m_uiRecursionCount == 1);
        return &worker;
    }
    void OnPush() override {
        assert(lock.m_uiOwningThreadID == GetCurrentThreadId());
        assert(hazards[0] == tail && tail->next && tail->next->value.p->BackgroundTask >= 2);
        ++count;
    }
    void OnPop() override {
        assert(hazards[1] == head && head->value.p->BackgroundTask >= 2);
        assert(count);
        --count;
    }
    unsigned Count() const override { return count; }
};
struct Priorities final : Priority {
    int calls = 0;
    void OnPush() override {
        assert(!items[1]->lock.m_uiRecursionCount && items[1]->Count() == 1);
        ++calls;
    }
};
int main()
{
    auto slot = TlsAlloc();
    assert(slot != TLS_OUT_OF_INDEXES);
    FnvThreadInterface::Entry entries[2]{};
    FnvThreadInterface::Manager manager{2, slot, entries, 0};
    Jobs q;
    Node* hazards[4]{};
    q.manager = &manager;
    q.hazards = hazards;
    q.retireLimit = 2;
    q.worker = {&q, hazards, hazards+1, 0, nullptr};
    auto* sentinel = q.tail = q.head = new Node;
    Queue* items[]{nullptr, &q};
    Priorities priorities;
    priorities.items = items;
    auto* a = new Job;
    auto* b = new Job;
    {
        Local input(a);
        priorities.Push(1, input);
        assert(priorities.calls == 1 && a->BackgroundTask == 2);
        q.tail = sentinel; // enqueue must advance the stale tail first
        q.Push(input);
        assert(a->BackgroundTask == 3 && q.Count() == 2);
    }
    q.Push(Local(b));
    assert(a->BackgroundTask == 2 && b->BackgroundTask == 1);
    Local result;
    hazards[2] = sentinel;
    q.tail = sentinel; // dequeue must also help a stale tail
    assert(q.Pop(result) && result.p == a && a->BackgroundTask == 2);
    assert(q.Pop(result) && result.p == a && a->BackgroundTask == 1);
    assert(scans == 1 && q.worker.retired == sentinel && q.worker.retiredCount == 1);
    hazards[2] = nullptr;
    assert(q.Pop(result) && result.p == b && drops == 1 && b->BackgroundTask == 1);
    assert(scans == 2 && !q.worker.retiredCount && !q.Count());
    assert(!q.Pop(result) && !result.p && drops == 2);
    assert(q.head == q.tail && !q.head->value.p && !hazards[0] && !hazards[1]);
    q.Push(Local(new Job));
    assert(q.Pop(result) && result.p && q.worker.retiredCount == 1);
    assert(q.worker.Dispose(0) == &q.worker && !q.worker.retiredCount && scans == 3);
    assert(!q.Pop(result) && drops == 3 && pushes == 4 && !depth);
    assert(!q.lock.m_uiRecursionCount && manager.claimed == 1);
    delete q.head;
    assert(TlsFree(slot));
}
'''


RESET = r'''
using namespace FnvReferenceQueue;
static int depth, scans, managers;
AutoMemContext::AutoMemContext(MEM_CONTEXT n, bool track, const char* file, int line)
{
    assert(n == 6 && track);
    if (line == 0x95)
        assert(!strcmp(file, R"(d:\_fallout3\platforms\common\code\bsmain\ThreadSafeStructures.h)"));
    else {
        assert(file == kThreadSafeStructuresSourceFile);
        if (line == 20) ++managers;
        else if (line == 0xd0) ++scans;
        else assert(line == 0xfd || line == 0x115 || line == 0x76);
    }
    ++depth;
}
AutoMemContext::~AutoMemContext() { assert(depth > 0); --depth; }
int main()
{
    {
        CloneQueue a(10, 8);
        AttachQueue b(10, 8);
        auto& clone = reinterpret_cast<Queue&>(a);
        auto& attach = reinterpret_cast<Queue&>(b);
        assert(managers == 2 && clone.manager != attach.manager);
        assert(clone.manager->capacity == 10 && attach.retireLimit == 8);
        auto* last = static_cast<Worker*>(b.AllocateInterface(9));
        assert(last->queue == &attach && last->hp0 == attach.hazards+18 && last->hp1 == attach.hazards+19);
        attach.manager->entries[9].value = last;
        last->Retire(new Node);
        auto* same = new Job;
        attach.Push(Local(same));
        for (int i = 0; i < 9; ++i)
            clone.Push(Local(same));
        assert(same->BackgroundTask == 10 && a.GetCount() == 9 && b.GetCount() == 1);
        Local result;
        for (int i = 0; i < 8; ++i)
            assert(clone.Pop(result) && result.p == same);
        assert(scans == 1 && same->BackgroundTask == 3);
        auto* peer = TlsGetValue(attach.manager->tlsIndex);
        auto** slots = clone.hazards;
        clone.RemoveAll(false);
        assert(!clone.Count() && !clone.lock.m_uiRecursionCount && !clone.manager->claimed);
        assert(clone.head == clone.tail && !clone.head->value.p && clone.hazards == slots);
        assert(same->BackgroundTask == 2 && managers == 3 && peer == TlsGetValue(attach.manager->tlsIndex));
        clone.Push(Local(new Job));
        assert(attach.Pop(result) && result.p == same && same->BackgroundTask == 1);
        assert(!attach.Pop(result) && !result.p && drops == 1 && !depth);
    }
    assert(scans == 3 && drops == 2 && !depth);
}
'''


if __name__ == '__main__':
    run()
