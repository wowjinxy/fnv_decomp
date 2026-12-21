"""Check Win32 form type (00401170) and flag reads (00440D80, 00440DA0, 00460340)."""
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
        # Link the probe against the production TESForm and TESObjectREFR definitions.
        owner = out / 'getters.cpp'
        owner.write_text('\n'.join([
            '#include "ENUM_FORM_ID.h"',
            '#include "TESForm.h"',
            '#include "TESObjectREFR.h"',
            section('src/fallout_shared/tesform.cpp', 'ENUM_FORM_ID TESForm::GetFormType() const'),
            section('src/fallout_shared/tesform.cpp', 'bool TESForm::GetDisabled() const'),
            section('src/fallout_shared/tesdatahandler.cpp', 'bool TESForm::IsAltered() const'),
            section('src/fallout/ai/actor.cpp', 'bool ::TESForm::IsDeleted()'),
            section('tools/x64/fnv_native_tes_form_types.inl', 'bool TESForm::IsDeleted() const', end='}'),
            section('tools/x64/fnv_native_tes_reference_cell.inl', 'bool TESObjectREFR::IsDeleted()', end='}'),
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
            print(f'Win32 {optimize}: mutable/const forms, 256 types, independent altered/deleted/disabled flags, no writes')


if __name__ == '__main__':
    run()
