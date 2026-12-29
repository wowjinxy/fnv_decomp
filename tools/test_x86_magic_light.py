"""Win32: exercise emitted caster/light methods with observed refcounts and scene calls."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_magic_light import MAGIC


def run():
    light = source(MAGIC + 'magiclight.cpp')
    code = '\n'.join([
        method(light, 'void MagicEffectCollection::MagicLight_Fade('),
        method(light, 'void MagicEffectCollection::MagicLight_Update('),
        method(light, 'MagicEffectCollection::~MagicEffectCollection()'),
        method(source(MAGIC + 'magicfogprojectile.cpp'), 'bool MagicEffectCollection::IsActive()'),
        method(source('src/staging/blk_00800000_od.cpp'), 'void* __thiscall MagicEffectCollection::MagicLight_ScalarDtor('),
        method(source('src/staging/blk_00500000_od.cpp'), 'bool TESObjectLIGH::UpdatePointLight(FnvLightUpdate*'),
        method(source(MAGIC + 'magiccaster.cpp'), 'void MagicCaster::UpdateMagicCaster('),
    ])
    check('magic_light', r'''
#include <cassert>
#include <limits>
#include <new>
#include "fnv_win32_magic_light.h"

unsigned order, updates, paints, queries;
class NiRefObject {
public:
    unsigned refs = 0, releaseStep = 0;
    void drop() {
        assert(refs);
        if (!--refs)
            assert(++order == releaseStep);
    }
};
template<> NiPointer<NiRefObject>::NiPointer() : m_pObject(nullptr) {}
template<> NiPointer<NiRefObject>::NiPointer(const NiPointer& p) : m_pObject(p.m_pObject) {
    if (m_pObject) ++m_pObject->refs;
}
template<> NiPointer<NiRefObject>& NiPointer<NiRefObject>::operator=(NiRefObject* p) {
    if (p) ++p->refs;
    if (m_pObject) m_pObject->drop();
    m_pObject = p;
    return *this;
}
template<> NiPointer<NiRefObject>::~NiPointer() {
    if (m_pObject) m_pObject->drop();
}
struct NiColor {
    float r,g,b;
    NiColor(float x, float y, float z) : r(x), g(y), b(z) {}
};
class NiPointLight : public NiRefObject {
public:
    NiColor rgb{0,0,0};
    void SetDiffuseColor(const NiColor& c) { ++paints; rgb = c; }
} point;
class NiNode : public NiRefObject {
public:
    void RemoveObject(NiPointLight* p) {
        assert(++order == 1 && p == &point && point.refs == 1 && refs == 1);
    }
} node;
class ShadowSceneNode {} scene;
ShadowSceneNode* DAT_011f91c8[4] = { &scene };
void FnvRemoveMagicLight(ShadowSceneNode* s, NiPointLight* p) {
    assert(s == &scene && ++order == 3 && !node.refs && p == &point && p->refs == 1);
}
class NiPoint3 {};
float* timer;
class TESObjectLIGH {
public:
    struct { unsigned color = 0x7f0080ff; } data;
    bool UpdatePointLight(FnvLightUpdate*, NiPoint3*);
    bool UpdatePointLight(NiPointer<NiRefObject> p, float* t, NiPoint3* extra) {
        assert(p.m_pObject == &point && point.refs == 2 && t == timer && !extra);
        ++updates;
        *t += 1;
        return true;
    }
} form;
class MagicCaster {
public:
    MagicEffectCollection* apTargetLight;
    bool selected = false;
    bool GetSelectedMagicItem() { ++queries; return selected; }
    void UpdateMagicCaster(float delta);
};
void* allocation;
void Deallocate(void* p) {
    assert(++order == 5 && p == allocation && !node.refs && !point.refs);
    allocation = nullptr;
}
''' + code + r'''
int main() {
    alignas(MagicEffectCollection) unsigned char storage[sizeof(MagicEffectCollection)];
    allocation = storage;
    auto* light = new (storage) MagicEffectCollection{};
    MagicCaster caster{};
    caster.UpdateMagicCaster(1);
    assert(!queries);
    caster.apTargetLight = light;
    light->MagicLight_Fade(true, 2);
    caster.UpdateMagicCaster(1);
    assert(queries == 1 && !updates && !paints && light->elapsed == 0);
    point.releaseStep = 4;
    node.releaseStep = 2;
    light->owner = &node;
    light->state.point = &point;
    light->form = &form;
    timer = &light->state.time;
    caster.UpdateMagicCaster(1);
    assert(paints == 1 && point.rgb.r == 0.5f && point.rgb.g == 64.0f/255 && !point.rgb.b);
    assert(*timer == 1 && point.refs == 1);
    caster.UpdateMagicCaster(1);
    assert(light->IsActive() && point.rgb.r == 1 && light->elapsed == 2);
    caster.selected = true;
    caster.UpdateMagicCaster(0.25f);
    assert(!light->IsActive() && point.rgb.r == 1 && caster.apTargetLight == light);
    caster.UpdateMagicCaster(1);
    assert(updates == 4 && paints == 3 && *timer == 4);
    light->MagicLight_Fade(false, 2);
    assert(!light->elapsed);
    caster.selected = false;
    caster.UpdateMagicCaster(2);
    assert(light->IsActive() && !point.rgb.r && !order);
    caster.UpdateMagicCaster(0.125f);
    assert(!caster.apTargetLight && !allocation && order == 5 && updates == 6 && paints == 5);
    // No deallocation for a non-deleting destructor. No shadow or attached node.
    DAT_011f91c8[0] = nullptr;
    light = new (storage) MagicEffectCollection{};
    light->MagicLight_Fade(true, std::numeric_limits<float>::quiet_NaN());
    assert(!light->IsActive());
    assert(light->MagicLight_ScalarDtor(2) == storage && order == 5);
}
''')


if __name__ == '__main__':
    run()
