"""Both Win32 obstacle paths use real TLS, locks, CAS and node reclamation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_thread_interface import bodies
from x86_atomic_exchange import OWNER, EXTRA
from x86_obstacle_queue import MANAGER, WORKER, SCAN
from x86_thread_interface import MANAGER as TLS, LOADER, STRUCTURES
from x86_curve_owners import definition


def queue_support(header):
    owner, model, flow = map(source, (OWNER, LOADER, 'src/fallout/interface/interface.cpp'))
    filename = source(STRUCTURES)
    return '\n'.join([
        '#define WIN32_LEAN_AND_MEAN\n#define NOMINMAX\n#include <windows.h>\n#include <cassert>',
        f'#include "{header}"\n#include "MEM_CONTEXT.h"\n#include "AutoMemContext.h"',
        filename[filename.index('extern "C" const char kThreadSafeStructuresSourceFile'):],
        bodies(),
        owner[owner.index('typedef long(__stdcall* InterlockedCompareExchange_t)'):owner.index('struct ObjB4037')],
        next(s for s in flow.splitlines() if s == 'void __cdecl ProgramFlow() {}'),
        method(source('src/unmapped/sleep.cpp'), 'void BSSleep(unsigned long auiMSec)'),
        method(source(EXTRA), 'void RecursiveSpinLock::Lock('),
        method(model, 'bool __cdecl CompareAndSwapEx(long volatile*'),
        method(source(TLS), 'void _TlsFree(unsigned long param_1)'),
    ])


def run():
    paths, worker, model = map(source, (MANAGER, WORKER, LOADER))
    shared = '\n'.join([
        queue_support('fnv_win32_obstacle_queue.h'),
        method(paths, 'void FnvObstacleQueue::Queue::Push('),
        method(paths, 'bool FnvObstacleQueue::Queue::Pop('),
        paths[paths.index('struct FUN_006c1c70_shell'):paths.index('// Havok listener access: GetLocal', paths.index('struct FUN_006c1c70_shell'))],
        worker[worker.index('namespace FnvObstacleQueue {'):worker.index('struct DummyRef\n')],
        method(worker, 'void FnvObstacleQueue::Worker::Retire('),
        method(worker, 'void FnvObstacleQueue::Worker::Drain('),
        method(worker, 'void* FnvObstacleQueue::Worker::Dispose('),
        method(worker, 'void FnvThreadInterface::Manager::DestroyObstacleEntries()'),
        method(source(SCAN), 'void FnvObstacleQueue::Worker::Scan()'),
    ])
    headers = ('include/RecursiveSpinLock.h',)
    check('obstacle_queue', shared + '\n' + TEST, headers)
    library = source('src/bsmain/threadsafestructures.inl')
    check('obstacle_reset', shared + '\n' + '\n'.join([
        '#include "fnv_win32_interface_manager.h"\n#include "LockFreeQueue.h"\nclass bhkRigidBody;',
        definition(model, 'InterfacedClass::InterfacedClass()'),
        method(source('src/unmapped/threadsafestructures.cpp'), 'InterfacedClass::~InterfacedClass()'),
        method(source(TLS), 'unsigned int __cdecl _TlsAlloc()'),
        worker[worker.index('using RigidQueue ='):worker.index('// @fnv 0x006d32c0')],
        'template<> ' + method(library, 'ThreadInterfaceManager<LockFreeQueue<bhkRigidBody*>::QueueDeleteManagerTag>::ThreadInterfaceManager('),
        method(worker, 'void* FnvThreadInterface::Manager::DisposeObstacle('),
        method(worker, 'void FnvObstacleQueue::Queue::RemoveAll('),
        method(worker, 'template<> RigidQueue::~LockFreeQueue()'),
        'template<> ' + method(library, 'LockFreeQueue<bhkRigidBody*>::LockFreeQueue('),
        RESET,
    ]), headers + ('include/LockFreeQueue.h', 'include/InterfacedClass.h', 'include/LockFreeQueue_LockFreeQueueNode.h'))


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
    unsigned Count() const override { return words18[0]; }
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


RESET = r'''
static int depth, scans, managers, workers;
AutoMemContext::AutoMemContext(MEM_CONTEXT n, bool track, const char* file, int line)
{
    assert(n == 6 && track);
    if (line == 0x95) {
        assert(!strcmp(file, R"(..\BSMain\ThreadSafeStructures.h)"));
        ++workers;
    } else {
        assert(file == kThreadSafeStructuresSourceFile);
        if (line == 20) ++managers;
        else if (line == 0xd0) ++scans;
        else assert(line == 0xfd || line == 0x115 || line == 0x76);
    }
    ++depth;
}
AutoMemContext::~AutoMemContext() { assert(depth > 0); --depth; }
struct RealPaths {
    unsigned char prefix[0x60];
    RigidQueue add{7,8}, remove{7,8};
};
static_assert(offsetof(RealPaths, add)==0x60 && offsetof(RealPaths, remove)==0xa0);
int main()
{
    int a = 1, b = 2;
    {
        RealPaths paths;
        auto& add = reinterpret_cast<FnvObstacleQueue::Queue&>(paths.add);
        auto& remove = reinterpret_cast<FnvObstacleQueue::Queue&>(paths.remove);
        assert(managers == 2 && !workers && add.manager->capacity == 7 && add.retireLimit == 8);
        auto* last = static_cast<FnvObstacleQueue::Worker*>(paths.add.AllocateInterface(6));
        assert(last->queue == &add && last->hp0 == add.hazards+12 && last->hp1 == add.hazards+13);
        assert(!last->retiredCount && !last->retired);
        delete last;
        for (int i = 0; i < 8; ++i)
            add.Push(&a);
        remove.Push(&b);
        assert(paths.add.GetCount()==8 && paths.remove.GetCount()==1 && workers==3);
        void* out;
        for (int i = 0; i < 8; ++i)
            assert(add.Pop(&out) && out == &a);
        assert(scans==1 && !paths.add.GetCount());
        auto* slots = add.hazards;
        auto* peer = TlsGetValue(remove.manager->tlsIndex);
        add.Push(&a);
        add.RemoveAll(false);
        assert(!add.Count() && add.hazards == slots && add.head == add.tail && !add.head->body);
        assert(add.manager->capacity == 7 && !add.manager->claimed && managers == 3);
        assert(!TlsGetValue(add.manager->tlsIndex) && peer && peer==TlsGetValue(remove.manager->tlsIndex));
        assert(remove.Pop(&out) && out == &b && !remove.Count());
        add.Push(&a);
        assert(workers == 4 && add.Pop(&out) && out == &a);
        add.RemoveAll(false);
        assert(!add.lock.m_uiRecursionCount && managers == 4 && !depth);
    }
    assert(a == 1 && b == 2 && managers == 4 && !depth && scans == 3);
}
'''


if __name__ == '__main__':
    run()
