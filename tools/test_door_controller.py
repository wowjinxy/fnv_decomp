"""Check the PC automatic-door distance update using the production controller body."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


def run():
    cl, env = find_msvc('x86')
    engine = 'src/gamebryo2.2/corelibs/nimain/'
    bodies = [
        section(engine + 'nirenderer.cpp', 'inline NiPoint3 NiPoint3::operator-('),
        section(engine + 'console/nipoint3.inl', 'float NiPoint3::ComputeMagnitude() const'),
        section('src/fallout/ai/bsplayerdistancecheckcontroller.cpp',
                'void BSPlayerDistanceCheckController::Update(NiUpdateData&)'),
        section('src/staging/blk_00500000_od.cpp', 'void PlayerCharacter::SetDoorActivationReference('),
    ]
    with TemporaryDirectory(prefix='door-controller-') as folder:
        out = Path(folder)
        (out / 'door_controller_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        exe = out / 'door_controller.exe'
        for opt in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/FIintrin.h', opt,
                            '/I' + str(out), '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/door_controller_smoke.cpp'), '/Fe' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 controller test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: door distance, target checks, callback and player write passed')


if __name__ == '__main__':
    run()
