#!/usr/bin/env python3
"""Exercise the Win32 VATS constructor, command ownership, reset and CRT shutdown."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, section


VATS = 'src/fallout/ai/combat/vats.cpp'
LISTS = 'src/bscore/bssimplelist.cpp'


def fixture():
    return '\n'.join((
        section(LISTS, 'template <class T> BSSimpleList<T>::BSSimpleList() :',
                'template <class T> void BSSimpleList<T>::RemoveHead()'),
        section(VATS, 'struct CameraShotExtra : BGSCameraShot', end='\n};'),
        section(VATS, 'struct FUN_00498910_shell', end='\n};'),
        section(VATS, 'int xiShotIndex;', 'PlayerCharacter* DAT_011f21f0;', end=';'),
        section('src/fallout/ai/combat/hitdata.cpp', 'VATSCommand::~VATSCommand()'),
        section(VATS, 'void VATS::ProcessVATSCommands()'),
        section(VATS, 'void VATS::ResetCameraShot()'),
        section(VATS, 'VATS::VATS()'),
        section(VATS, 'VATS::~VATS()'),
        section('src/generated/global_object_initializers.cpp', 'VATS g_011f2250;', end=';'),
    ))


def run():
    cl, env = find_msvc('x86')
    support = ROOT / 'tools/x64'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='int309-vats-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        for name in ('VATS.h', 'VATSCommand.h', 'BSSimpleList.h', 'NiPointer.h', 'NiRefObject.h',
                     'NiMemObject.h', 'NiFixedString.h', 'NiGlobalStringTable.h'):
            (out / name).write_text(native('include/' + name), encoding='latin1')
        (out / 'vats_lifecycle.inl').write_text(fixture(), encoding='latin1')
        for opt in ('Od', 'O2'):
            image = out / f'vats-{opt}.exe'
            subprocess.run([
                cl, '/nologo', '/std:c++17', '/MT', '/EHsc', '/Zc:sizedDealloc-', '/' + opt,
                '/I' + folder, '/I' + str(ROOT / 'include'), '/I' + str(support),
                str(support / 'vats_lifecycle_smoke.cpp'), str(support / 'fnv_native_allocator.cpp'),
                str(support / 'fnv_native_global_new.cpp'), '/Fe:' + str(image),
                '/link', '/MACHINE:X86', '/INCREMENTAL:NO',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 VATS lifecycle test')
            subprocess.run([image], cwd=out, env=env, timeout=15, check=True)
            print(f'Win32 /{opt}: VATS placement, command cleanup, camera reset and CRT shutdown passed')


if __name__ == '__main__':
    run()
