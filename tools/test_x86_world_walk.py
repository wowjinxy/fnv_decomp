"""Test the native bhkWorld dispatch table and recursive walk in a small scene."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_world_walk import WORLD, SETTER, READS


def run():
    world = source(WORLD)
    assert '#include "fnv_win32_world_walk.inl"' in world
    assert '#include "fnv_win32_world_handlers.inl"' in world
    for path, indices in READS.items():
        text = source(path)
        for i in indices:
            assert f'FnvWorldWalk::handlers[{i}]' in text
    setter = method(source(SETTER), 'void FnvWorldWalk::SetHandler(')
    ni_to_hk = method(world, 'void bhkWorld_NI2HKObject(')
    enable = method(world, 'void SetFlagFromField(')
    indexed = method(world, 'void bhkWorld_DoObjects(void* apObject, Event* arData)')
    check('world_walk', FIXTURES + ni_to_hk + '\n' + enable + r'''
#include "fnv_win32_world_handlers.inl"
#include "fnv_win32_world_walk.inl"
namespace sc68e90 {
struct Event { int owner; int recurse; int m_iType; };
''' + indexed + '\n}\n' + setter + MAIN)


FIXTURES = r'''
#include <cassert>
#include "fnv_win32_world_walk.h"
class NiNode;
class bhkNiCollisionObject;
class NiCollisionObject {
public:
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject() { return nullptr; }
    unsigned pad[2]{};
    unsigned short flags = 0;
};
class bhkNiCollisionObject : public NiCollisionObject {
public:
    bhkNiCollisionObject* IsBhkNiCollisionObject() override { return this; }
};
template<class T> struct Ptr { T* m_pObject = nullptr; };
class NiAVObject {
public:
    virtual NiNode* IsSceneNode() { return nullptr; }
    unsigned pad[6]{};
    Ptr<NiCollisionObject> m_spCollisionObject;
    unsigned other[4]{};
    unsigned m_uFlags = 0x10011;
    unsigned tail[26]{};
};
class NiNode : public NiAVObject {
public:
    NiNode* IsSceneNode() override { return this; }
    struct List { unsigned v; Ptr<NiAVObject>* m_pBase; unsigned short capacity, m_usSize; } m_kChildren{};
};
struct FUN_00c66250_cls { unsigned pad[3]; unsigned short m_0c; };
// Only operations 2 and 3 execute in this test. Other production handlers
// have independent dependencies; record their table positions and arguments.
static int called = -1;
static void* seen;
static void* arg;
struct ControlledObj; struct UpdateData;
void bhkWorld_AddObject(ControlledObj* p, UpdateData* q) { called = 0; seen = p; arg = q; }
struct FUN_00c67110_s;
void bhkWorld_RemoveObject(FUN_00c67110_s* p) { called = 1; seen = p; }
struct FUN_00c671f0_Obj;
void ReleaseOwnerReference(FUN_00c671f0_Obj* p) { called = 4; seen = p; }
struct FUN_00c66280_obj; struct FUN_00c66280_arg;
int CallVirtualWithArg(FUN_00c66280_obj* p, FUN_00c66280_arg* q) { called = 5; seen = p; arg = q; return 1; }

bool bhkWorld_DebugDisplayObject(void* p, void* q) { called = 6; seen = p; arg = q; return 1; }
struct C67240WorldObject; struct C67240Params;
void ApplyLayerToRefObject(C67240WorldObject* p, C67240Params* q) { called = 7; seen = p; arg = q; }
struct C67260CollisionObject; struct C67260Context;
void CountEntityAndClearRecurse(C67260CollisionObject* p, C67260Context* q) { called = 8; seen = p; arg = q; }
struct EntityRef_c672; struct MotionParams_c672;
void bhkWorld_ChangeLayerObject(EntityRef_c672* p, MotionParams_c672* q) { called = 9; seen = p; arg = q; }
struct PhysOwner;
void bhkWorld_FixedToKeyframedObject(PhysOwner* p) { called = 10; seen = p; }
struct C67320Source; struct C67320Params;
void bhkWorld_ShiftPosition(C67320Source* p, C67320Params* q) { called = 11; seen = p; arg = q; }
struct FUN_00c671b0_source; struct FUN_00c671b0_state;
void SetEnabledOnDispatcherObject(FUN_00c671b0_source* p, FUN_00c671b0_state* q) { called = 12; seen = p; arg = q; }
struct FUN_00c662d0_Obj; struct Param2Struct;
void DispatchOnParamFlag(FUN_00c662d0_Obj* p, Param2Struct* q) { called = 13; seen = p; arg = q; }
struct FUN_00c67130_First; struct FUN_00c67130_Second;
void SetEnabledFromFlag(FUN_00c67130_First* p, FUN_00c67130_Second* q) { called = 14; seen = p; arg = q; }
struct BhkPhysRecord; struct BhkPhysParam;
void SetBodyFloat94(BhkPhysRecord* p, BhkPhysParam* q) { called = 15; seen = p; arg = q; }
struct FUN_00c67180_Owner; struct FUN_00c67180_Arg;
void SetTargetFloat(FUN_00c67180_Owner* p, FUN_00c67180_Arg* q) { called = 16; seen = p; arg = q; }
struct Fnv68990Holder; struct Fnv68990Arg;
void SetFlaggedBit40(Fnv68990Holder* p, Fnv68990Arg* q) { called = 17; seen = p; arg = q; }
'''


MAIN = r'''
static NiNode* root;
static NiCollisionObject* order[6];
static unsigned count;
static void visit(NiCollisionObject* c, CollisionObjectCountContext* data) {
    assert(count < 6 && data->pCurrentObject == root);
    order[count++] = c;
    if (data->iCount == 1) data->bRecurse = false;
    if (data->iCount == 2 && count == 2) root->m_kChildren.m_usSize = 3;
}
int main() {
    using namespace FnvWorldWalk;
    NiNode parent, branch;
    root = &parent;
    NiAVObject leaf, sibling;
    bhkNiCollisionObject a, b, c;
    NiCollisionObject plain;
    parent.m_spCollisionObject.m_pObject = &a;
    branch.m_spCollisionObject.m_pObject = &plain;
    leaf.m_spCollisionObject.m_pObject = &b;
    sibling.m_spCollisionObject.m_pObject = &c;
    Ptr<NiAVObject> children[4] = {{nullptr}, {&branch}, {nullptr}, {&sibling}};
    Ptr<NiAVObject> sub[1] = {{&leaf}};
    parent.m_kChildren = {0, children, 4, 4};
    branch.m_kChildren = {0, sub, 1, 1};
    CollisionObjectCountContext data{};
    data.bRecurse = true;
    data.pCurrentObject = &parent;
    bhkWorld_DoObjectRec(nullptr, &data, visit);
    assert(!count);
    bhkWorld_DoObjectRec(root, &data, visit);
    assert(count == 3 && order[0] == &a && order[1] == &b && order[2] == &c);
    assert(parent.m_uFlags == 0x10007 && branch.m_uFlags == parent.m_uFlags);
    parent.m_uFlags = 0x11;
    count = 0;
    data.iCount = data.uiTraversalFlags = 1;
    bhkWorld_DoObjectRec(root, &data, visit);
    assert(count == 1 && !data.bRecurse && parent.m_uFlags == 0x11);
    count = 0;
    data.bRecurse = true;
    data.iCount = 2;
    bhkWorld_DoObjectRec(root, &data, visit);
    assert(count == 2 && order[1] == &b);
    data.bRecurse = false;
    a.flags = 0x8000;
    for (int i = 0; i != 18; ++i) {
        called = -1;
        data.uiTraversalFlags = i;
        assert(handlers[i]);
        sc68e90::bhkWorld_DoObjects(root, reinterpret_cast<sc68e90::Event*>(&data));
        if (i == 2) assert(a.flags == 0x8040);
        else if (i == 3) assert(a.flags == 0x8041);
        else {
            assert(called == i && seen == &a);
            if (i != 1 && i != 4 && i != 10) assert(arg == &data);
        }
    }
    data.iCount = 0;
    handlers[3](&a, &data);
    assert(a.flags == 0x8040);
    count = 0;
    SetHandler(0, visit);
    data.uiTraversalFlags = 0;
    sc68e90::bhkWorld_DoObjects(root, reinterpret_cast<sc68e90::Event*>(&data));
    assert(count == 1);
    SetHandler(0, nullptr);
    sc68e90::bhkWorld_DoObjects(root, reinterpret_cast<sc68e90::Event*>(&data));
    assert(count == 1 && handlers[1] && handlers[17]);
}
'''


if __name__ == '__main__':
    run()
