"""Win32: execute actual four-float consumers with an isolated node parent."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt


def run():
    keys = 'src/staging/blk_00a20000_o2.cpp'
    quat = 'src/gamebryo2.2/corelibs/nianimation/niquaternioninterpolator.cpp'
    bodies = [
        excerpt(quat, 'NiQuaternion DAT_011f4208(', ');'),
        excerpt(quat, 'bool __fastcall IsQuaternionPose(', '\n}'),
        excerpt(keys, 'struct Obj_a28 {', 'return EqualRotationKey(*apObjA, *apObjB);\n}'),
        excerpt(keys, 'struct UHelper {', 'key1->intermediate);\n}'),
        excerpt(keys, 'struct A2BDE0BezRotKey {', 'kB.m_kOutQuat);\n}'),
        excerpt(keys, 'bool Object_ForwardCall_00a2d680(', '\n}'),
        excerpt('src/staging/blk_00bc0000_o2.cpp', 'struct FUN_00bc2d20_cls\n', 'return ok;\n}'),
        excerpt('src/gamebryo2.2/corelibs/nimain/nibspnode.cpp',
                'bool __fastcall IsEqualWithBound(', '\n}'),
    ]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-four-') as temp:
        out = Path(temp)
        (out / 'four_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + temp,
                            str(ROOT / 'tools/x64/equal_four_smoke.cpp'), '/Fe:' + str(image),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise ValueError('expected a Win32 executable')
            subprocess.run([image], cwd=out, check=True, timeout=15)
            # Windows can hold the image mapped after process exit.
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
