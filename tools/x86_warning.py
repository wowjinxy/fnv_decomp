"""Win32 PC warning service. Adapt the integration branch's 352c8929 to native inputs."""
from x86_doors import edit

OWNER = 'src/fallout_shared/tesscriptfunctions.cpp'
HEADER = '#include "FnvWarning.h"\n'


def port_warning(s, path):
    if path == 'src/bscore/bscoremessage.cpp':
        # The text service is shared with audio. The mapped no-argument
        # return and distinct Warning() counter stay in their original units.
        return s + '\n#include "fnv_warning.inl"\n'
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


# PC 005B5E40 in startup callers and their local variants. Count *calls* in
# each recovered body, not occurrences of the name across a translation unit.
# A033B0 selects one of two tile messages at the last call in this source.
CALLS = {
    'src/bsmenu/tile.cpp': '00a031b0',
    'src/bsmenu/tile_ob1_variant.cpp': '00a033b0:4',
    'src/fallout/ai/actor.cpp': '008a1a70 008b8ca0:2',
    'src/fallout/ai/combat/combatmanager.cpp': '00991e80',
    'src/fallout/interface/menus/statsmenu.cpp': '007da2c0',
    'src/fallout_shared/facegen/bsfacegenmanager.cpp': '00650ea0 00aafb90',
    'src/fallout_shared/modelloader.cpp':
        '0043bb80 00442aa0:2 004471c0 0043b640 0043e2a0 00441e40 00443270:2',
    'src/fallout_shared/renderer.cpp': '004da4d0:2',
    'src/fallout_shared/tesanimgroup.cpp': '005f3780:3 005f3a20:10',
    'src/fallout_shared/tesfile.cpp': '004738a0',
    'src/fallout_shared/tesform.cpp': '00483d70:2 00485130 00485170',
    'src/fallout_shared/tesobjectacti.cpp': '00510770:5',
    'src/fallout_shared/tesobjectrefr.cpp': '005694c0',
    OWNER: ('005b59f0 005c05f0 005d6b60 005c12a0:3 005d7c20:2 005d8e80 005cf250 '
            '005cf490 005c45e0:2 005ccf50 005de920 005cf1a0:2 005dc5e0 005c0df0:3 '
            '005cf040:2 005cf0f0:2 005de840:2 005cdad0:2'),
}


def startup_warnings(text, path):
    if path not in CALLS:
        return text
    for item in CALLS[path].split():
        address, _, count = item.partition(':')
        start = text.index('// @fnv 0x' + address)
        end = text.index('\n}', start)
        body = text[start:end]
        before = '_FNV_Warning('
        after = '::FNV_Warning('
        if address == '00650ea0':
            before, after = 'Warning(', '::Warning('
        elif address == '008b8ca0':
            # AI context 3 precedes the format string on both branches.
            after = '::Warning('
        elif address == '00441e40':
            before = 'fnv_00441e40::_FNV_Warning('
        elif address == '005cdad0':
            before = '::_FNV_Warning('
        elif address == '00443270':
            # PC 004434D3 reads the BSStringT buffer, not a float or an ID.
            body = edit(body, '(const char*)(unsigned int)*(Flt*)&kStr', 'kStr.String()')
        text = text[:start] + edit(body, before, after, int(count or 1)) + text[end:]
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        # 0055D1D5 calls the same text-first entry with just a literal.
        text = edit(text, 'void FNV_Warning(const char*);\n', '')
    if path == 'src/fallout_shared/modelloader.cpp':
        text = edit(text, 'extern const char DAT_01016ea0[];',
                    'static const char DAT_01016ea0[] = "MODELS: ModelLoader still contains %d NIF files.\\r\\n";')
        text = edit(text, 'extern const char DAT_01016e70[];',
                    'static const char DAT_01016e70[] = "ANIMATION: ModelLoader still has %d KF files.\\r\\n";')
    return HEADER + text
