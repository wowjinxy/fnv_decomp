"""PC shader profiles and shadow-filter limits, independently of the D3D device."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    manager = source('src/bsshader/bsshadermanager.cpp')
    profiles = source('src/gamebryo2.2/corelibs/niconsolerenderer/nid3dgpuprogramcache.cpp')
    setter = source('src/staging/blk_004c0000_od.cpp')
    renderer = source('src/fallout_shared/renderer.cpp')
    shadow = source('src/bsshader/shadowscenenode.cpp')
    start = shadow.index('    if (1 == DAT_011f91a7)')
    override = shadow[start:shadow.index('    Vec3f ptr;', start)]
    assert 'int DAT_011ad868 = -1;' in shadow
    assert renderer.count('BSShaderManager::GetRenderModeName()') == 2
    assert 'BSShaderManager_SetShadowFilter(*::g_011c76cc.Setting_Int());' in renderer
    check('shader_level', '\n'.join([
        FIXTURE,
        method(manager, 'char* BSShaderManager::GetRenderModeName('),
        method(profiles, 'const char* NiD3DGPUProgramCache::GetVertexShaderProfile('),
        method(profiles, 'const char* NiD3DGPUProgramCache::GetPixelShaderProfile('),
        method(setter, 'void __cdecl BSShaderManager_SetShadowFilter('),
        'int DAT_011f91d8, DAT_011ad868 = -1;',
        'void setOverride(unsigned char DAT_011f91a7) {', override, '}',
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_shader_level.h"
int DAT_011f91c0;
unsigned int DAT_011f91bc, DAT_011f948c;
struct BSShaderManager { static char* GetRenderModeName(); };
struct NiD3DGPUProgramCache {
    static const char* GetVertexShaderProfile();
    static const char* GetPixelShaderProfile(bool);
};
void match(const char* actual, const char* expected) {
    if (expected) assert(actual && !std::strcmp(actual, expected));
    else assert(!actual);
}
'''


TEST = r'''
int main() {
    DAT_011f91d8 = 0x43560030;
    setOverride(1);
    setOverride(1);
    assert(DAT_011f91d8 == 4 && DAT_011ad868 == 0x43560030);
    setOverride(2);
    assert(DAT_011f91d8 == 0x43560030 && DAT_011ad868 == -1);
    DAT_011f91d8 = 0x20;
    setOverride(0);
    assert(DAT_011f91d8 == 0x20 && DAT_011ad868 == -1);
    const char* names[] = {"BSSM_SV_NONE", "BSSM_SV_1_X", "BSSM_SV_2_0", "BSSM_SV_2_A96",
                           "BSSM_SV_2_B96", "BSSM_SV_2_A", "BSSM_SV_2_B", "BSSM_SV_3_0"};
    const char* vs[] = {nullptr,"vs_1_1","vs_2_0","vs_2_0","vs_2_0","vs_2_0","vs_2_0","vs_3_0"};
    const char* ps[] = {nullptr,"ps_1_3","ps_2_0","ps_2_a","ps_2_b","ps_2_a","ps_2_b","ps_3_0"};
    const unsigned requests[] = {0, 1, 2, 3, 0x7fffffff, 0x80000000, 0xffffffff};
    for (int i = -1; i <= 8; ++i) {
        DAT_011f91c0 = i;
        bool valid = i >= 0 && i < 8;
        for (int j = -1; j <= 8; ++j) {
            DAT_011f91bc = j;
            match(BSShaderManager::GetRenderModeName(), valid ? names[i] : "???");
            match(NiD3DGPUProgramCache::GetVertexShaderProfile(), valid ? vs[i] : nullptr);
            match(NiD3DGPUProgramCache::GetPixelShaderProfile(false), valid ? ps[i] : nullptr);
            match(NiD3DGPUProgramCache::GetPixelShaderProfile(true), j >= 0 && j < 8 ? ps[j] : nullptr);
            for (unsigned n : requests) {
                BSShaderManager_SetShadowFilter(n);
                assert(DAT_011f948c == (i < 5 ? 0 : (n > 2 ? 2 : n)));
                assert(DAT_011f91c0 == i && DAT_011f91bc == static_cast<unsigned>(j));
            }
        }
    }
}
'''


if __name__ == '__main__':
    run()
