"""Win32: water texture ownership, preload gating and renderer reset."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_water_startup import TES, FORM, WATER


def run():
    water = source(WATER)
    flag = next(line for line in water.splitlines() if line.startswith('unsigned char DAT_01189624 = '))
    check('water_startup', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"

static int contexts;
struct AutoMemContext {
    AutoMemContext(int tag, bool enter, const char*, int) {
        assert(enter && tag == 29 && !contexts++);
    }
    ~AutoMemContext() { assert(!--contexts); }
};
struct Setting {
    bool state;
    bool* Bool() { return &state; }
} g_011c7b98, g_011c7adc;
struct NiTexture {
    int refs = 0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 0); --refs; }
};
struct NiSourceTexture : NiTexture {};
struct TESWaterForm {
    char pad[0x17c];
    NiPointer<NiTexture> spNoiseTexture;
    const char* name;
    int GetNoiseTextureNameLength() { return int(strlen(name)); }
    const char* GetNoiseTextureName() { return name; }
    void SetTexture(NiSourceTexture*);
};
struct Node { TESWaterForm* m_item; Node* m_pkNext; };
struct TESDataHandler {
    char pad[0x130];
    Node listWater;
    Node* GetTESWaterFormList() { return &listWater; }
} *g_dataHandler;
''', flag, r'''
unsigned char DAT_011ad86e;
struct TESWaterSystem {
    int disabled = 0, shown = 0;
    TESWaterSystem* next;
    bool EnableWaterSystem();
    bool DisableWaterSystem(bool, bool);
    void DisplayWater(bool visible, bool lod, bool inverse) {
        assert(visible && !lod && !inverse && DAT_01189624 && DAT_011ad86e);
        ++shown;
    }
};
struct TES {
    TESWaterSystem* water;
    NiSourceTexture* image;
    int reads, loads;
    TESWaterSystem* GetWaterSystem() { ++reads; return water; }
    void PreloadPlaceableWaterNoiseTextures();
    void CreateTextureImage(const char* name, NiPointer<NiSourceTexture>& out, bool a, bool b) {
        assert(contexts == 1 && !strcmp(name, "rain") && !out.m_pObject && a && !b);
        ++loads;
        out = image;
    }
} *g_TES;
bool TESWaterSystem::DisableWaterSystem(bool release, bool final) {
    assert(release && !final && DAT_01189624);
    ++disabled;
    DAT_01189624 = DAT_011ad86e = 0;
    g_TES->water = next;
    return true;
}
''', method(source(TES), 'void TES::PreloadPlaceableWaterNoiseTextures()'),
        method(source(FORM), 'void TESWaterForm::SetTexture('),
        method(water, 'unsigned char TESWaterSystem_GetWaterEnabled()'),
        method(water, 'bool TESWaterSystem::EnableWaterSystem()'),
        'namespace FnvStartup {', method(water, 'void ReinitializeWaterForDeviceReset()'), '}',
        r'''
int main() {
    TES world{};
    g_TES = &world;
    g_011c7b98.state = true;
    world.PreloadPlaceableWaterNoiseTextures();
    assert(world.reads == 1 && !contexts && !world.loads);
    TESDataHandler data{};
    g_dataHandler = &data;
    g_011c7b98.state = false;
    world.PreloadPlaceableWaterNoiseTextures();
    assert(world.reads == 2 && !contexts && !world.loads);
    NiSourceTexture old, replacement;
    TESWaterForm dry{}, wet{};
    dry.name = "";
    wet.name = "rain";
    dry.SetTexture(&old);
    wet.SetTexture(&old);
    assert(old.refs == 2);
    Node end{}, last{&wet, &end};
    data.listWater = {&dry, &last};
    world.image = &replacement;
    world.PreloadPlaceableWaterNoiseTextures();
    assert(world.loads == 1 && old.refs == 1 && replacement.refs == 1);
    assert(dry.spNoiseTexture.m_pObject == &old && wet.spNoiseTexture.m_pObject == &replacement);
    world.PreloadPlaceableWaterNoiseTextures();
    assert(world.loads == 2 && old.refs == 1 && replacement.refs == 1);
    last.m_pkNext = nullptr;
    world.image = nullptr;
    world.PreloadPlaceableWaterNoiseTextures();
    assert(world.loads == 3 && !contexts && !replacement.refs && !wet.spNoiseTexture.m_pObject);
    dry.SetTexture(nullptr);
    assert(!old.refs);
    using FnvStartup::ReinitializeWaterForDeviceReset;
    assert(TESWaterSystem_GetWaterEnabled() == 1);
    world.reads = 0;
    ReinitializeWaterForDeviceReset();
    assert(world.reads == 1);
    TESWaterSystem a{}, b{};
    world.water = &a;
    a.next = &b;
    b.next = &a;
    DAT_01189624 = 0;
    ReinitializeWaterForDeviceReset();
    assert(world.reads == 2 && !a.disabled && !b.shown);
    DAT_01189624 = 1;
    g_011c7adc.state = true;
    ReinitializeWaterForDeviceReset();
    assert(world.reads == 5 && a.disabled == 1 && !a.shown && b.shown == 1);
    assert(!b.EnableWaterSystem() && b.shown == 1);
    g_011c7adc.state = false;
    ReinitializeWaterForDeviceReset();
    assert(world.reads == 8 && b.disabled == 1 && !a.shown);
    assert(!TESWaterSystem_GetWaterEnabled() && DAT_011ad86e == 1);
}
''']), ('include/NiPointer.h',))


if __name__ == '__main__':
    run()
