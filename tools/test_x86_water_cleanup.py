"""Exercise the Win32 geometry lookup and shutdown with observable renderer boundaries."""
from build_x64 import ROOT
from test_x86_pair_map import check


def run():
    cleanup = (ROOT / 'tools/x64/fnv_win32_water_cleanup.inl').read_text(encoding='ascii')
    cleanup = cleanup[cleanup.index('namespace WaterRelease {'):]
    check('water_cleanup', r'''
#include <cassert>
#include <cstddef>
#include <vector>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "NiTListItem.h"
static std::vector<int> events;
struct NiRefObject {
    int id, refs = 0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); --refs; events.push_back(-id); }
};
struct BSRenderedTexture : NiRefObject {};
struct BSTextureManager {
    void AddRenderedTexture(BSRenderedTexture* t) {
        assert(t->refs == 1);
        events.push_back(t->id);
    }
} manager;
BSTextureManager* BSShaderManager_GetTextureManager() { return &manager; }
struct NiNode;
struct NiAVObject {
    NiNode* asNode = nullptr;
    void* property = nullptr;
    int reads = 0;
    NiNode* IsSceneNode() { return asNode; }
    void* GetProperty(unsigned type) { assert(type == 3); ++reads; return property; }
};
struct NiNode : NiAVObject {
    struct { struct { NiAVObject* m_pObject; } m_pBase[2]; } m_kChildren{};
    NiNode() { asNode = this; }
    void Set(NiAVObject* n) { m_kChildren.m_pBase[0].m_pObject = n; }
};
struct BSShader { char prefix[0x68]; int iShaderType; };
struct NiGeometry : NiAVObject { BSShader* m_spShader; };
struct BGSPlaceableWater {
    bool automatic;
    bool IsFlagSet(unsigned f) { assert(f == 0x40000000u); return automatic; }
};
struct TESObjectREFR {
    NiNode* root;
    BGSPlaceableWater* base;
    int calls, drop;
    NiNode* GetNiNode() { return ++calls == drop ? nullptr : root; }
    BGSPlaceableWater* GetObjectReference() { return base; }
};
struct WaterSurface {
    struct { NiAVObject* m_pObject; } geometry;
    struct { NiTListItem<TESObjectREFR*>* m_pkHead; } m_kWaterReferences;
};
struct TESWaterSystem {
    unsigned index, m04;
    struct { NiTListItem<WaterSurface*>* m_pkHead; } m_kWaterZoneList;
    NiPointer<NiRefObject> sp08, sp10, sp14, sp18;
    struct {
        bool valid;
        bool IsValid() { return valid; }
        bool Release() { events.push_back(21); return !(valid = false); }
    } sound;
    void DisplayWater(bool show, bool lod, bool inverse) {
        assert(!show && !lod && !inverse);
        events.push_back(22);
    }
    NiAVObject* GetWaterGeometry(TESObjectREFR*);
    bool DisableWaterSystem(bool, bool);
};
NiPointer<NiRefObject> g_011c7b64, g_011c7b68;
int DAT_011c7a68;
unsigned char DAT_01189624, DAT_011ad86e;
namespace fnv_004e6620 {
struct WaterService {
    void AssignMember238(int) { events.push_back(15); }
    void WaterShader_SetWaterShaderReflectionTexture(int) { events.push_back(16); }
    void SetParam(int) { events.push_back(17); }
    void WaterShader_SetWaterShaderNoiseMap(int) { events.push_back(18); }
} shader;
struct OtherService {
    void ImageSpaceEffectWaterFFT_FreeUpTextureMemory() { events.push_back(19); }
    void Object_DoNothing() { events.push_back(20); }
} effect;
bool ready;
WaterService* WaterShader_GetInstance() { return ready ? &shader : nullptr; }
OtherService* ImageSpaceEffectWaterFFT_GetInstance() { return ready ? &effect : nullptr; }
OtherService* ImageSpaceEffectWaterDisplacement_GetInstance() { return ready ? &effect : nullptr; }
}
''' + cleanup + r'''
struct Guarded {
    WaterRelease::Property data;
    unsigned guard = 0x12346789;
    void Fill(BSRenderedTexture* targets) {
        data.prefix[0x137] = 42;
        data.t138 = targets++;
        data.t13c = targets++;
        data.t140 = targets++;
        data.t144 = targets;
    }
    void Check() {
        assert(guard == 0x12346789 && data.prefix[0x137] == 42);
        assert(!data.t138.m_pObject && !data.t13c.m_pObject && !data.t140.m_pObject && !data.t144.m_pObject);
    }
};

int main() {
    BSRenderedTexture t[14]{};
    for (int i = 0; i < 14; ++i) t[i].id = i + 1;
    TESWaterSystem water{};
    TESObjectREFR ref{};
    assert(!water.GetWaterGeometry(nullptr) && !water.GetWaterGeometry(&ref) && !water.m04);
    NiNode root, outer, inner;
    NiGeometry target{};
    ref = {&root, nullptr, 0, 2};
    assert(!water.GetWaterGeometry(&ref) && ref.calls == 2 && water.m04 == 1);
    ref.drop = 0;
    root.m_kChildren.m_pBase[1].m_pObject = &outer;
    outer.Set(&target);
    assert(!water.GetWaterGeometry(&ref));
    root.Set(&target);
    assert(!water.GetWaterGeometry(&ref));
    root.Set(&outer);
    ref.calls = 0;
    assert(water.GetWaterGeometry(&ref) == &target && ref.calls == 4);
    BGSPlaceableWater base{true};
    ref.base = &base;
    assert(!water.GetWaterGeometry(&ref));
    outer.Set(&inner);
    inner.Set(&target);
    assert(water.GetWaterGeometry(&ref) == &target);
    base.automatic = false;
    assert(water.GetWaterGeometry(&ref) == &inner);
    base.automatic = true;
    water.m04 = ~0u;
    assert(water.GetWaterGeometry(&ref) == &target && water.m04 == 0);
    BSShader shader{};
    target.m_spShader = &shader;
    NiTListItem<TESObjectREFR*> obj{nullptr, nullptr, &ref}, skip{&obj, nullptr, nullptr};
    WaterSurface group{};
    group.m_kWaterReferences.m_pkHead = &skip;
    NiTListItem<WaterSurface*> item{nullptr, nullptr, &group};
    water.m_kWaterZoneList.m_pkHead = &item;
    shader.iShaderType = 12;
    water.DisableWaterSystem(true, true);
    assert(!target.reads && events.empty());
    shader.iShaderType = 13;
    Guarded a{}, b{};
    a.Fill(t);
    b.Fill(t + 4);
    target.property = &b.data;
    NiAVObject mesh;
    mesh.property = &a.data;
    group.geometry.m_pObject = &mesh;
    water.sp08 = t + 8;
    water.sp10 = t + 9;
    water.sp14 = t + 10;
    water.sp18 = t + 11;
    g_011c7b68 = t + 12;
    g_011c7b64 = t + 13;
    water.sound.valid = fnv_004e6620::ready = true;
    DAT_011c7a68 = 42;
    DAT_01189624 = DAT_011ad86e = 1;
    assert(water.DisableWaterSystem(false, true));
    assert(!DAT_011c7a68 && !DAT_01189624 && !DAT_011ad86e && events.empty());
    for (auto& v : t) assert(v.refs == 1);
    assert(water.DisableWaterSystem(true, false));
    assert((events == std::vector<int>{-2,-3,-1,-4, -6,-7,-5,-8, 9,10,11,13,
        -9,-10,-11,-12,-13,14,-14, 15,16,17,19,20,21,18,22}));
    a.Check();
    b.Check();
    for (auto& v : t) assert(v.refs == 0);
    assert(mesh.reads == 1 && target.reads == 1 && !water.sound.valid);
    events.clear();
    fnv_004e6620::ready = false;
    assert(water.DisableWaterSystem(true, true) && events.empty());
    assert(group.m_kWaterReferences.m_pkHead == &skip && skip.m_pkNext == &obj && obj.m_element == &ref);
}
''', ('include/NiPointer.h', 'include/NiTListItem.h'))


if __name__ == '__main__':
    run()
