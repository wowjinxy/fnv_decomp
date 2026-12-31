#!/usr/bin/env python3
"""Compare native scene and combat storage tests on Windows x86 and x64 independently of VS."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import prepare_selected_tree
from test_aabb_index import function, unit
from x86_av_flags import OWNER
from x86_scene_owners import OB1


UNITS = ('fnv_native_tile_lookup', 'fnv_native_allocator', 'fnv_native_scene_stream',
         'fnv_native_nistream', 'fnv_native_nistream_strings', 'fnv_native_extradata',
         'fnv_native_nistream_load', 'fnv_native_packed_collision', 'tile_lookup_smoke', 'sky_lifetime_smoke',
         'combat_storage_smoke')


def run(arch, directory):
    cl, env = find_msvc(arch)
    out = directory / arch
    out.mkdir()
    prepare_selected_tree(ROOT, out, [], arch)
    if arch == 'x86':
        # Include the same owners used in the game, without pulling in
        # unrelated CELL, queue and rendering dependencies.
        methods = (
            (OWNER, 'void FUN_0043b370_cls::NiAVObject_SetBit('),
            ('src/fallout_shared/globalfunc.cpp', 'void NiBound::SetRadius('),
            ('src/fallout_shared/tesobjectcell.cpp', 'void NiAVObject::NiAVObject_SetAlwaysDraw('),
            (OB1, 'void __cdecl BSUtilities_SetAlwaysDraw('),
        )
        (out / 'include/scene_draw_bodies.inl').write_text(
            '\n'.join(function(unit(path), sig) for path, sig in methods), encoding='ascii')
        (out / 'include/sky_initialize.inl').write_text(
            function(unit('src/fallout_shared/sky/skyobject.cpp'), 'void SkyObject::Initialize('),
            encoding='ascii')
    flags = ['/nologo', '/MT', '/O2', '/EHsc', '/Gy', '/MP4', '/std:c++17', '/Zc:sizedDealloc-',
             '/W4', '/WX', '/wd4099', '/wd4201', '/FIintrin.h']
    if arch == 'x86':
        flags.append('/wd4324')  # Intentional 16-byte alignment of heap blocks on Win32.
    # IntelliSense reads the original headers. Check them independently of
    # the generated game tree, including callers that use packed records.
    for packing in (4, 8):
        alignment = 4 if arch == 'x86' else packing
        subprocess.run([cl, *flags, '/Zs', f'/Zp{packing}', f'/DFNV_TEST_SCENE_PACK={alignment}',
                        '/I' + str(ROOT / 'include'), str(ROOT / 'tools/x64/sky_lifetime_smoke.cpp')],
                       cwd=out, env=env, check=True)
    flags.append('/I' + str(out / 'include'))
    sources = [str(ROOT / 'tools/x64' / (name + '.cpp')) for name in UNITS]
    image = out / 'tile.exe'
    subprocess.run([cl, *flags, *sources, '/Fe' + str(image), '/link', '/INCREMENTAL:NO',
                    '/OPT:REF', '/MACHINE:' + arch, 'user32.lib'], cwd=out, env=env, check=True)
    result = subprocess.run([str(image)], cwd=out, env=env, check=True, timeout=30,
                            stdout=subprocess.PIPE, text=True)
    if arch == 'x86':
        print('Scene draw: redirected bound, sparse traversal, radius and flags passed.')
    print(f'{arch}:\n{result.stdout}', end='', flush=True)
    return result.stdout


def main():
    with TemporaryDirectory(prefix='fnv-scene-') as scratch:
        directory = Path(scratch)
        if run('x86', directory) != run('x64', directory):
            raise SystemExit('Native scene behavior differs between Windows x86 and x64')
    print('CELL, Tile, sky, weather and combat storage matched on both Windows targets.')


if __name__ == '__main__':
    main()
