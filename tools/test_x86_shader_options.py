"""Win32 renderer capability probes, texture selection, and shadow/refraction state."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shader_options import OPTIONS


def run():
    renderer = source('src/fallout_shared/renderer.cpp')
    read = source('src/bsshader/bstexturemanager_o2_variant.cpp')
    setup = source('src/staging/blk_004c0000_od.cpp')
    start = renderer.index('    int fmt33;')
    fill = renderer[start:renderer.index('        r510 = FnvStartup::CheckDeviceFormat', start)]
    branch = read.index('    if (eFormat && !(uiFlags & 8))')
    start = read.index('        bool b = false;', branch)
    test = read[start:read.index('        if (!b)', start)]
    fallback = read[branch:read.index('    return pool.Borrow', start)]
    check('shader_options', '\n'.join([
        '#include <cassert>\n#include "fnv_win32_shader_options.h"', OPTIONS,
        method(source('src/fallout_shared/magic/effectitem.cpp'), 'int __cdecl BSMAX_00647b70('),
        method(setup, 'void BSShaderManager_EnableUseRefractionShader('),
        method(setup, 'unsigned char __cdecl BSShaderManager_GetUseRefractionShader('),
        method(setup, 'void __cdecl BSShaderManager_SetMaxShadowMaps('),
        method(source('src/staging/blk_00b40000_o2.cpp'),
               'void __cdecl BSShaderManager_ResetNextAvailableShadowMapAccumulator('),
        DEVICE, 'void probe() {', fill, '} }',
        'bool supports(int eFormat) {', test, 'return b; }',
        'int choose(int eFormat, int uiFlags) {', fallback, 'return eFormat; }',
        TEST,
    ]))


DEVICE = r'''
using D3DFORMAT = int;
constexpr int D3DRTYPE_TEXTURE = 3;
constexpr int codes[] = {23,24,25,26,81,20,21,22,114,113,36,116,50,34,112};
int device, pass, slot;
namespace FnvStartup {
    int CheckDeviceFormat(int, int usage, int type, int format) {
        assert(usage == 0 && type == 3 && slot < 15 && codes[slot] == format);
        return (pass & (1 << slot++)) ? 0 : -1;
    }
}
'''


TEST = r'''
int main() {
    assert(!DAT_011f9168 && !DAT_011f916c && !DAT_011f9180 && !DAT_011f9181);
    for (pass = 0; pass < 32768; ++pass) {
        slot = 0;
        probe();
        assert(slot == 15);
        for (int i = 0; i < 15; ++i) {
            assert(DAT_011f9194[i] == ((pass >> i) & 1));
            assert(supports(codes[i]) == bool((pass & (1 << i)) || (i == 12 && (pass & (1 << 13)))));
        }
        assert(choose(36, 0) == ((pass & (1 << 10)) ? 36 : 113));
        assert(choose(36, 8) == 36 && choose(23, 0) == 23 && choose(0, 0) == 0);
    }
    DAT_011f9181 = 0xA5;
    for (int i = 0; i < 256; ++i) {
        BSShaderManager_EnableUseRefractionShader(static_cast<unsigned char>(i));
        assert(BSShaderManager_GetUseRefractionShader() == i && DAT_011f9181 == 0xA5);
    }
    assert(BSMAX_00647b70(-8, -3) == -3 && BSMAX_00647b70(7, -1) == 7);
    DAT_011f9168 = 11;
    BSShaderManager_SetMaxShadowMaps(32);
    assert(DAT_011f9168 == 11 && DAT_011f916c == 32);
    BSShaderManager_ResetNextAvailableShadowMapAccumulator();
    assert(DAT_011f9168 == 0 && DAT_011f916c == 32);
}
'''


if __name__ == '__main__':
    run()
