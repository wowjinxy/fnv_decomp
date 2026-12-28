"""Check the task slot and guard, and the neighboring +4 scene reference."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_task_reference import ASSIGN, LOADER, VARIANT


def run():
    text = source(VARIANT)
    files = source('tools/x64/fnv_native_queued_files.cpp')
    task = files[files.index('template<class T> BSTask<T>::BSTask()'):files.index('template class BSTask<__int64>;')]
    guard = text[text.index('struct C41Guard\n'):text.index('struct C41Node;')]
    slot = text[text.index('struct C41ObjectSlot\n'):text.index('struct C41Node\n')]
    scene = text[text.index('struct NodeRef\n'):text.index('// Exe 0x00c46a40:')]
    queue = text[text.index('struct QueueRefObj\n'):text.index('struct HandlerRegistration\n')]
    process = source(ASSIGN)
    assign = process[process.index('struct ObjA;'):process.index('struct DH\n')]
    loader = source(LOADER)
    fastcall = loader[loader.index('// @fnv 0x0044cbf0'):loader.index('// @fnv 0x0044faa0')]
    check('task_reference', r'''
#include <cassert>
#include <initializer_list>
#include "fnv_win32_task_reference.h"
''' + task + r'''
struct C41Object;
''' + guard + slot + scene + queue + assign + fastcall + r'''
static C41ObjectSlot current{};
static int destroyed, finalScene;
struct C41Object final : FnvTaskReference::Task {
    void Run() override { assert(false); }
    void Finish() override { assert(false); }
    ~C41Object() override {
        assert(BackgroundTask == 0 && current.value == this);
        assert(unk04 == 77 && Key == 123 && eState == BS_TASK_STATE_RUNNING);
        ++destroyed;
    }
};
void NodeRef::v0() { assert(false); }
void NodeRef::v1() { assert(refs == 0); ++finalScene; }

int main() {
    C41Object* a = new C41Object;
    C41Object* b = new C41Object;
    for (auto* p : {a, b}) {
        p->unk04 = 77;
        p->Key = 123;
        p->eState = BS_TASK_STATE_RUNNING;
    }
    { C41Guard empty(nullptr); }
    current = a;
    assert(a->BackgroundTask == 1);
    void* held = nullptr;
    BSTask_int64_DecRefCount_ReleaseTaskReference(&held);
    held = a;
    FnvTaskReference::Retain(a);
    BSTask_int64_DecRefCount_ReleaseTaskReference(&held);
    assert(held == a && a->BackgroundTask == 1);
    FnvTaskReference::Retain(a);
    fnv_0044dd60::BSTask_int64_DecRefCount(reinterpret_cast<fnv_0044dd60::VirtualDeletable*>(a));
    assert(a->BackgroundTask == 1 && !destroyed);
    {
        FUN_006f74f0_cls owner{};
        auto* view = reinterpret_cast<ObjA*>(a);
        assert(owner.AssignTaskReference(view) == &owner);
        owner.AssignTaskReference(view);
        assert(a->BackgroundTask == 2);
        owner.AssignTaskReference(nullptr);
        owner.AssignTaskReference(nullptr);
        assert(a->BackgroundTask == 1 && !owner.p);
        auto* peer = reinterpret_cast<QueueRefObj*>(a);
        QueueRefPtr queued(peer);
        queued = peer;
        assert(a->BackgroundTask == 2);
        queued = nullptr;
        queued = peer;
        assert(a->BackgroundTask == 2);
    }
    assert(a->BackgroundTask == 1 && !destroyed);
    {
        C41Guard saved(a);
        current = a;
        assert(a->BackgroundTask == 2);
    }
    assert(!destroyed && a->BackgroundTask == 1);
    current = b;
    assert(destroyed == 1 && b->BackgroundTask == 1);
    current = nullptr;
    current = nullptr;
    assert(destroyed == 2 && !current.value);
    struct Sample : NodeRef { unsigned neighbor = 55; } node;
    node.refs = 1;
    node.IncRefCount();
    assert(node.refs == 2);
    node.DecRefCount();
    assert(!finalScene && node.refs == 1);
    node.DecRefCount();
    assert(finalScene == 1 && node.neighbor == 55);
}
''', ('include/BSTask.h',))


if __name__ == '__main__':
    run()
