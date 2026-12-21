#!/usr/bin/env python3
"""Run the Win32 PC 00C68900 walker on an in-memory native scene graph."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section
from x64_sources import prepare_selected_tree


UNIT = 'src/staging/blk_00c60000_o2.cpp'
CORE = 'src/gamebryo2.2/corelibs/nimain/'
SCENE = ('fnv_native_allocator', 'fnv_native_scene_stream', 'fnv_native_nistream',
         'fnv_native_nistream_strings', 'fnv_native_extradata', 'fnv_native_nistream_load',
         'fnv_native_packed_collision')


def fixture():
    # Same lock and vector providers as the in-memory tile scene fixture.
    point = CORE + 'console/nipoint3.inl'
    return '\n'.join((
        section(CORE + 'nipropertystate.cpp', 'RecursiveSpinLock NiPropertyState::ms_kPropertyLock;', end=';'),
        section(point, 'float NiPoint3::ComputeMagnitude() const'),
        section(point, 'float NiPoint3::UnitizeGetLength()'),
        section(UNIT, 'struct CollisionObjectCountContext', 'typedef void (*CollisionObjectCountCallback)', end=';'),
        section(UNIT, 'void __cdecl bhkWorld_DoObjectRec(NiAVObject*'),
    ))


def run(out, headers):
    if headers is None:
        headers = out / 'sources'
        prepare_selected_tree(ROOT, headers, [], 'x86')
    include = headers.resolve() / 'include'
    if not (include / 'fnv_x64.h').is_file():
        raise SystemExit('Expected a prepared Win32 sources tree containing include/fnv_x64.h')
    cl, env = find_msvc('x86')
    env.update(TMP=str(out), TEMP=str(out))
    (out / 'bhk_walk_body.inl').write_text(fixture(), encoding='latin1')
    support = ROOT / 'tools/x64'
    for opt in ('Od', 'O2'):
        image = out / ('bhk_walk_' + opt + '.exe')
        print(f'Win32 bhkWorld scene walk /{opt}', flush=True)
        subprocess.run([
            cl, '/nologo', '/MT', '/' + opt, '/EHsc', '/Gy', '/MP4', '/std:c++17', '/UNDEBUG',
            '/Zc:sizedDealloc-', '/FIintrin.h', '/I' + str(include), '/I' + str(out),
            *(str(support / (name + '.cpp')) for name in ('bhk_walk_smoke', *SCENE)),
            str(ROOT / CORE / 'nicollisionobject.cpp'), str(ROOT / 'src/bscore/bsspinlock_h_unit.cpp'),
            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/OPT:REF', '/MACHINE:X86', 'user32.lib',
        ], cwd=out, env=env, check=True)
        if not is_native_image(image, 'x86'):
            raise RuntimeError('Expected a Win32 scene walker test')
        subprocess.run([image], cwd=out, env=env, check=True, timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reuse-headers', type=Path, metavar='SOURCES', help='Existing prepared Win32 source tree')
    args = parser.parse_args()
    with TemporaryDirectory(prefix='fnv-bhk-walk-') as folder:
        run(Path(folder), args.reuse_headers)
