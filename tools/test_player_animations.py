#!/usr/bin/env python3
"""Compare animation discovery, queued file reads, grid requests and water rules on both Windows targets."""

import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, compile_unit, find_msvc
from link_x64 import (compile_allocator, compile_archive_io, compile_native_loading, compile_native_sdm, compile_support,
                      is_native_image)
from x64_sources import prepare_selected_tree


def animation_unit(sources):
    # Each matching translation unit also contains unrelated functions with
    # open game dependencies. Select actual staged bodies, never test doubles.
    def body(name, start, stop=None):
        text = (sources / 'src' / name).read_text(encoding='latin1')
        begin = text.index(start)
        return text[begin:text.index(stop, begin) if stop else None] + '\n'

    unit = '''#include "TESAnimGroup.h"
#include "TESIdleForm.h"
#include "NiTMallocInterface.h"
#include "fnv_idle_manager.h"
'''
    unit += body('bscore/bssimplelist.cpp', '// Default constructor for BSSimpleList', '#include <windows.h>')
    unit += 'template class BSSimpleList<const char*>;\n'
    unit += body('fallout_shared/bgscamerapath.cpp', 'NiFormArray::NiFormArray()', '// Returns the number of child paths')
    unit += body('gamebryo2.2/corelibs/nimain/nitlargearray.inl', '// @fnv 0x00864280')
    unit += body('fallout_shared/niformarray.cpp', 'TESForm* NiFormArray::GetFormAt(')
    unit += '#include "fnv_animation_groups.inl"\n#include "fnv_idle_manager.inl"\n'
    (sources / 'animations.cpp').write_text(unit, encoding='latin1')
    return {'source': 'animations.cpp', 'flags': []}


def build_loading_objects(arch, scratch):
    cl, env = find_msvc(arch)
    out = scratch / arch
    for name in ('obj', 'logs'):
        (out / name).mkdir(parents=True)
    sources = out / 'sources'
    units = ('src/bscore/bssimplelist.cpp', 'src/fallout_shared/tesidlemanager.cpp',
             'src/fallout_shared/tesanimgroup.cpp', 'src/fallout_shared/niformarray.cpp',
             'src/fallout_shared/bgscamerapath.cpp', 'src/gamebryo2.2/corelibs/nimain/nitlargearray_h_unit.cpp',
             'src/bsmain/setting_h_unit.cpp', 'src/bsmain/bstaskmanager_h_unit.cpp')
    recipes = json.loads((ROOT / 'build/units.json').read_text(encoding='utf-8'))['units']
    selected = [(i, u) for i, u in enumerate(recipes, 1)
                if u['source'].startswith('third_party/zlib-1.2.1/') or u['source'] in
                ('src/bsmain/setting_h_unit.cpp', 'src/bsmain/bstaskmanager_h_unit.cpp')]
    prepare_selected_tree(ROOT, sources, [u['source'] for _, u in selected] +
                          list(units) + ['src/bssystem/filefinder_filefinder_decls.h',
                                         'src/bssystem/archive_lookup.h'], arch)
    objects = []
    for i, unit in [(0, animation_unit(sources)), *selected]:
        result = compile_unit(i, unit, cl, env, out, sources, False, arch)
        if result['error']:
            raise RuntimeError(Path(result['log']).read_text(encoding='utf-8'))
        objects.append(result['object'])
    objects.extend([compile_archive_io(cl, env, out, sources), compile_allocator(cl, env, out, sources),
                    *compile_native_sdm(cl, env, out, sources), compile_support(cl, env, out, 'zlib_memory')])
    # Exercise the real I/O workers and archive stream up through reading
    # the animation bytes. Sequence decoding requires additional game types.
    objects.extend(path for path in compile_native_loading(cl, env, out, sources)
                   if path.stem != 'fnv_native_queued_kf')
    return cl, env, out, sources, objects


def run(arch, scratch, game):
    cl, env, out, sources, objects = build_loading_objects(arch, scratch)
    objects.append(compile_support(cl, env, out, 'animation_smoke', (sources / 'include',), cxx=True,
                                   options=('/std:c++17', '/Zc:sizedDealloc-', '/FI' + str(sources / 'include/fnv_x64.h'))))
    objects.append(compile_support(cl, env, out, 'world_loading_smoke', (sources / 'include',), cxx=True,
                                   options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4099', '/wd4201',
                                            '/FI' + str(sources / 'include/fnv_x64.h'))))
    image = out / 'animations.exe'
    linker = Path(cl).with_name('link.exe')
    subprocess.run([str(linker), '/NOLOGO', '/INCREMENTAL:NO', '/OPT:REF',
                    '/SUBSYSTEM:CONSOLE', '/MACHINE:' + arch, '/OUT:' + image.name, *map(str, objects),
                    'user32.lib', 'advapi32.lib'], cwd=out, env=env, check=True)
    if not is_native_image(image, arch):
        raise RuntimeError(f'not a {arch} executable')
    result = subprocess.run([str(image), *([str(game)] if game else [])], cwd=out, check=True,
                            env=env, stdout=subprocess.PIPE, text=True, timeout=60)
    print(f'{arch}: {result.stdout}', end='', flush=True)
    return result.stdout


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--game', type=Path, help='also read Data/Fallout - Meshes.bsa from this game directory')
    args = parser.parse_args()
    root = args.game.resolve() if args.game else None
    with TemporaryDirectory(prefix='fnv-animations-') as directory:
        if run('x86', Path(directory), root) != run('x64', Path(directory), root):
            raise SystemExit('Animation discovery differs between Windows targets')
