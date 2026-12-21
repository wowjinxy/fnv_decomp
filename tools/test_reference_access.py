"""Exercise the Win32 007AF430 base pointer and 005D43C0 embedded extra list."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

UNIT = 'tools/x64/fnv_native_tes_reference_cell.inl'


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    probe = Path(__file__).resolve().parent / 'x64/reference_access_smoke.cpp'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='reference-access-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, str(probe))
        # Keep the production methods in their own translation unit.
        owner = out / 'tesobjectrefr.cpp'
        owner.write_text('\n'.join((
            '#include "TESObjectREFR.h"',
            section(UNIT, 'TESBoundObject* TESObjectREFR::GetObjectReference() const', end='}'),
            section(UNIT, 'TESBoundObject* TESObjectREFR::GetObjectReference() {', end='}'),
            section(UNIT, 'TESBoundObject* TESObjectREFR::BGSSaveFormBuffer_GetForm()', end='}'),
            section(UNIT, 'ExtraDataList* TESObjectREFR::BSFile_GetDevice()', end='}'),
            section(UNIT, 'const ExtraDataList* TESObjectREFR::GetExtra() const', end='}'),
            section(UNIT, 'ExtraDataList* TESObjectREFR::GetExtraData()', end='}'),
        )), encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = out / ('reference_access_' + opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', '/' + opt,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(owner), str(probe), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 reference access test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 /{opt}: REFR, Actor and PlayerCharacter base +0x20, extra list +0x44, no writes')


if __name__ == '__main__':
    run()
