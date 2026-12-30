"""Win32 light RTTI, shadow classification, and reference replacement."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    unit = source('src/bsshader/shadowscenenode.cpp')
    bodies = '\n'.join(method(unit, name) for name in (
        'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)',
        'inline bool NiLight::IsKindOfType(',
        'static inline bool IsExactLightType(',
        'void __fastcall ShadowSceneLight_SetLight(ShadowSceneLight* self, int, NiLight* apLight)',
    ))
    check('light_types', r'''
#include <cassert>
#include <cstring>
#include "fnv_native_nirtti.inl"
#include "fnv_win32_light_types.inl"
const NiRTTI FnvStartup::NiAVObjectRTTI("NiAVObject", nullptr);

// Isolate the real setter from the renderer. Count each retain/release,
// including a redundant pair that would be invisible in the final count.
struct Position { float x, y, z; };
struct NiLight {
    const NiRTTI* type;
    int refs = 1, retains = 0, releases = 0;
    struct { Position m_Translate; } m_kWorld = {{1, 2, 3}};
    const NiRTTI* GetRTTI() const { return type; }
    bool IsKindOfType(const NiRTTI*) const;
    void IncRefCount() { ++refs; ++retains; }
    void DecRefCount() { --refs; ++releases; }
};
template<class T> struct NiPointer {
    T* m_pObject = nullptr;
    NiPointer& operator=(T*);
};
struct ShadowSceneLight {
    NiPointer<NiLight> spLight;
    bool bPointLight, bAmbientLight, bDynamicLight;
    float fLODDimmer;
    Position bPointPosition;
};
''' + bodies + r'''
int main()
{
    using namespace FnvLightTypes;
    NiLight point{&Point}, spot{&Spot}, ambient{&Ambient}, sun{&Directional};
    assert(spot.IsKindOfType(&Light) && spot.IsKindOfType(&DynamicEffect));
    assert(ambient.IsKindOfType(&FnvStartup::NiAVObjectRTTI));
    assert(IsExactLightType(&Point, &point) && !IsExactLightType(&Point, &spot));
    assert(IsExactLightType(&Directional, &sun) && !IsExactLightType(&Directional, nullptr));

    ShadowSceneLight shadow{};
    auto set = [&](NiLight* p, bool pointFlag, bool ambientFlag) {
        ShadowSceneLight_SetLight(&shadow, 0, p);
        assert(shadow.spLight.m_pObject == p);
        assert(shadow.bPointLight == pointFlag && shadow.bAmbientLight == ambientFlag);
    };
    shadow.fLODDimmer = .5f;
    set(&point, true, false);
    assert(shadow.bPointPosition.x == 0 && shadow.fLODDimmer == .5f);
    shadow.bDynamicLight = true;
    set(&point, true, false);
    assert(point.refs == 2 && point.retains == 1 && !point.releases);
    assert(shadow.bPointPosition.x == 1 && shadow.bPointPosition.y == 2 && shadow.bPointPosition.z == 3);
    spot.m_kWorld.m_Translate.x = 4;
    set(&spot, true, false);
    assert(point.refs == 1 && point.releases == 1 && shadow.bPointPosition.x == 4);
    set(&ambient, false, true);
    assert(spot.refs == 1 && shadow.fLODDimmer == 1 && shadow.bPointPosition.x == 4);
    set(&sun, false, false);
    assert(ambient.refs == 1);
    set(nullptr, false, false);
    assert(sun.refs == 1);
}
''')


if __name__ == '__main__':
    run()
