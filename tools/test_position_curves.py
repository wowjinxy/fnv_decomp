"""Test the generated Win32 position dispatch and both providers in separate units."""
import subprocess
import time
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from x64_sources import port_source


def run():
    path = 'src/staging/blk_00a20000_o2.cpp'
    code = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    lines = ['void RegisterPositionCurves() {', '    unsigned idx = 9, iVar1 = 8;']
    for slot in ('iVar1', 'idx'):
        columns = ['Interpolate', 'Derivative1', 'Derivative2', 'Curvature']
        if slot == 'idx':
            columns.append('Fill')
        for column in columns:
            prefix = f'FnvKeys::registry.functions[FnvKeys::{column}][{slot}]'
            lines.append(next(line for line in code.splitlines() if line.strip().startswith(prefix)))
    lines.append('}')
    cl, env = find_msvc('x86')
    native = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-position-') as tmp:
        out = Path(tmp)
        (out / 'position_slots.inl').write_text('\n'.join(lines), encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/W4', '/WX', '/' + opt,
                            '/I' + tmp, '/I' + str(native), str(native / 'position_curve_smoke.cpp'),
                            '/Tp' + str(native / 'fnv_position_curve.inl'),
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
