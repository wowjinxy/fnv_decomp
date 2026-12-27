"""Win32 PC warning service. Adapt the integration branch's 352c8929 to native inputs."""
from x86_doors import edit

OWNER = 'src/fallout_shared/tesscriptfunctions.cpp'
HEADER = '#include "FnvWarning.h"\n'


def port_warning(s, path):
    if path == OWNER:
        # Leave the mapped no-argument return and the distinct Warning() counter alone.
        return edit(s, '// @fnv 0x005b5e40', '#include "fnv_warning.inl"\n\n// @fnv 0x005b5e40')
    if path == 'src/fallout/dialogue/menutopic.cpp':
        s = edit(s, 'Warning((const char*)6,', '::Warning(6,')
        s = edit(s, 'extern "C" char DAT_0107dd28;',
                 'static const char speechFailure[] = // 0107DD28\n'
                 '    "SpeechChallengeFailure topic had no matching info for this topic; returning to original list.";')
        s = edit(s, 'int Warning_005b5e40(int a, const char* b);\n', '')
        return HEADER + edit(s, 'Warning_005b5e40(6, (const char*)&DAT_0107dd28);', '::Warning(6, speechFailure);')
    if path == 'src/fallout/interface/menus/bartermenu.cpp':
        s = edit(s, 'extern const char str_010707d0[];',
                 'static const char nullVendor[] = "Barter menu called with NULL vendor!  Oh, noes!"; // 010707D0')
        s = edit(s, 'extern const char str_01070760[];',
                 'static const char barterFailed[] = // 01070760\n'
                 '    "MENUS: Barter Menu Creation Failed... Are your menu and art resources up to date?";')
        s = edit(s, 'struct ErrLog\n{\n    static void __cdecl Warning_005b5e40(const char* a);\n};\n', '')
        s = edit(s, 'int __cdecl Warning_005b5e40(int a, const char* b);\n', '')
        s = edit(s, 'Warning_005b5e40(0x12, str_010707d0);', '::Warning(18, nullVendor);')
        return HEADER + edit(s, 'ErrLog::Warning_005b5e40(str_01070760);', '::Warning(barterFailed);')
    if path in ('src/fallout/ai/combat/missileprojectile.cpp', 'src/staging/blk_00760000_od.cpp'):
        s = edit(s, 'void __cdecl Warning_005b5e40(int, const char*, ...);\n', '')
        if path.startswith('src/staging/'):
            return HEADER + edit(s, 'Warning_005b5e40(\n            7,', '::Warning(\n            7,', 3)
        s = edit(s, 'extern const char DAT_0108fd78[];',
                 'static const char missingProjectile3D[] = // 0108FD78\n'
                 '    "---> Get3D() has failed in MissileProjectile::UpdateProjectile for projectile: %s!";')
        return HEADER + edit(s, 'Warning_005b5e40(11, DAT_0108fd78,', '::Warning(11, missingProjectile3D,')
    return s
