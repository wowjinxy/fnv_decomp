"""Check the inherited PC 00401170 getters against the native Win32 form layout."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_aabb_index import function
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='form-type-') as folder:
        out = Path(folder)
        source = 'src/fallout_shared/tesform.cpp'
        prepare_selected_tree(ROOT, out, [source], 'x86')
        form = (out / source).read_text(encoding='latin1')
        native = (out / 'include/fnv_native_tes_form_types.inl').read_text(encoding='latin1')
        # Keep the real getter definitions separate so the probe must link to TESForm.
        owner = out / 'getters.cpp'
        owner.write_text('\n'.join([
            '#include "ENUM_FORM_ID.h"',
            '#include "TESForm.h"',
            function(form, 'ENUM_FORM_ID TESForm::GetFormType() const'),
            function(form, 'bool TESForm::GetDisabled() const'),
            next(line for line in native.splitlines() if line.startswith('int TESForm::GetFormType()')),
        ]), encoding='latin1')
        exe = out / 'forms.exe'
        for optimize in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', optimize,
                            '/I' + str(out / 'include'), str(owner), str(ROOT / 'tools/x64/form_type_smoke.cpp'),
                            '/Fe' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 form type test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            release_image(exe)
            print(f'Win32 {optimize}: inherited mutable/const form type reads, all 256 bytes, no writes')


if __name__ == '__main__':
    run()
