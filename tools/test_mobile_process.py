"""Check the four PC 008D8520 process readers against native Win32 objects."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

UNIT = 'src/fallout/ai/mobileobject.cpp'


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    probe = runtime / 'mobile_process_smoke.cpp'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='mobile-process-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, probe.name)
        # A separate translation unit keeps the probe dependent on the production symbols.
        owner = out / 'mobileobject.cpp'
        owner.write_text('\n'.join((
            '#include <cstddef>',
            '#include "PlayerCharacter.h"',
            section(UNIT, 'BaseProcess* MobileObject::GetCurrentAIProcess() const'),
            section(UNIT, 'BaseProcess* MobileObject::GetCurrentProcess() const', end='}'),
            section(UNIT, 'BaseProcess* MobileObject::FUN_008d8520() const', end='}'),
            section(UNIT, 'BaseProcess* Actor::GetProcess() const', end='}'),
        )), encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = out / ('mobile_process_' + opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', '/' + opt,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(owner), str(probe),
                            '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 mobile process test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 /{opt}: borrowed process at +0x68, mutable/const, pointer replacement and null, no writes')


if __name__ == '__main__':
    run()
