#!/usr/bin/env python3
"""Check the Win32 pass-graph code in isolation from a graphics device."""

import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_x86_actor_stop import method, source
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree
from x86_menu_background import INTERFACE, MAIN


UNIT = 'src/bsshader/imagespaceeffect.cpp'


def run():
    with TemporaryDirectory(prefix='fnv-pass-graph-') as folder:
        check(Path(folder))


def check(out):
    cl, env = find_msvc('x86')
    sources = out / 'sources'
    prepare_selected_tree(ROOT, sources, [UNIT], 'x86')
    for path, guard in (('include/ImageSpaceEffect.h', '"PC effect size"'), (UNIT, '"PC texture filter"')):
        if guard not in (sources / path).read_text(encoding='latin1'):
            raise RuntimeError(f'Missing layout check in generated {path}: {guard}')
    native = ROOT / 'tools/x64'
    manager = source('src/bsshader/imagespacemanager.cpp')
    water = source('src/fallout_shared/teswater.cpp')
    script = source('src/fallout_shared/tesscriptfunctions.cpp')
    init = method(source('src/staging/blk_00860000_od.cpp'), 'void TESMain_ImagespaceInit()')
    (out / 'motion_blur_bodies.inl').write_text('\n'.join([
        next(l for l in manager.splitlines() if l.startswith('ImageSpaceManager* DAT_011f91ac = ')),
        method(manager, 'ImageSpaceManager* ImageSpaceManager::BSShaderManager_GetImageSpaceManager()'),
        method(water, 'ImageSpaceEffect* ImageSpaceManager::GetEffect_004ebbc0('),
        method(script, 'void ImageSpaceManager::SetMotionBlurConst(float value)'),
        'static void ApplyStartupMotionBlur(float value) {', init[init.index('    auto* manager = '):],
    ]), encoding='ascii')
    main, interface = source(MAIN), source(INTERFACE)
    (out / 'menu_background_bodies.inl').write_text('\n'.join([
        next(l for l in main.splitlines() if l.startswith('bool DAT_011dea29 = ')),
        method(interface, 'void FnvMenuBackgroundPrefix::SetBlend('),
        method(interface, 'void FnvMenuBackgroundPrefix::SetEnabled('),
        method(interface, 'void ImageSpaceManager::SetMenuBGBlendEnabled('),
        method(interface, 'void ImageSpaceManager::SetMenuBGBlendValue('),
        'namespace FnvStartup {',
        method(main, 'void ReleaseMenuBackgroundForDeviceReset()\n{'),
        '}',
    ]), encoding='ascii')
    for opt in ('Od', 'O2'):
        execute(out, sources, cl, env, native, opt)


def execute(out, sources, cl, env, native, opt):
    image = out / ('imagespace-inputs-' + opt + '.exe')
    subprocess.run([
        cl, '/nologo', '/std:c++17', '/' + opt, '/EHsc', '/MT', '/Zc:sizedDealloc-', '/I' + str(out),
        '/I' + str(sources / 'include'), '/I' + str(sources / 'src/bsshader'),
        str(native / 'imagespace_effect_inputs_smoke.cpp'),
        str(native / 'fnv_native_allocator.cpp'), str(native / 'fnv_native_global_new.cpp'),
        '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
    ], env=env, cwd=out, check=True)
    if not is_native_image(image, 'x86'):
        raise RuntimeError('Expected a Win32 image-space inputs test')
    subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
    release_image(image)


if __name__ == '__main__':
    run()
