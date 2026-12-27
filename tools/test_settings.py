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
        # Provide only the unused virtual slots on the test world's interface.
        fixture = source[start:end]
        for slot in range(0, 0x130, 4):
            fixture += f'\nvoid SLWorldSpace::v{slot:03X}() {{ std::abort(); }}'
        (tree / 'include/start_cell_test.inl').write_text(fixture, encoding='latin1')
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
