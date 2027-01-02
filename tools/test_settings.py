#!/usr/bin/env python3
"""Run the native Win32 settings smoke test from current sources at /Od and /O2."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from link_x64 import is_native_image
from x64_sources import prepare_selected_tree
from test_x86_actor_stop import method, source as ported
from x86_display_passes import GETTERS
from x86_render_targets import STORAGE


def display_fixture(main):
    """Exercise the startup expressions against the real Win32 catalog."""
    land = ported('src/bsshader/shadowlightshader.cpp')
    drop = next(line for line in main.splitlines() if '::lodLandDropAmount =' in line)
    initial = next(line for line in land.splitlines() if line.startswith('float FnvStartup::lodLandDropAmount ='))
    types = land[land.index('struct ShadowlightshaderVector4fView'):land.index('extern float DAT_011f940c, DAT_011f94ac;')]
    shader = method(land, 'void __stdcall ShadowLightShader_SetupGeometryConstants_LODLandParams(')
    # Only the complete pass-254 path; later passes have other inputs.
    branch = shader[shader.index('    if (epass == 254)'):shader.index('    if (epass == 97)')]
    getters = [
        method(main, 'unsigned char ' + name + '()') for _, _, name in GETTERS
    ]
    grid = ported('src/fallout_shared/gridcell.cpp')
    scripts = ported('src/fallout_shared/tesscriptfunctions.cpp')
    start = main.index('    unsigned int f = (Display_bDoAmbientPass_Get()')
    lights = main[start:main.index('    f |= 0x10;', start)]
    start = main.index('    unsigned int eb = TESRenderer_GetDoActorShadows()')
    shadows = main[start:main.index('    DAT_011ad82c = eb;', start)]
    renderer = ported('src/fallout_shared/renderer.cpp')
    start = renderer.index('    DAT_011f941f = ')
    targets = renderer[start:renderer.index('    bool b12;', start)]
    switches = [line for line in renderer.splitlines() if line.startswith(tuple(
        '    DAT_011f' + suffix + ' = ' for suffix in
        ('94a8', '94a9', '91a3', '9488', '9489', '94b4', '9425', '9428')))]
    assert len(switches) == 8
    texture = [line for line in renderer.splitlines() if line.strip().startswith(tuple(
        'DAT_' + key + ' = ' for key in
        ('0126efc4', '0126efc8', '011ad830', '011ad832', '011ad834', '011ad838', '011f91b0')))]
    assert len(texture) == 7
    output = [line for line in renderer.splitlines() if line.startswith(
        ('    DAT_011f941e = ', '    DAT_011f9422 = ', '    DAT_011f9421 = '))]
    assert len(output) == 3
    start = renderer.index('    DAT_011f9190 = ')
    dimmers = renderer[start:renderer.index('    DAT_011f9444 = ', start)]
    start = renderer.index('    DAT_011f9444 = ')
    fades = renderer[start:renderer.index('    DAT_011f945c = ', start)]
    start = renderer.index('    DAT_011f946c = ')
    decals = renderer[start:renderer.index('    DAT_011f9488 = ', start)]
    menu = ported('src/fallout/interface/menus/startmenu.cpp')
    blur = ported('src/staging/blk_00860000_od.cpp')
    getters_start = blur.index('float __cdecl TESRenderer_GetBlurSunBrightness()')
    getters_end = blur.index('\n}', blur.index('void __cdecl SkyShader_SetSkyBrightness(', getters_start)) + 2
    init = method(blur, 'void TESMain_ImagespaceInit()')
    # Only the selection preceding the unrelated form-factory chain.
    select = init[init.index('    if (DAT_011f941e'):init.index('    value = ')]
    sliders = [method(menu, 'void __cdecl SettingsMenu_' + name + 'Fade(StartMenu::UserOption* apOption)')
               for name in ('Light', 'Shadow', 'Specularity')]
    return '\n'.join([
        '#include "fnv_win32_lod_land.h"', initial,
        'namespace LandTest {', types,
        'static_assert(offsetof(Params,value80)==0x80);',
        'void load() {', drop, '}',
        'ShadowlightshaderVector4fView output(0,0,0,0);',
        'const float* DAT_011fa0b0 = &output.x;',
        'void write(unsigned epass, Params* pprop) {', branch, '}',
        '''bool check(float expected) {
            Params input{};
            input.value80 = 42.5f;
            write(254, &input);
            return output.x==42.5f && output.y==expected && output.z==0 && output.w==0;
        }
        }''',
        *getters, method(grid, 'unsigned char TESRenderer_GetDoCanopyShadowPass()'),
        method(scripts, 'void Renderer_SetDoCanopyShadowPass(bool abVal)'),
        'static unsigned lights() {', lights, 'return f; }',
        'static unsigned shadows() {', shadows, 'return eb; }',
        'namespace TargetTest {', STORAGE,
        'bool DAT_011f941e, DAT_011f9421; char DAT_011f9422;',
        'void output(int hr62) {', *output, '}',
        'float shaderToneA, shaderToneB, DAT_011ff8ac, DAT_011ff8b0;',
        blur[getters_start:getters_end], 'void setBlur() {', select, '}',
        'void texture(int r510) {', *texture, '}',
        'void setup(int hr62, unsigned mask) { struct { unsigned TextureFilterCaps; } caps{mask};',
        targets, *switches, '}', '}',
        'namespace DimmerTest {',
        'float DAT_011f9190, DAT_011f918c, DAT_011f9188;',
        'void setup() {', dimmers, '}', '}',
        'namespace FadeTest {',
        'struct StartMenu { enum { FLAG_SAVE_OPTIONS = 32 }; bool saving;',
        'bool IsFlagSet(int bit) const { assert(bit == 32); return saving; }',
        'struct UserOption { int iVal, iDefaultVal; unsigned iNumSettings; }; };',
        'StartMenu menu; StartMenu* DAT_011daac0 = &menu;',
        method(menu, 'void SettingsMenu_GeneralSubtitles('),
        method(menu, 'void SettingsMenu_ToggleDialogueSubtitles('),
        'struct InventoryStackRecord { static float RoundToNearestStep(float, float); };',
        method(ported('src/fallout_shared/inventorychanges.cpp'), 'float InventoryStackRecord::RoundToNearestStep('),
        'float DAT_011f9444, DAT_011f9448, DAT_011f944c, DAT_011f9450, DAT_011f9454, DAT_011f9458;',
        'float DAT_011f946c, DAT_011f9470, DAT_011f9474, DAT_011f9478;',
        'void setup() {', fades, decals, '}', *sliders, '}',
    ])


def run():
    cl, env = find_msvc('x86')
    units = ('src/bsmain/setting_h_unit.cpp', 'src/generated/setting_float_initializers.cpp',
             'src/gamebryo2.2/corelibs/nisystem/console/nisystem_copies_038.cpp')
    main = 'src/fallout/misc/main.cpp'
    with TemporaryDirectory(prefix='fnv-settings-') as scratch:
        tree = Path(scratch) / 'sources'
        prepare_selected_tree(ROOT, tree, (*units, main), 'x86')
        # Compile the actual Main setting consumer with test-only world services.
        source = (tree / main).read_text(encoding='latin1')
        start = source.index('struct SLPoint3\n')
        end = source.index('\n}', source.index('void __cdecl Main_InitStartCell(', start)) + 2
        # Exercise both real editor-ID searches, including their precedence.
        fixture = '\n'.join([
            source[start:end],
            method(ported('src/fallout_shared/tesdatahandler.cpp'),
                   'TESObjectCELL* TESDataHandler::LookupCellByEditorID('),
            method(ported('src/fallout_shared/tesworldspace.cpp'),
                   'TESObjectCELL* TESWorldSpace::LookupCellByEditorID('),
        ])
        (tree / 'include/start_cell_test.inl').write_text(fixture, encoding='latin1')
        (tree / 'include/display_test.inl').write_text(display_fixture(source), encoding='latin1')
        for opt in ('Od', 'O2'):
            # Keep both the native objects and the generated INIs separate per run.
            out = Path(scratch) / opt
            out.mkdir()
            image = out / 'settings.exe'
            print(f'Win32 settings /{opt}', flush=True)
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/bigobj', '/' + opt,
                '/Zc:sizedDealloc-', '/DFNV_TEST_START_CELL', '/I' + str(tree / 'include'),
                '/FI' + str(tree / 'include/fnv_x64.h'),
                str(ROOT / 'tools/x64/settings_smoke.cpp'), *(str(tree / unit) for unit in units),
                '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86', 'advapi32.lib',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 settings test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
            release_image(image)


if __name__ == '__main__':
    run()
