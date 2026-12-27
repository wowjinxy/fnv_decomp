"""Test the generated Win32 position dispatch and both providers in separate units."""
import subprocess
import time
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_scene_bounds import excerpt
from x64_sources import port_source, prepare_selected_tree


def run(sources=None):
    path = 'src/staging/blk_00a20000_o2.cpp'
    code = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    animation = 'src/gamebryo2.2/corelibs/nianimation/'
    sampler = animation + 'niposkey.cpp'
    header = animation + 'niposkey_decls.h'
    decls = port_source((ROOT / header).read_text(encoding='latin1'), header, 'x86')
    sample = '\n'.join((
        '#include "fnv_position_sample.h"', '#include "niposkey_decls.h"', '#include <float.h>',
        excerpt(sampler, 'NiPoint3 PositionKeyInterpolator::InterpolatePosition(', '\n}'),
        excerpt(sampler, 'static const NiPoint3 defaultPosition', ';'),
        excerpt(sampler, 'NiPoint3 __cdecl GetKeyPosAtTime(', '\n}'),
    ))
    point = 'src/gamebryo2.2/corelibs/nimain/nipoint3.cpp'
    lines = ['#include "NiPoint3.h"', '#include "NiAnimationKey.h"', '#include <string.h>',
             excerpt(path, 'bool NiAnimationKey::FindKeyIndex(', '\n}'),
             excerpt(point, 'const NiPoint3 NiPoint3::ZERO', ';'),
             excerpt('src/staging/blk_00a20000_o2_decl_variant.cpp',
                     'float __cdecl Object_ComputeValue_00a291e0()\n{', '\n}'),
             '#include "fnv_position_curve.inl"', '#include "fnv_position_insert.inl"',
             'void RegisterPositionCurves() {']
    # Several registrations use the same temporary variable name.
    # Scope the actual index calculation and writes to the PC routine.
    for address, mode in [('a27aa0', 0), ('a2aa50', 1), ('a28620', 2), ('a2baa0', 3), ('a2d5b0', 5)]:
        body = code.split('// @fnv 0x00' + address)[1].split('\n}')[0]
        args = body.split('(int ')[1].split(',')[0], body.split(', int ')[1].split(')')[0]
        lines.append(f'    {{ int {args[0]} = 1, {args[1]} = {mode};')
        columns = ['Interpolate', 'Derivative1', 'Derivative2', 'Curvature']
        if mode:
            columns.append('Insert')
        if mode in (2, 3):
            columns.append('Fill')
        lines.extend(line for line in body.splitlines() if line.strip().startswith(('int iVar1 =', 'unsigned int idx =')))
        for column in columns:
            prefix = f'FnvKeys::registry.functions[FnvKeys::{column}]'
            lines.append(next(line for line in body.splitlines() if line.strip().startswith(prefix)))
        lines.append('    }')
    lines.append('}')
    cl, env = find_msvc('x86')
    native = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-position-') as tmp:
        out = Path(tmp)
        if sources is None:
            sources = out / 'sources'
            prepare_selected_tree(ROOT, sources, [], 'x86')
        allocator = compile_allocator(cl, env, out, sources)
        adjust = excerpt('src/staging/blk_00a40000_o2.cpp',
                         'void __cdecl NiInterpScalar_AdjustBezier(float a0,', '\n}')
        (out / 'adjust.cpp').write_text(adjust, encoding='latin1')
        # Keep the generated registry view while resolving the project header
        # through /I rather than the source tree's relative directory depth.
        (out / 'niposkey_decls.h').write_text(
            decls.replace('../../../../include/NiAnimationKey.h', 'NiAnimationKey.h'), encoding='latin1')
        (out / 'sample.cpp').write_text(sample, encoding='latin1')
        (out / 'position_slots.inl').write_text('\n'.join(lines), encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            # Compile the unchanged matching unit separately: it uses
            # implicit double-to-float stores and one unused PC argument.
            subprocess.run([cl, '/nologo', '/c', '/MT', '/std:c++17', '/' + opt, 'adjust.cpp'],
                           cwd=out, env=env, check=True)
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/W4', '/WX', '/' + opt,
                            # NiPoint3's anonymous coordinate union is an MSVC extension.
                            '/I' + tmp, '/I' + str(native), '/external:I' + str(sources / 'include'), '/external:W3',
                            str(native / 'position_curve_smoke.cpp'), str(out / 'sample.cpp'),
                            str(allocator), str(out / 'adjust.obj'),
                            '/Tp' + str(native / 'fnv_position_curvature.inl'),
                            '/FI' + str(native / 'fnv_position_curve.h'), '/Fe:' + str(image),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise ValueError('expected a Win32 executable')
            subprocess.run([image], cwd=out, check=True, timeout=15)
            for attempt in range(21):
                try:
                    image.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)


if __name__ == '__main__':
    run()
