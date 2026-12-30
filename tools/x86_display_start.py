"""Win32 renderer startup: gamma publication, display enumeration and SLS state."""
from x86_doors import block, edit


def display_start(s, path):
    if path == 'include/RendererAspect.h':
        return s + '''
// 004DC2D0 sets the flag; 00870069 reads it and 004DCEF0 clears it.
extern bool g_bGRGammaDirty;
extern float g_fGRGamma;
'''
    if path == 'src/fallout_shared/renderer.cpp':
        return edit(s, 'extern bool g_bGRGammaDirty;\nextern float g_fGRGamma;',
                    'bool g_bGRGammaDirty = false;\nfloat g_fGRGamma = 1.0f;')
    if path == 'src/fallout/misc/main.cpp':
        s = edit(s, 'extern unsigned char DAT_011d890a, DAT_011c6fb8;', 'extern unsigned char DAT_011d890a;')
        return edit(s, 'if (DAT_011c6fb8)', 'if (g_bGRGammaDirty)')
    if path == 'src/bsmenu/menu.cpp':
        s = edit(s, 'extern double _gModifierZero;\n', '')
        return edit(s, 'if (ffade == _gModifierZero)', 'if (ffade == 0.0)')
    if path != 'src/staging/blk_004c0000_od.cpp':
        return s

    s = block(s, 'extern float g_fGRGamma;', '// @fnv 0x004dc2d0', 'extern float DAT_011ad83c;\n')
    s = edit(s, 'g_fGRGamma != value && value > _gModifierZero', 'g_fGRGamma != value && value > 0.0')
    s = edit(s, 'DAT_011c6fb8 = 1;', 'g_bGRGammaDirty = true;')

    # Place initialization after the actual ADL records and this file's scoped
    # Windows SDK include. 004DE197 calls 004DD2C0, not a second query overload.
    i = s.index('// Finds the primary display, queries its Eyefinity')
    j = s.index('\n}', i) + 2
    init = s[i:j]
    s = block(s, 'struct DisplayDevice4de1\n', 'extern bool DAT_01189484;', '')
    s = edit(s, init, '')
    s = block(s, 'extern bool DAT_01189484;', 'struct FUN_004de2d0_StandIn', '''// PC data defaults (01189484..98) and zero-filled display outputs.
bool DAT_01189484 = true;
float DAT_01189488 = 1280.0f / 720.0f;
float DAT_0118948c = 1280.0f;
float DAT_01189498 = 720.0f;
bool DAT_011c70ef = false;
float DAT_011c70f0 = 0.0f;

''')
    s = edit(s, 'extern float DAT_01189498;\n', '')
    s = edit(s, 'extern int(__stdcall* DAT_00fdf0a8)(void* pvModule);', '')
    s = edit(s, 'DAT_00fdf0a8(hDLL);', 'fnv_004dc710::FreeLibrary(static_cast<fnv_004dc710::HMODULE>(hDLL));')
    s = edit(s, 'void* FUN_00ec61c0(void* pvDst, int iValue, unsigned int uiSize);', '')
    s = edit(s, 'FUN_00ec61c0(&kSLSMap.iSLSMapIndex,', 'memset(&kSLSMap.iSLSMapIndex,')
    init = edit(init, 'EyefinityInfo4de1', 'EFEyefinityInfo')
    init = edit(init, 'DisplayInfo4de1', 'EFDisplayInfo')
    init = edit(init, 'DisplayDevice4de1', 'fnv_004dc710::DISPLAY_DEVICEA')
    init = edit(init, 'DAT_00fdf2f0(', 'fnv_004dc710::EnumDisplayDevicesA(')
    init = edit(init, 'pkTargets->iRectBottom > pkTargets->iRectRight',
                'pkTargets->kDisplayRect.iHeight > pkTargets->kDisplayRect.iWidth')
    # 00EC9D4A writes formatted text through the CRT stream at __iob_func()+0x20.
    init = edit(init, 'FUN_00ec9d4a(', 'std::printf(')
    return s + '''
#include <cstdio>
#include <cstddef>
static_assert(sizeof(fnv_004dc710::DISPLAY_DEVICEA) == 0x1A8);
static_assert(offsetof(fnv_004dc710::DISPLAY_DEVICEA, StateFlags) == 0xA4);
static_assert(sizeof(EFAdapterInfo) == 0x624 && sizeof(EFSLSMap) == 0x50);
static_assert(sizeof(EFEyefinityInfo) == 0x18 && sizeof(EFDisplayInfo) == 0x2C);
static_assert(offsetof(EFDisplayInfo, kDisplayRect) + offsetof(EFRect, iWidth) == 0x10);
static_assert(offsetof(EFDisplayInfo, kDisplayRect) + offsetof(EFRect, iHeight) == 0x14);

''' + init + '\n'
