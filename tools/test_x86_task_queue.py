"""Win32 production queue with real TLS/spin lock and observable node storage."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from test_x86_thread_interface import bodies
from x86_atomic_exchange import OWNER, EXTRA
from x86_task_queue import DEQUEUE, LOOKUP, POP, TASKS, VARIANT


def run():
    fetch, pop, retire, drain, scan = map(source, (DEQUEUE, POP, LOOKUP, TASKS, VARIANT))
    owner = source(OWNER)
    files = source('tools/x64/fnv_native_queued_files.cpp')
    flow = source('src/fallout/interface/interface.cpp')
    check('task_queue', '\n'.join([
        '#define WIN32_LEAN_AND_MEAN\n#define NOMINMAX\n#include <windows.h>\n#include <cassert>',
        '#include "fnv_win32_task_queue.h"\n#include "fnv_native_allocator.h"',
        bodies(),
        owner[owner.index('typedef long(__stdcall* InterlockedCompareExchange_t)'):owner.index('struct ObjB4037')],
        next(s for s in flow.splitlines() if s == 'void __cdecl ProgramFlow() {}'),
        method(source('src/unmapped/sleep.cpp'), 'void BSSleep(unsigned long auiMSec)'),
        method(source(EXTRA), 'void RecursiveSpinLock::Lock('),
        files[files.index('template<class T> BSTask<T>::BSTask()'):files.index('template class BSTask<__int64>;')],
        fetch[fetch.index('struct Container00c3e420\n'):fetch.index('// Deletes each ChangeData entry,')],
        method(pop, 'bool FnvTaskQueue::Queue::Pop('),
        method(fetch, 'bool FnvTaskQueue::Worker::TryDequeue('),
        method(retire, 'void FnvTaskQueue::Worker::Retire('),
        method(drain, 'void FnvTaskQueue::Worker::Drain('),
        scan[scan.index('namespace fnv_00c42b80 {'):scan.index('void FnvStartup::DestroySceneExtraData')],
        TEST,
    ]), ('include/BSTask.h', 'include/RecursiveSpinLock.h'))


TEST = r'''
using namespace FnvTaskQueue;
static int context = 9, freed, snapshots, dropped;
static Node* expected[4];
namespace FnvMemory {
int SetContext(int n) noexcept { int old = context; context = n; return old; }
static Node* buffer[4];
void* Allocate(size_t n, size_t align) noexcept {
    assert(context == 6 && !align && n == sizeof(buffer));
    ++snapshots;
    return buffer;
}
void Free(void* p) noexcept {
    assert(context == 6);
    if (p != buffer) {
        assert(freed < 4 && p == expected[freed++]);
        assert(!static_cast<Node*>(p)->retiredNext);
    }
}
}
struct Job final : FnvTaskReference::Task {
    ~Job() override { assert(!BackgroundTask); ++dropped; }
    void Run() override { assert(false); }
    void Finish() override { assert(false); }
};
struct Jobs final : Queue {
    Worker worker{};
    int calls = 0, pops = 0;
    void Reserved0() override { assert(false); }
    void Reserved2() override { assert(false); }
    void* CreateInterface(unsigned i) override {
        assert(i == 0 && lock.m_uiRecursionCount == 1);
        ++calls;
        return &worker;
    }
    void dec() override {
        assert(lock.m_uiOwningThreadID == GetCurrentThreadId());
        assert(head->value.p->BackgroundTask == 2);
        ++pops;
    }
};
static int popped;
void Container00c3e420::v0() { assert(false); }
void Container00c3e420::v1() { assert(false); }
void Container00c3e420::v2() { ++popped; }
int main() {
    DWORD slot = TlsAlloc();
    assert(slot != TLS_OUT_OF_INDEXES);
    FnvThreadInterface::Entry entries[2]{};
    FnvThreadInterface::Manager manager{2, slot, entries, 0};
    Jobs q;
    Node sentinel{}, first{}, last{};
    Node* hazards[4]{};
    q.retireLimit = 2;
    q.hazards = hazards;
    q.manager = &manager;
    q.worker = {&q, reinterpret_cast<volatile unsigned long*>(&hazards[0]),
               reinterpret_cast<volatile unsigned long*>(&hazards[1]), 0, nullptr};
    q.head = q.tail = &sentinel;
    Queue* queues[] = {&q};
    Container00c3e420 p;
    p.count = 1;
    p.items = queues;
    Ptr out{};
    out.Assign(new Job);
    auto pop = [&] { return p.LockFreePriorityQueue_NiPointer_IOTask_Pop(reinterpret_cast<int>(&out)); };
    assert(!pop() && !out.p && dropped == 1 && !popped);
    assert(!q.lock.m_uiOwningThreadID && !hazards[0] && !hazards[1]);
    first.value.Assign(new Job);
    last.value.Assign(new Job);
    sentinel.next = &first;
    first.next = &last;
    // Stale tail forces the helper path on the first pop.
    assert(pop() && q.tail == &first && q.head == &first && !first.value.p);
    assert(q.worker.retired == &sentinel && out.p->BackgroundTask == 1);
    hazards[3] = &sentinel;
    expected[0] = &first;
    assert(pop() && q.tail == &last && !last.value.p);
    assert(q.worker.retired == &sentinel && q.worker.retiredCount == 1);
    assert(q.pops == 2 && q.calls == 1 && popped == 2 && dropped == 2);
    assert(!hazards[0] && !hazards[1] && freed == 1 && snapshots == 1 && context == 9);
    assert(!pop() && !out.p && dropped == 3 && !q.lock.m_uiRecursionCount);
    hazards[3] = nullptr;
    expected[1] = &sentinel;
    q.worker.Drain();
    assert(freed == 2 && snapshots == 2 && context == 9 && !q.worker.retiredCount);
    assert(TlsFree(slot));
}
'''


if __name__ == '__main__':
    run()
