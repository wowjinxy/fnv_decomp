"""Win32: execute actual four-float consumers with an isolated node parent."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt
from x64_sources import port_source


def run():
    keys = 'src/staging/blk_00a20000_o2.cpp'
    quat = 'src/gamebryo2.2/corelibs/nianimation/niquaternioninterpolator.cpp'
    registry = 'src/generated/crt_callback_status_o2_variant.cpp'
    source = port_source((ROOT / registry).read_text(encoding='latin1'), registry, 'x86')
    slots = [s for s in source.splitlines() if 'registry.functions[FnvKeys::Equal]' in s]
    if len(slots) != 9:
        raise ValueError('review changed rotation, color or Boolean key registrations')
    bodies = [
        excerpt(keys, 'int __cdecl AreFloatsEqual(const float* pfA,', '\n}'),
        excerpt(keys, 'bool NiBoolKey_Equal(const BoolKeyA291*', '\n}'),
        excerpt(keys, 'bool __cdecl NiBoolKey_Equal_ForwardCall_00a2cc30(', '\n}'),
        excerpt(keys, 'bool AreRecordsEqual(FloatRecord_b5532*', '\n}'),
        excerpt(keys, 'namespace fnv_00a2d1d0 {', '}  // namespace fnv_00a2d1d0'),
        excerpt(keys, 'struct A2C550Key {', 'kA.m_fData7 == kB.m_fData7;\n}'),
        excerpt('src/gamebryo2.2/corelibs/nianimation/nifloatkey.cpp',
                'struct FloatKeyPrefixView\n', 'pKey0Floats->_0c == pKey1Floats->_0c;\n}'),
        excerpt('src/gamebryo2.2/corelibs/nianimation/niposkey.cpp',
                'bool AreDataEqual(const A27760Data*', 'return pkA->m_kValue == pkB->m_kValue;\n}'),
        excerpt(keys, 'bool __cdecl EqualBezierPosition(', '\n}'),
        excerpt(keys, 'bool __cdecl EqualTCBPosition(', '\n}'),
        'void RegisterPositionComparisons() {\n    int idx = 9, iVar1 = 8;\n' +
        excerpt(keys, 'FnvKeys::registry.functions[FnvKeys::Equal][idx] =', ';') + '\n' +
        excerpt(keys, 'FnvKeys::registry.functions[FnvKeys::Equal][iVar1] =', ';') + '\n}',
        excerpt(keys, 'bool __cdecl Object_AreDataEqual_Thunk(', '\n}'),
        excerpt('src/gamebryo2.2/corelibs/niconsolerenderer/niconsoledirect3dtexture.cpp',
                'bool __cdecl CompareHelpers(', '\n}'),
        excerpt(keys, 'bool __cdecl Object_CompareHelpers_Thunk(', '\n}'),
        'void RegisterComparisons() {\n' + '\n'.join(slots) + '\n}',
        excerpt(quat, 'NiQuaternion DAT_011f4208(', ');'),
        excerpt(quat, 'bool __fastcall IsQuaternionPose(', '\n}'),
        excerpt(keys, 'static bool EqualRotationKey(', 'return EqualRotationKey(*apObjA, *apObjB);\n}'),
        excerpt(keys, 'bool NiBezRotKey_Equal(', 'key1->intermediate);\n}'),
        excerpt(keys, 'bool BezRotKeyEqual(', 'kB.controls[1]);\n}'),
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
