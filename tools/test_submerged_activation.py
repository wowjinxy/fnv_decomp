#!/usr/bin/env python3
"""Exercise the PC submerged-island dispatch and CELL filters on native Win32 records."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


def fixture():
    return '\n'.join((
        section('tools/x64/fnv_settings.cpp', 'unsigned Setting::GetUInt()', end='}'),
        section('tools/x64/fnv_native_world_grid.inl', 'GridCell* GridCellArray::Get(', end='}'),
        section('src/fallout_shared/tesform.cpp', 'ENUM_FORM_ID TESForm::GetFormType() const'),
        section('tools/x64/fnv_native_tes_reference_cell.inl',
                'TESBoundObject* TESObjectREFR::GetObjectReference() {', end='}'),
        section('src/fallout_shared/tesobjectcell.cpp', 'void TESObjectCELL::ActivateAllSubmergedReferencesIslands()'),
        section('src/fallout_shared/tes.cpp', 'void TES::TES_ActivateAllSubmergedReferencesIslands()'),
    ))


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'submerged_activation_smoke.cpp'
    with TemporaryDirectory(prefix='fnv-submerged-') as temp:
        out = Path(temp)
        env.update(TMP=temp, TEMP=temp)
        prepare_headers(out, runtime, source.name)
        (out / 'submerged_activation_bodies.inl').write_text(fixture(), encoding='latin1')
        for opt in ('Od', 'O2'):
            image = out / ('submerged_' + opt + '.exe')
            print(f'Win32 submerged activation /{opt}', flush=True)
            subprocess.run([
                cl, '/nologo', '/MT', '/' + opt, '/EHsc', '/std:c++17', '/UNDEBUG',
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + temp, '/I' + str(runtime),
                str(source), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 submerged activation test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)


if __name__ == '__main__':
    run()
