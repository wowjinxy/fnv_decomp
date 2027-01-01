"""Real Win32 factory and lifetime with observable renderer and world boundaries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_water_system import HEADER, OWNER, WORLD, GLOBALS


def run():
    system = source(HEADER)
    unit = source(OWNER)
    audio = source('src/bsaudio/bsaudio.cpp')
    sound_dtor = audio.index('inline BSSoundHandle::~BSSoundHandle()')
    native = source(GLOBALS)
    globals_used = [line for line in native.splitlines() if any(
        'g_011c7' + suffix in line for suffix in
        ('be8', 'cb8', 'b68', 'b64', 'c2c', 'ad4', 'bcc', 'c30', 'ce4', 'b80'))]
    assert len(globals_used) == 10
    members = system[system.index('class TESWaterSystem\n'):]
    state = unit[unit.index('bool DAT_011ff100;'):unit.index('// @fnv 0x004e1650')]
    check('world_water', '\n'.join([r'''
#include <cassert>
#include <intrin.h>
#include <cstring>
#include <new>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_water_containers.inl"
class BSFaceGenAnimationData;
class NiAVObject;
class ShadowSceneNode;
class NiPoint3;
class NiRefObject {
public:
    unsigned refs = 0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); --refs; }
};
class NiSourceTexture : public NiRefObject {};
class BSRenderedTexture : public NiRefObject {};
''', members, *globals_used, source('src/bsshader/imagespaceeffectparam.h'),
        method(source('src/fallout_shared/extradatalist.cpp'), 'BSSoundHandle::BSSoundHandle()'),
        audio[sound_dtor:audio.index('}', sound_dtor) + 1],
        state, r'''
NiPoint2 DAT_011f4980;
struct SettingFixture {
    bool value;
    int limit;
    bool* Bool() { return &value; }
    int* Int() { return &limit; }
} g_011c7bbc{true}, g_011c7bec{false, 2}, g_011c7afc{false, 4};
struct TES {
    char pad[0x64];
    TESWaterSystem* pWaterSystem;
    void FreeWater();
} world;
int ensures, shutdowns, returns;
BSRenderedTexture first, second;
struct Pool {
    void AddRenderedTexture(BSRenderedTexture* texture)
    {
        assert(texture->refs == 1);
        assert(texture == (returns % 2 ? &second : &first));
        assert(!g_011c7be8.m_pObject && !g_011c7cb8.m_pObject);
        if (returns % 2) assert(!first.refs);
        ++returns;
    }
} pool;
Pool* BSShaderManager_GetTextureManager() { return &pool; }
namespace FnvStartup { TESWaterSystem* CreateWorldWater(); }
void EnsureWaterRoot() { ++ensures; }
bool TESWaterSystem::DisableWaterSystem(bool release, bool final)
{
    assert(release && final && world.pWaterSystem == this);
    assert(DAT_011c7a54 && first.refs && second.refs);
    ++shutdowns;
    return true;
}
''', method(unit, 'TESWaterSystem::TESWaterSystem()'),
        method(unit, 'TESWaterSystem::~TESWaterSystem()'),
        method(unit, 'TESWaterSystem* FnvStartup::CreateWorldWater()'),
        method(source(WORLD), 'void TES::FreeWater()'), r'''
int main()
{
    NiGlobalStringTable__SDMInit();
    for (int j = 1; j <= 2; ++j)
    {
        DAT_011ad86e = 1;
        g_011c7bbc.value = j == 1;
        auto* w = world.pWaterSystem = FnvStartup::CreateWorldWater();
        assert(ensures == j && !DAT_011ad86e && DAT_011ff100 == (j == 1));
        assert(DAT_011c7a44 == 2 && DAT_011c7a40 == 4);
        assert(!w->sp08.m_pObject && !w->sp1c.m_pObject && !w->sp20.m_pObject);
        assert(!w->m_kWaterZoneList.m_pkHead && !w->m_kWaterZoneList.m_kItemCount.m_uiCount);
        assert(w->k4c.m_uiHashSize == 37 && w->k5c.m_uiHashSize == 37);
        assert(w->k6c.m_uiHashSize == 37 && w->k7c.m_uiHashSize == 37);
        assert(w->sound.iSoundID == 0xffffffff && !w->sound.bAssumeSuccess && !w->sound.eState);
        assert(!w->f98 && !w->b9c && !w->m48 && !w->f24 && !w->m30 && !w->b34 && !w->f38);
        assert(!strcmp(DAT_011c7a54->m_kHandle, "WATER"));
        NiSourceTexture noise;
        NiRefObject shared;
        w->sp1c = &noise;
        w->sp08 = &shared;
        g_011c7be8 = &shared;
        g_011c7cb8 = &shared;
        g_011c7b68 = &shared;
        g_011c7c2c = &first;
        g_011c7ad4 = &second;
        assert(shared.refs == 4 && noise.refs == 1);
        world.FreeWater();
        world.FreeWater();
        assert(!world.pWaterSystem && !DAT_011c7a54);
        assert(!noise.refs && !shared.refs && !first.refs && !second.refs);
        assert(returns == 2*j && shutdowns == j);
    }
    NiGlobalStringTable__SDMShutdown();
}
''']), ('include/NiFixedString.h', 'include/NiGlobalStringTable.h', 'include/NiPointer.h'),
          native_allocator=True)


if __name__ == '__main__':
    run()
