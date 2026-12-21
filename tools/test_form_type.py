"""Check inherited PC 00401170 and 00440DA0 getters against the native Win32 form layout."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    probe = runtime / 'form_type_smoke.cpp'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='form-type-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, probe.name)
        # Keep the real getter definitions separate so the probe must link to TESForm.
        owner = out / 'getters.cpp'
        owner.write_text('\n'.join([
            '#include "ENUM_FORM_ID.h"',
            '#include "TESForm.h"',
            section('src/fallout_shared/tesform.cpp', 'ENUM_FORM_ID TESForm::GetFormType() const'),
            section('src/fallout_shared/tesform.cpp', 'bool TESForm::GetDisabled() const'),
            section('tools/x64/fnv_native_tes_form_types.inl', 'int TESForm::GetFormType()', end='}'),
        ]), encoding='latin1')
        exe = out / 'forms.exe'
        for optimize in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', optimize,
                            '/I' + folder, '/I' + str(runtime), str(owner), str(probe),
                            '/Fe' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 form type test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {optimize}: mutable/const form reads, all 256 types, 0x800 isolated from all other bits, no writes')


if __name__ == '__main__':
    run()
