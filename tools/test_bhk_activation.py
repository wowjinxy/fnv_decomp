#!/usr/bin/env python3
"""Exercise PC 00C6A270 on Win32 up to the collision walker boundary."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


UNIT = 'src/staging/blk_00c60000_o2.cpp'


def fixture():
    return '\n'.join((
        section(UNIT, 'struct CollisionObjectCountContext', 'typedef void (*CollisionObjectCountCallback)', end=';'),
        section(UNIT, 'void __cdecl bhkWorld_DoObjectRec(NiAVObject*', end=')') + ';',
        section(UNIT, 'void* __cdecl GetExtraDataChecked(NiAVObject*', end=';'),
        section(UNIT, 'extern "C" CollisionObjectCountCallback DAT_011afeb8;', end=';'),
        section(UNIT, 'bool __cdecl bhkWorld_Activate(NiAVObject*'),
    ))


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'bhk_activation_smoke.cpp'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='fnv-bhk-activation-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TMP=folder, TEMP=folder)
        prepare_headers(out, runtime, source.name)
        (out / 'bhk_activation_body.inl').write_text(fixture(), encoding='latin1')
        for opt in ('Od', 'O2'):
            image = out / ('bhk_activation_' + opt + '.exe')
            print(f'Win32 bhkWorld activation /{opt}', flush=True)
            subprocess.run([
                cl, '/nologo', '/MT', '/' + opt, '/EHsc', '/std:c++17', '/UNDEBUG',
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                str(source), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 activation test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)


if __name__ == '__main__':
    run()
