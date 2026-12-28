"""Exercise the owning PC clone/attachment/priority task operations on Win32."""
from test_x86_actor_stop import source, method
from test_x86_obstacle_queue import queue_support
from test_x86_pair_map import check
from x86_thread_interface import MANAGER, LOADER


def run():
    model, worker, files = map(source, (LOADER, MANAGER, 'tools/x64/fnv_native_queued_files.cpp'))
    shared = '\n'.join([
        queue_support('fnv_win32_reference_queue.h'),
        files[files.index('template<class T> BSTask<T>::BSTask()'):files.index('template class BSTask<__int64>;')],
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
    check('reference_queue', shared + '\n' + TEST, ('include/BSTask.h', 'include/RecursiveSpinLock.h'))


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


if __name__ == '__main__':
    run()
