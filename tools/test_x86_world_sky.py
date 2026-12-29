"""Exercise 00B57E30 -> 00B57BD0 without invoking a graphics device."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_world_sky import MAIN, SHADER


def run():
    sky = method(source(MAIN), 'void FnvStartup::InitializeWorldSky(Sky* sky)')
    assert sky.count('BSShaderManager::UpdateObjectTypeRecurse(') == 2
    assert sky.index('sky->Initialize(') < sky.index('->AttachChildInAvailableSlot(') < sky.index('::SetSunLight(')
    assert sky.index('->Update(updTmp);') < sky.index('BSShaderManager::UpdateObjectTypeRecurse(')
    shader = source(SHADER)
    check('sky_prepare', '\n'.join([
        FIXTURE,
        method(shader, 'void __cdecl BSShaderManager_PrepareObjectRecurse(NiAVObject* apObject'),
        method(shader, 'void BSShaderManager::UpdateObjectTypeRecurse('),
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
struct NiAVObject {
    bool node{}, geometry{};
    int updates{};
    bool IsSceneNode() const { return node; }
    bool IsGeometry() const { return geometry; }
    void UpdateProperties() { ++updates; }
};
struct NiNode : NiAVObject {
    NiNode() { node = true; }
    struct {
        unsigned m_usSize{};
        struct Ptr { NiAVObject* m_pObject{}; } slots[5];
        Ptr& GetAt(unsigned i) { assert(i < m_usSize); return slots[i]; }
    } m_kChildren;
};
struct BSShaderManager {
    enum eObjectType { BSSM_OBJ_UNITIALIZED, TEST_TYPE = 5 };
    static void UpdateObjectTypeRecurse(NiAVObject*, bool, bool);
};
unsigned (*BSShaderManager_pObjectTypeCallback)(NiAVObject*);
NiAVObject* visits[4];
unsigned types[4], count, callbacks;
void BSShaderManager_PrepareGeometry(NiAVObject* obj, BSShaderManager::eObjectType type, bool face, bool skip) {
    assert(count < 4 && face == (count < 2) && skip == !face);
    assert(!obj->updates);
    types[count] = type;
    visits[count++] = obj;
}
'''

TEST = r'''
int main() {
    NiNode root, child;
    NiAVObject inert, a, b;
    a.geometry = b.geometry = true;
    root.m_kChildren.m_usSize = 4;
    root.m_kChildren.slots[0].m_pObject = &child;
    root.m_kChildren.slots[2].m_pObject = &inert;
    root.m_kChildren.slots[3].m_pObject = &b;
    root.m_kChildren.slots[4].m_pObject = &a; // beyond occupied range
    child.m_kChildren.m_usSize = 2;
    child.m_kChildren.slots[1].m_pObject = &a;
    BSShaderManager_pObjectTypeCallback = [](NiAVObject* p) {
        assert(p->node && p->updates == 1 && !count);
        ++callbacks;
        return 5u;
    };
    BSShaderManager::UpdateObjectTypeRecurse(&root, true, false);
    BSShaderManager_pObjectTypeCallback = nullptr;
    BSShaderManager::UpdateObjectTypeRecurse(&root, false, true);
    assert(root.updates == 2 && child.updates == 0 && callbacks == 1 && count == 4);
    for (unsigned i = 0; i < 4; ++i) {
        assert(visits[i] == (i % 2 ? &b : &a));
        assert(types[i] == (i < 2 ? 5u : 0u));
    }
}
'''

if __name__ == '__main__':
    run()
