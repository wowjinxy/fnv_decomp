#!/usr/bin/env python3
"""Run the native Win32 settings smoke test from current sources at /Od and /O2."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from link_x64 import is_native_image
from x64_sources import prepare_selected_tree


def run():
    cl, env = find_msvc('x86')
    units = ('src/bsmain/setting_h_unit.cpp', 'src/generated/setting_float_initializers.cpp')
    with TemporaryDirectory(prefix='fnv-settings-') as scratch:
        tree = Path(scratch) / 'sources'
        prepare_selected_tree(ROOT, tree, units, 'x86')
        for opt in ('Od', 'O2'):
            # Keep both the native objects and the generated INIs separate per run.
            out = Path(scratch) / opt
            out.mkdir()
            image = out / 'settings.exe'
            print(f'Win32 settings /{opt}', flush=True)
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/bigobj', '/' + opt,
                '/Zc:sizedDealloc-', '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                str(ROOT / 'tools/x64/settings_smoke.cpp'), *(str(tree / unit) for unit in units),
                '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86', 'advapi32.lib',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 settings test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
            release_image(image)


if __name__ == '__main__':
    run()
