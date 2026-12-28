"""Distinguish the PC's base-only and reference-or-base visibility checks."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    shared = 'src/fallout_shared/'
    handler = unit(shared + 'tesdatahandler.cpp')
    reference = unit(shared + 'tesobjectrefr.cpp')
    provider = (ROOT / 'tools/x64/fnv_native_tes_reference_cell.inl').read_text()
    assert handler.count('->MustBeVisibleDistant()') == 2
    assert (ROOT / 'tools/x64/fnv_native_tes_cell.inl').read_text().count('ref->GetVisibleDistant()') == 2
    code = r'''
#include <cassert>
struct TESBoundObject { unsigned prefix[2]; unsigned iFormFlags; };
struct TESObjectREFR {
    unsigned iFormFlags;
    TESBoundObject* base;
    unsigned reads;
    TESBoundObject* GetObjectReference() { ++reads; return base; }
    bool GetVisibleDistant();
    bool MustBeVisibleDistant();
};
'''
    code += function(reference, 'bool __fastcall TESForm_GetMustBeVisibleDistant(unsigned int* pThis)')
    code += function(handler, 'bool TESObjectREFR::MustBeVisibleDistant()')
    code += function(provider, 'bool TESObjectREFR::GetVisibleDistant()')
    code += r'''
int main() {
    for (unsigned mask = 0; mask != 8; ++mask) {
        bool own = mask & 1, hasBase = mask & 2, distant = mask & 4;
        TESBoundObject obj{{0x8000u, 0x8000u}, distant ? 0x8000u : 0xffff7fffu};
        TESObjectREFR ref{own ? 0x8000u : 0xffff7fffu, hasBase ? &obj : nullptr, 0};
        assert(ref.MustBeVisibleDistant() == (hasBase && distant));
        assert(ref.reads == (hasBase ? 2u : 1u));
        ref.reads = 0;
        assert(ref.GetVisibleDistant() == (own || (hasBase && distant)));
        assert(ref.reads == (own ? 0u : 1u));
    }
}
'''
    with TemporaryDirectory(prefix='distant-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            str(cpp), '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'all eight distant flag/base combinations passed')


if __name__ == '__main__':
    run()
