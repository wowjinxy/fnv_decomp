"""Win32 GPU detection, level selection and enabled passes without a D3D device."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    manager = source('src/bsshader/bsshadermanager.cpp')
    grid = source('src/fallout_shared/gridcell.cpp')
    scripts = source('src/fallout_shared/tesscriptfunctions.cpp')
    ctor = method(source('src/staging/blk_00b40000_o2.cpp'), 'FUN_00b54280::FUN_00b54280()')
    reset = [l for l in ctor.splitlines() if l.strip().startswith(('DAT_011f91d8 ', 'DAT_011f91bc ', 'DAT_011f91c0 '))]
    assert len(reset) == 3
    check('render_passes', '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include "fnv_win32_render_passes.h"\n#include "BSShaderManager.h"',
        manager[manager.index('int DAT_011f91c0;'):manager.index('int DAT_011f91d8;') + len('int DAT_011f91d8;')],
        'unsigned char DAT_011f941e, DAT_011f94a4, DAT_011f94a6, DAT_011ad80e, DAT_011f94d8, DAT_011f94e4, DAT_011f91a4;',
        'int DAT_011ad870, DAT_011f94b8; float DAT_01200458; unsigned int DAT_011ad82c;',
        'void resetLevels() {', *reset, '}',
        method(source('src/bsshader/bsshadermanager.h'), 'BSShaderManager::etShaderLevel __cdecl'),
        method(manager, 'void __cdecl DetectGpuVendor('),
        method(grid, 'void BSShaderManager_SetEnabledPasses(int aiEnabledPasses)'),
        method(grid, 'int __cdecl BSShaderManager_GetEnabledPasses()'),
        method(scripts, 'void __cdecl BSShaderManager_EnableShadows(bool set)'),
        method(scripts, 'unsigned char BSShaderManager_GetShadows()'),
        TEST,
    ]), headers=('include/BSShaderManager.h',))


TEST = r'''
int main()
{
    using Manager = BSShaderManager;
    resetLevels();
    assert(!Manager::GetSupportedShaderLevel(false) && !Manager::GetSupportedShaderLevel(true));
    assert(BSShaderManager_GetEnabledPasses() == 0x2f);
    DetectGpuVendor(0x200, 0x200, false, 1, "ati", 96);
    assert(Manager::GetSupportedShaderLevel(false) == 4 && Manager::GetSupportedShaderLevel(true) == 6);
    DAT_011ad82c = 10;
    BSShaderManager_SetEnabledPasses(0x40000025);
    assert(!BSShaderManager_GetShadows());
    BSShaderManager_EnableShadows(true);
    assert(BSShaderManager_GetShadows() && BSShaderManager_GetEnabledPasses() == 0x40000035);
    BSShaderManager_EnableShadows(false);
    assert(BSShaderManager_GetEnabledPasses() == 0x40000025 && DAT_011ad82c == 10);
    DetectGpuVendor(0x200, 0x200, false, 1, "nv", 96);
    assert(Manager::GetSupportedShaderLevel(false) == 3 && Manager::GetSupportedShaderLevel(true) == 5);
    BSShaderManager_EnableShadows(true);
    assert(BSShaderManager_GetShadows());
    DAT_011f91c0 = 2;
    assert(!BSShaderManager_GetShadows());
    DetectGpuVendor(0x200, 0x200, true, 1, "ati", 97);
    assert(Manager::GetSupportedShaderLevel(false) == 1 && Manager::GetSupportedShaderLevel(true) == 6);
    resetLevels();
    assert(!DAT_011f91c0 && !DAT_011f91bc && DAT_011f91d8 == 47);
}
'''


if __name__ == '__main__':
    run()
