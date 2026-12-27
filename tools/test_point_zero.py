"""Win32 raw zero-vector copies and sphere record initialization, no virtual calls."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt


def run():
    point = 'src/gamebryo2.2/corelibs/nimain/nipoint3.cpp'
    sphere = 'src/gamebryo2.2/corelibs/nicollision/nispherebv.cpp'
    source = excerpt(point, 'const NiPoint3 NiPoint3::ZERO', ';') + '\n'
    source += excerpt(sphere, 'NiSphereBV* __fastcall InitSphereFromParams(', '\n}')
    source += '\n' + excerpt('src/fallout_shared/tesobjectrefr.cpp',
                             'NiPoint3 const& Fn568fa0::TESObjectREFR_GetLinkedDoorTeleportPosition()', '\n}')
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-zero-') as temp:
        out = Path(temp)
        (out / 'point_zero_bodies.inl').write_text(source, encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = out / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + temp,
                            str(ROOT / 'tools/x64/point_zero_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise ValueError('expected a Win32 test executable')
            subprocess.run([exe], cwd=out, timeout=15, check=True)
            # Windows can briefly retain a mapping after the process exits.
            for attempt in range(21):
                try:
                    exe.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)


if __name__ == '__main__':
    run()
