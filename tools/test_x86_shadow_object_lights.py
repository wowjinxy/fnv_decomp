"""Verify B5B1C0 light cleanup never overrides the normal NiNode detach."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_shadow_queue import SHADER


def run():
    header = source('include/ShadowSceneNode.h')
    assert 'void RemoveObject(NiAVObject*' not in header
    assert '#include "fnv_win32_shadow_object_lights.inl"' in source(SHADER)
    for unit in ('fallout/misc/taskqueueinterface.cpp', 'fallout_shared/tesland_od_variant.cpp',
                 'fallout/ai/highprocess.cpp'):
        assert source('src/' + unit).count('->RemoveObjectLights(') == 1
    check('shadow_object_lights', TEST)


TEST = r'''
#include <cassert>
struct NiNode;
struct NiAVObject {
    virtual NiNode* IsSceneNode() { return nullptr; }
    virtual bool IsTriBasedGeometry() { return false; }
};
struct Entry { NiAVObject* m_pObject; };
struct NiNode : NiAVObject {
    NiNode* IsSceneNode() override { return this; }
    struct { Entry* m_pBase; unsigned short m_usSize; } m_kChildren{};
};
struct ShadowSceneNode : NiNode {
    void RemoveObjectLights(NiAVObject*);
    void RemoveObjectLightsRecursive(NiNode*);
};
#include "fnv_win32_shadow_object_lights.inl"
struct Tri : NiAVObject {
    bool IsTriBasedGeometry() override { return true; }
    NiNode* IsSceneNode() override { assert(false); return nullptr; }
};
static void* calls[4];
static unsigned count;
static NiNode* resizeNode;
void __cdecl ShadowSceneNode_RemoveLightsFromGeom(void* object) {
    assert(count < 4);
    calls[count++] = object;
    if (resizeNode) resizeNode->m_kChildren.m_usSize = 0;
}
int main() {
    ShadowSceneNode scene;
    NiNode root, sub;
    NiAVObject plain;
    Tri a, b, c;
    Entry children[] = {{&a}, {nullptr}, {&sub}, {&c}};
    Entry nested[] = {{&plain}, {&b}};
    root.m_kChildren = {children, 4};
    sub.m_kChildren = {nested, 2};
    scene.RemoveObjectLights(nullptr);
    scene.RemoveObjectLights(&plain);
    assert(!count);
    scene.RemoveObjectLights(&root);
    assert(count == 3 && calls[0] == &a && calls[1] == &b && calls[2] == &c);
    assert(root.m_kChildren.m_usSize == 4 && sub.m_kChildren.m_usSize == 2);
    assert(children[0].m_pObject == &a && !children[1].m_pObject);
    assert(children[2].m_pObject == &sub && children[3].m_pObject == &c);
    assert(nested[0].m_pObject == &plain && nested[1].m_pObject == &b);
    resizeNode = &root;
    scene.RemoveObjectLights(&root);
    assert(count == 4 && calls[3] == &a);
}
'''


if __name__ == '__main__':
    run()
