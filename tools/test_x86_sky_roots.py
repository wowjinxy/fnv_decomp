"""Win32 startup roots: exercise the generated create, follow, borrow and clear paths."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_sky_roots import MAIN
from x86_scene_lock import AV


def run():
    text = source(MAIN)
    start = text.index('    g_011deb34 = new ::BSMultiBoundNode;')
    create = text[start:text.index('    TESMain_CreateMenuRootNode();', start)]
    begin = text.index('    g_011deb34.m_pObject->NiAVObject::NiAVObject_SetTranslate')
    follow = text[begin:text.index('    if (FnvPassTree::requested)', begin)]
    shutdown = source('tools/x64/fnv_native_main.inl')
    start = shutdown.index('    g_011deb34 = nullptr;')
    drop = shutdown[start:shutdown.index('#else', start)]
    names = [line for line in text.splitlines()
             if line.startswith(('constexpr char str_01082c88', 'constexpr char str_0101fe78'))]
    check('sky_roots', '\n'.join([
        FIXTURE, *names,
        method(source('src/bsmenu/tile3d.cpp'), 'inline void NiAVObject::SetBit(bool val,'),
        method(source(AV), 'void NiAVObject::NiAVObject_SetTranslate(const NiPoint3& position)'),
        method(source('src/fallout_shared/tesobjectcell.cpp'), 'NiAVObject* TESMain_GetWeatherRoot()'),
        'void create(Scene* p) {', create, '}',
        'void follow() {', follow, '}',
        'void drop() {', drop, '}', TEST,
    ]), headers=('include/NiPointer.h',))


# The graph retains its children, while Update changes the camera position.
# A single camera sample or a swapped owner would be observable.
FIXTURE = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_sky_roots.h"
struct NiPoint3 { float x, y, z; };
struct NiTransform { float rotation[9]; NiPoint3 m_Translate; };
struct NiUpdateData { NiUpdateData(float t, bool a, bool b) { assert(!t && !a && !b); } };
struct NiFixedString { const char* text; NiFixedString(const char* s):text(s) {} };
struct NiAVObject {
    virtual ~NiAVObject() = default;
    int refs{};
    const char* name{};
    int updates{};
    char pad[32]{};
    unsigned m_uFlags{0x8000e};
    NiTransform m_kLocal{};
    void SetBit(bool, unsigned);
    void SetName(NiFixedString n) { name = n.text; }
    void NiAVObject_SetAlwaysDraw(bool b) { assert(b); SetBit(b, 0x800); }
    void NiAVObject_SetTranslate(const NiPoint3&);
    void Update(NiUpdateData&);
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 0); if (!--refs) delete this; }
};
unsigned live;
class NiNode : public NiAVObject {
public:
    explicit NiNode(unsigned n) { assert(!n); ++live; }
    ~NiNode() override { --live; }
};
class BSMultiBoundNode : public NiNode {
public:
    BSMultiBoundNode() : NiNode(0) { m_uFlags |= 0x800; }
    unsigned unkB0{};
};
NiPointer<NiNode> g_011deb34, g_011deda4;
struct Scene {
    NiPointer<NiNode> children[2];
    void AddObjectAt(unsigned i, NiNode* node) { assert(i < 2); children[i] = node; }
};
namespace FnvStartup {
    NiAVObject camera;
    NiAVObject* WorldCameraRoot() { return &camera; }
}
void NiAVObject::Update(NiUpdateData&) {
    ++updates;
    FnvStartup::camera.m_kLocal.m_Translate.x += 100;
}
'''

TEST = r'''
int main() {
    {
        Scene graph;
        create(&graph);
        auto* sky = graph.children[0].m_pObject;
        auto* weather = graph.children[1].m_pObject;
        assert(sky == g_011deb34.m_pObject && weather == g_011deda4.m_pObject);
        assert(sky != weather && TESMain_GetWeatherRoot() == weather);
        assert(!std::strcmp(sky->name, "Sky") && !std::strcmp(weather->name, "Weather"));
        assert(static_cast<BSMultiBoundNode*>(sky)->unkB0 == 1);
        assert(sky->m_uFlags == 0x8280e && weather->m_uFlags == 0x8280e);
        assert(sky->refs == 2 && weather->refs == 2);
        FnvStartup::camera.m_kLocal.m_Translate = {3, 4, 5};
        follow();
        assert(sky->updates == 1 && weather->updates == 1);
        assert(sky->m_kLocal.m_Translate.x == 3 && weather->m_kLocal.m_Translate.x == 103);
        assert(sky->m_kLocal.m_Translate.y == 4 && weather->m_kLocal.m_Translate.z == 5);
        create(&graph);
        assert(live == 2);
        drop();
        drop();
        assert(live == 2 && !TESMain_GetWeatherRoot() && !g_011deb34.m_pObject);
        assert(graph.children[0]->refs == 1 && graph.children[1]->refs == 1);
    }
    assert(!live);
}
'''


if __name__ == '__main__':
    run()
