"""Exercise native world slots and the two real call gates in isolation."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_world_callbacks import SLOTS, TRANSFORM, COLOR, GRASS, REFERENCE


def run():
    assert '#include "fnv_win32_world_callbacks.inl"' in source(SLOTS)
    transform, color, grass, reference = map(source, (TRANSFORM, COLOR, GRASS, REFERENCE))
    flags = method(source('src/bsshader/bsrenderedtexture.cpp'), 'inline void BSShaderProperty::SetFlag(')
    assert 'BSShaderProperty::SetFlag(' not in grass
    settings = grass[grass.index('struct Settings383\n'):grass.index('struct FUN_00bddbc0_class')]
    display = method(reference, 'void __cdecl FnvWorldCallbacks::DebugDisplay(')
    gate = method(transform, '    if (FnvWorldCallbacks::transform')
    start = color.index('    if (FnvWorldCallbacks::debug)')
    debug = color[start:color.index(';', start) + 1]
    check('world_callbacks', r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include "fnv_win32_world_callbacks.inl"

class bhkNiCollisionObject { public: unsigned pad[3]; unsigned short flags; };
class NiColor { public: float r, g, b; };
class BSShaderProperty {
public:
    char pad[32];
    unsigned long ulFlags[2];
    char pad2[16];
    int iLastRenderPassState;
    void SetFlag(unsigned, bool);
};
class BSShaderNoLightingProperty : public BSShaderProperty {
public:
    char trailing[0x80 - sizeof(BSShaderProperty)];
    BSShaderNoLightingProperty() : BSShaderProperty{} { iLastRenderPassState = -3; }
};
static int step;
class NiAVObject {
public:
    BSShaderNoLightingProperty* attached = nullptr;
    void AttachProperty(BSShaderNoLightingProperty* p) {
        assert(!step && p && !p->iLastRenderPassState);
        assert(!p->ulFlags[0] && p->ulFlags[1] == 0x10000);
        attached = p;
        step = 1;
    }
};
struct BSShaderManager {
    static void UpdateObjectTypeRecurse(NiAVObject* p, bool face, bool skip) {
        assert(step == 1 && p->attached && !face && !skip);
        step = 2;
    }
};
''' + flags + '\n' + settings + display + r'''
static unsigned hits, change;
static bhkNiCollisionObject* last;
void __cdecl fnv_00577450::TESObjectREFR_TransChangeCallback(bhkNiCollisionObject* p, unsigned value)
{
    ++hits;
    last = p;
    change = value;
}
static void notify(bhkNiCollisionObject* self, int iResult) {
''' + gate + r'''
static NiAVObject* geometry;
static NiColor* color;
static void __cdecl capture(NiAVObject* p, NiColor* c) { geometry = p; color = c; }
static void paint(NiAVObject* apDebugGeom, NiColor& kColor) {
''' + debug + r'''
}
int main() {
    using namespace FnvWorldCallbacks;
    assert(!transform && !debug);
    bhkNiCollisionObject obj{};
    NiColor c{1, 2, 3};
    NiAVObject scene;
    obj.flags = 4;
    notify(&obj, 1);
    paint(&scene, c);
    FnvStartup::InstallWorldCollisionCallbacks();
    assert(!hits && !step && transform == fnv_00577450::TESObjectREFR_TransChangeCallback);
    assert(debug == DebugDisplay);
    for (unsigned flags = 0; flags < 16; ++flags) {
        obj.flags = flags;
        unsigned before = hits;
        notify(&obj, 0x80000000u + flags);
        assert(hits == before + !!(flags & 4));
        if (flags & 4) assert(last == &obj && change == 0x80000000u + flags);
    }
    bhkNiCollisionObject_SetDebugDisplayCallback(capture);
    paint(&scene, c);
    assert(geometry == &scene && color == &c && transform);
    bhkNiCollisionObject_SetTransChangeCallback(nullptr);
    notify(&obj, 3);
    assert(hits == 8 && debug == capture);
    FnvStartup::InstallWorldCollisionCallbacks();
    assert(transform && debug == DebugDisplay && !step);
    paint(nullptr, c);
    assert(!step);
    paint(&scene, c);
    assert(step == 2 && c.r == 1 && c.g == 2 && c.b == 3);
    delete scene.attached;
    for (unsigned bit = 0; bit != 64; ++bit) {
        BSShaderProperty p{};
        p.iLastRenderPassState = 5;
        p.SetFlag(bit, true);
        assert(!p.iLastRenderPassState && !p.ulFlags[1 - (bit >> 5)]);
        assert(p.ulFlags[bit >> 5] == (1u << (bit & 31)));
        p.iLastRenderPassState = 7;
        p.SetFlag(bit, true);
        assert(p.iLastRenderPassState == 7);
        p.SetFlag(bit, false);
        assert(!p.iLastRenderPassState && !p.ulFlags[0] && !p.ulFlags[1]);
    }
    for (unsigned i = 0; i < 8; ++i) {
        BSShaderProperty p{};
        p.ulFlags[0] = 123;
        p.ulFlags[1] = 0xdeadffff;
        p.iLastRenderPassState = 9;
        Owner383 owner{};
        owner.property = &p;
        Settings383 params{};
        params.flag400 = i & 1;
        params.flag800 = i & 2;
        params.flag1000 = i & 4;
        owner.TallGrassGroup_SetGrassParam(&params);
        assert(p.ulFlags[1] == ((0xdeadffffu & ~0x1c00u) | (i << 10)));
        assert(p.ulFlags[0] == 123 && p.iLastRenderPassState == (i == 7 ? 9 : 0));
        p.iLastRenderPassState = 10;
        owner.TallGrassGroup_SetGrassParam(nullptr);
        assert(p.iLastRenderPassState == 10);
    }
}
''')


if __name__ == '__main__':
    run()
