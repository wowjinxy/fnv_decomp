"""Both Win32 obstacle paths use real TLS, locks, CAS and node reclamation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_thread_interface import bodies
from x86_atomic_exchange import OWNER, EXTRA
from x86_obstacle_queue import MANAGER, WORKER, SCAN
from x86_thread_interface import MANAGER as TLS, LOADER, STRUCTURES


def run():
    owner, model, flow = map(source, (OWNER, LOADER, 'src/fallout/interface/interface.cpp'))
    paths, worker = map(source, (MANAGER, WORKER))
    filename = source(STRUCTURES)
    check('obstacle_queue', '\n'.join([
        '#define WIN32_LEAN_AND_MEAN\n#define NOMINMAX\n#include <windows.h>\n#include <cassert>',
        '#include "fnv_win32_obstacle_queue.h"\n#include "MEM_CONTEXT.h"\n#include "AutoMemContext.h"',
        filename[filename.index('extern "C" const char kThreadSafeStructuresSourceFile'):],
        bodies(),
        owner[owner.index('typedef long(__stdcall* InterlockedCompareExchange_t)'):owner.index('struct ObjB4037')],
        next(s for s in flow.splitlines() if s == 'void __cdecl ProgramFlow() {}'),
        method(source('src/unmapped/sleep.cpp'), 'void BSSleep(unsigned long auiMSec)'),
        method(source(EXTRA), 'void RecursiveSpinLock::Lock('),
        method(model, 'bool __cdecl CompareAndSwapEx(long volatile*'),
        method(source(TLS), 'void _TlsFree(unsigned long param_1)'),
        method(paths, 'void FnvObstacleQueue::Queue::Push('),
        method(paths, 'bool FnvObstacleQueue::Queue::Pop('),
        paths[paths.index('struct FUN_006c1c70_shell'):paths.index('// Havok listener access: GetLocal', paths.index('struct FUN_006c1c70_shell'))],
        worker[worker.index('namespace FnvObstacleQueue {'):worker.index('struct DummyRef\n')],
        method(worker, 'void FnvObstacleQueue::Worker::Retire('),
        method(worker, 'void FnvObstacleQueue::Worker::Drain('),
        method(worker, 'void* FnvObstacleQueue::Worker::Dispose('),
        method(worker, 'void FnvThreadInterface::Manager::DestroyObstacleEntries()'),
        method(source(SCAN), 'void FnvObstacleQueue::Worker::Scan()'),
        TEST,
    ]), ('include/RecursiveSpinLock.h',))


TEST = r'''
using namespace FnvObstacleQueue;
using FnvThreadInterface::Entry;
using FnvThreadInterface::Manager;
int depth, scans, pushes;
AutoMemContext::AutoMemContext(MEM_CONTEXT n, bool track, const char* file, int line)
{
    assert(!depth && n == 6 && track && file == kThreadSafeStructuresSourceFile);
    ++depth;
    if (line == 0xd0) ++scans;
    else { assert(line == 0x76); ++pushes; }
}
AutoMemContext::~AutoMemContext() { assert(depth == 1); --depth; }

struct TestQueue final : Queue {
    void* CreateInterface(unsigned int index) override {
        assert(!index && lock.m_uiRecursionCount == 1);
        return new Worker{this, hazards, hazards+1};
    }
    void OnPush() override { assert(lock.m_uiRecursionCount == 1); ++words18[0]; }
    void OnPop() override { assert(lock.m_uiRecursionCount == 1); --words18[0]; }
    unsigned Count() override { return words18[0]; }
    TestQueue() {
        words18[0] = 0;
        head = tail = new Node{};
        retireLimit = 2;
        hazards = new Node*[4]{};
        manager = new Manager{2, TlsAlloc(), new Entry[2]{}, 0};
        assert(manager->tlsIndex != TLS_OUT_OF_INDEXES);
    }
    ~TestQueue() override {
        assert(!Count() && head == tail && !head->next);
        manager->DestroyObstacleEntries();
        delete manager;
        delete head;
        delete[] hazards;
    }
};
struct Layout {
    unsigned char prefix[0x60];
    TestQueue add, remove;
};
static_assert(offsetof(Layout, add)==0x60 && offsetof(Layout, remove)==0xa0);
int main()
{
    int a = 7, b = 21;
    {
        Layout q;
        auto& add = q.add;
        auto& remove = q.remove;
        void* value = &a;
        assert(!add.Pop(&value) && !value);
        reinterpret_cast<FUN_006c1c70_shell*>(&q)->NavMeshObstacleManager_AddObstacleToUpdateList((int)&a);
        reinterpret_cast<FUN_006c1c90_shell*>(&q)->ForwardToSubObject(&b);
        assert(add.Count() == 1 && remove.Count() == 1);
        Node* saved = add.head;
        add.tail = add.head; // help finish a pending tail change on push
        add.Push(&b);
        add.hazards[3] = saved;
        assert(add.Pop(&value) && value == &a);
        add.tail = add.head; // same case on pop
        assert(add.Pop(&value) && value == &b && !add.Count());
        auto* worker = static_cast<Worker*>(TlsGetValue(add.manager->tlsIndex));
        assert(worker->retired == saved && worker->retiredCount == 1);
        assert(scans == 1 && !add.hazards[0] && !add.hazards[1] && !add.lock.m_uiRecursionCount);
        assert(!add.Pop(&value) && !value);
        add.hazards[3] = nullptr;
        assert(remove.Pop(&value) && value == &b && !remove.Count());
        assert(!remove.hazards[0] && !remove.hazards[1]);
        assert(add.manager->claimed == 1 && remove.manager->claimed == 1);
        assert(!depth && pushes == 3);
    }
    assert(scans == 3 && !depth && a == 7 && b == 21);
}
'''


if __name__ == '__main__':
    run()
