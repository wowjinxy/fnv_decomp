"""Exercise the water portion of PC 00458200 separately from file loading."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_render_targets import STORAGE
from x86_world_noise import SETTER, TES, WATER


def run():
    tes = source(TES)
    assert WATER in tes
    body = method(tes, 'void WorldSpaceAssignment::TES_SetWorldSpace(')
    tail = body[body.index('        if (*reinterpret_cast<const FUN_00454b50_shell*>'):body.rindex('\n    }')]
    assert tail.count('::g_TES->GetWaterSystem()') == 2 and 'GetSky' not in tail
    check('world_noise', '\n'.join((
        r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "fnv_win32_world_noise.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
struct NiSourceTexture {
    int refs = 0, retain = 0, release = 0;
    void IncRefCount() { ++refs; ++retain; }
    void DecRefCount() { assert(refs > 0); --refs; ++release; }
} first, second;
struct TESWaterSystem;
struct TES {
    char pad[0x64];
    TESWaterSystem* pWaterSystem;
    unsigned pSky;
    TESWaterSystem* GetWaterSystem();
    void CreateTextureImage(const char*, NiPointer<NiSourceTexture>&, bool, bool);
};
''',
        STORAGE,
        method(source(SETTER), 'void BSShaderManager_SetUseNoiseMap('),
        tes[tes.index('struct TESStringComponentView\n'):tes.index('// @fnv 0x00454b50')],
        method(tes, 'char const* FUN_00454b50_shell::TESWorldSpace_GetWaterNoiseTextureName() const'),
        r'''
struct TESWorldSpace {
    char before[0x4c];
    unsigned char cFlags;
    char middle[0xe0 - 0x4d];
    TESStringComponentView WaterNoiseTexture;
    bool IsFlag4C20Set();
};
''',
        method(source('src/fallout_shared/tesworldspace.cpp'), 'bool TESWorldSpace::IsFlag4C20Set()'),
        WATER,
        next(x for x in tes.splitlines() if x.startswith('extern const char DAT_01017874[] =')),
        r'''
struct AutoMemContext {
    AutoMemContext(int n, bool flag, const char* p, int line) {
        assert(n == 0x1d && flag && line == 0x1751);
        assert(!strcmp(p, R"(D:\_Fallout3\Platforms\Common\Code\Fallout Shared\TES.cpp)"));
    }
};
struct TESWaterSystem : WorldWaterTextures { unsigned next; };
int loads;
NiSourceTexture* result;
void TES::CreateTextureImage(const char* p, NiPointer<NiSourceTexture>& slot, bool ok, bool archive) {
    assert(!strcmp(p, "noise.dds") && ok && archive && !slot.m_pObject);
    ++loads;
    slot = result;
}
TES game;
TES* g_TES = &game;
void update(TESWorldSpace* apWorldSpace) {
''',
        tail,
        r'''
}
int main() {
    TESWaterSystem water{};
    game.pWaterSystem = &water;
    game.pSky = 0x12345678;
    water.prefix[27] = 0x5a;
    water.next = 0x76543210;
    TESWorldSpace w{};
    update(&w);
    assert(!loads && !water.noise.m_pObject && DAT_011ad80c);
    w.WaterNoiseTexture.text = "noise.dds";
    result = &first;
    w.cFlags = 0x20;
    update(&w);
    assert(loads == 1 && first.refs == 1 && !DAT_011ad80c);
    update(&w);
    assert(loads == 2 && first.refs == 1 && first.retain == 3 && first.release == 2);
    w.cFlags = 0xdf;
    result = &second;
    update(&w);
    assert(!first.refs && first.release == 3 && second.refs == 1 && DAT_011ad80c);
    w.WaterNoiseTexture.text = "";
    update(&w);
    assert(!second.refs && second.release == 2 && loads == 3);
    w.WaterNoiseTexture.text = "noise.dds";
    result = nullptr;
    update(&w);
    assert(loads == 4 && !water.noise.m_pObject);
    assert(water.prefix[27] == 0x5a && water.next == 0x76543210 && game.pSky == 0x12345678);
}
''')), headers=('include/NiPointer.h',))


if __name__ == '__main__':
    run()
