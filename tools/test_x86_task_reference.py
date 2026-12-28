"""Check the task slot and guard, and the neighboring +4 scene reference."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_task_reference import ASSIGN, LOADER, NOTIFY, VARIANT


def run():
    text = source(VARIANT)
    files = source('tools/x64/fnv_native_queued_files.cpp')
    task = files[files.index('template<class T> BSTask<T>::BSTask()'):files.index('template class BSTask<__int64>;')]
    check_parents(task)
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


def check_parents(task):
    text = source(NOTIFY)
    padding = text[text.index('static __forceinline void DeadQ3()'):text.index('static __forceinline void DeadQ4()')]
    body = text[text.index('struct ObjectC3;'):text.index('extern long DAT_01202d9c;')]
    check('task_parents', r'''
#include <cassert>
#include "fnv_win32_task_reference.h"
''' + task + padding + body + r'''
static int events;
void ObjectC3::v5() { assert(false); }
void ObjectC3::v6() { assert(false); }
void ObjectC3::v7() { assert(false); }
void ObjectC3::v8() { assert(false); }
void ObjectC3::notify(ObjectC3*) { assert(false); }
ArrayC3::~ArrayC3() {}
struct List : ArrayC3 {
    ~List() override { assert(events == 3); ++events; }
};
struct File final : ObjectC3 {
    File(int id) {
        context = id;
        parent.value = nullptr;
        children = parents = nullptr;
    }
    void Run() override { assert(false); }
    void Finish() override { assert(false); }
    void notify(ObjectC3* file) override {
        assert(context == ++events);
        assert(file->BackgroundTask == 2 && file->parents);
        if (context == 1)
            assert(file->parent.value == this && BackgroundTask == 2);
        else
            assert(!file->parent.value);
    }
};
int main() {
    File primary(1), other(2), last(3), file(0);
    file.AcquireReference();
    primary.AcquireReference();
    file.parent = &primary;
    PointerC3 links[] = {{&other}, {&last}};
    file.parents = new List;
    file.parents->data = links;
    file.parents->size = 2;
    ArrayC3 children{};
    children.size = 2;
    children.finished = 1;
    file.children = &children;
    file.eState = BS_TASK_STATE_RUNNING;
    file.NotifyParents();
    file.eState = BS_TASK_STATE_FINISHED;
    file.NotifyParents();
    assert(!events && file.BackgroundTask == 1);
    children.finished = 2;
    file.NotifyParents();
    assert(events == 4 && !file.parent.value && !file.parents);
    assert(file.BackgroundTask == 1 && primary.BackgroundTask == 1);
    file.NotifyParents();
    assert(events == 4);
}
''', ('include/BSTask.h',))


if __name__ == '__main__':
    run()
