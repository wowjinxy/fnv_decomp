"""Exercise the generated Win32 Havok checks, including the skeleton mapper."""
import argparse
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import time

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from x64_vector_checks import OWNER, VECTOR, NORMAL, QUAT, MATRIX, MAPPER, ROTATION, TRANSFORM
from x64_sources import prepare_selected_tree


def release_image(exe, *, timeout=5):
    # Windows can retain the image briefly after a process exits.
    deadline = time.monotonic() + timeout
    while True:
        try:
            exe.unlink()
            return
        except PermissionError as exc:
            # Recently exited test images can report either access denied
            # or a sharing violation. Keep the same bounded retry for both.
            if exc.winerror not in (5, 32) or time.monotonic() >= deadline:
                raise
            time.sleep(0.1)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    owner, mapper = unit(OWNER), unit(MAPPER)
    rotation, transform = unit(ROTATION), unit(TRANSFORM)
    collapse = unit('src/havok/physics/utilities/collide/shapeutils/collapsetransform/'
                    'hkptransformcollapseutil_ehsc_noehsc_variant.cpp')
    bodies = {
        'finite': owner[owner.index('// @fnv 0x00c7f4a0'):owner.index('extern int DAT_01267b70;', owner.index('// @fnv 0x00c7f500'))],
        'xyz': function(unit(VECTOR), '// @fnv 0x00c7f4e0'),
        'normal': function(unit(NORMAL), '// @fnv 0x00c7f520') + function(unit(NORMAL), '// @fnv 0x00c7f5b0'),
        'quat': function(unit(QUAT), '// @fnv 0x00cb24c0'),
        'matrix': function(unit(MATRIX), '// @fnv 0x00cd4af0'),
        'rotation': (rotation[rotation.index('#include "hkRotation.h"'):rotation.index('// @fnv 0x00cb2d70')]
                     + function(rotation, '// @fnv 0x00cb2d70')),
    }
    with TemporaryDirectory(prefix='vector-checks-') as scratch:
        temp = Path(scratch)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [], 'x86')
        for name, code in bodies.items():
            (temp / (name + '.cpp')).write_text(
                '#include <math.h>\n#include "fnv_win32_quat_check.h"\n#include "hkMatrix3.h"\n' + code,
                encoding='latin1')
        (temp / 'mapper.inl').write_text(
            mapper[mapper.index('struct FnvSpawnedObject {'):mapper.index('// @fnv 0x00ce2a00')] +
            function(mapper, '// @fnv 0x00ce2a00'), encoding='latin1')
        (temp / 'transform.inl').write_text(
            '#include "hkRotation.h"\n' +
            next(line for line in collapse.splitlines() if 'hkRotation::hkRotation() {}' in line) + '\n' +
            transform[transform.index('struct S_cb2110_Foo {'):transform.index('// @fnv 0x00cb2110')] +
            function(transform, '// @fnv 0x00cb2110'), encoding='latin1')
        for opt in ('/Od', '/O2'):
            exe = temp / ('vector-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt,
                            '/I' + scratch, '/I' + str(src / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            *(name + '.cpp' for name in bodies),
                            str(ROOT / 'tools/x64/vector_checks_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, check=True, timeout=10)
            release_image(exe)
            print('Win32', opt, 'vector checks passed')


if __name__ == '__main__':
    main()
