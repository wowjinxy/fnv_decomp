"""Win32 GPU detection, level selection and enabled passes without a D3D device."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    manager = source('src/bsshader/bsshadermanager.cpp')
    grid = source('src/fallout_shared/gridcell.cpp')
    scripts = source('src/fallout_shared/tesscriptfunctions.cpp')
    ctor = method(source('src/staging/blk_00b40000_o2.cpp'), 'FUN_00b54280::FUN_00b54280()')
    fields = ('DAT_011f91d8 ', 'DAT_011f91bc ', 'DAT_011f91c0 ', 'DAT_011f94a4 ', 'DAT_011f94a6 ', 'DAT_011f91a4 ')
    reset = [l for l in ctor.splitlines() if l.strip().startswith(fields)]
    assert len(reset) == len(fields)
    check('render_passes', '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include "fnv_win32_render_passes.h"\n#include "BSShaderManager.h"',
        manager[manager.index('int DAT_011f91c0;'):manager.index('int DAT_011f91d8;') + len('int DAT_011f91d8;')],
        '#include "fnv_win32_gpu_caps.h"\n#include "SETTING_VALUE.h"',
        'struct TestSetting { void* vtable; SETTING_VALUE uValue; const char* key; } g_011f94d4, g_011f94e0;',
        '#include "fnv_win32_output_flags.h"',
        'bool DAT_011f941e; float DAT_01200458; unsigned int DAT_011ad82c;',
        *[l for l in manager[manager.index('unsigned char DAT_011f94a4;'):manager.index('// Sets DAT_011f91c0')].splitlines()
          if not l.startswith('extern ')],
        method(source('src/staging/blk_004c0000_od.cpp'), 'int __cdecl BSRenderState_GetGPUVendor()'),
        method(source('src/fallout/misc/main.cpp'), 'unsigned char BSShaderManager_GetImageSpaceEffects()'),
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
    assert(DAT_011ad80e == 1 && DAT_011ad870 == 0x72);
    g_011f94d4.uValue.b = true;
    g_011f94e0.uValue.b = false;
    resetLevels();
    assert(!DAT_011f94a4 && !DAT_011f94a6 && BSShaderManager_GetImageSpaceEffects());
    DetectGpuVendor(0x300, 0x300, false, 1, "IG", 255);
    assert(DAT_011f94a4 && !DAT_011f94a6 && BSRenderState_GetGPUVendor() == 3);
    assert(DAT_011ad80e && !BSShaderManager_GetImageSpaceEffects());
    g_011f94d4.uValue.b = false;
    g_011f94e0.uValue.b = true;
    DetectGpuVendor(0x300, 0x300, false, 1, "nv", 256);
    assert(DAT_011f94a6 && BSRenderState_GetGPUVendor() == 1);
    assert(!DAT_011ad80e && BSShaderManager_GetImageSpaceEffects());
    resetLevels();
    assert(!DAT_011f94a4 && !DAT_011f94a6);
    assert(!Manager::GetSupportedShaderLevel(false) && !Manager::GetSupportedShaderLevel(true));
    assert(BSShaderManager_GetEnabledPasses() == 0x2f);
    DetectGpuVendor(0x200, 0x200, false, 1, "ati", 96);
    assert(BSRenderState_GetGPUVendor() == 2 && DAT_011ad870 == 0x15);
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
    DAT_011f941e = true;
    DetectGpuVendor(0x200, 0x200, false, 0, nullptr, 96);
    assert(DAT_011f941e);
    DetectGpuVendor(0x100, 0x200, false, 0, nullptr, 96);
    assert(!DAT_011f941e);
    DAT_011f941e = true;
    DetectGpuVendor(0x200, 0, false, 0, nullptr, 96);
    assert(!DAT_011f941e);
}
'''


if __name__ == '__main__':
    run()
