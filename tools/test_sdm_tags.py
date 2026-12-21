"""Check the Win32 SDM lifetimes of the BBX, PAP and BSW extra-data tags."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

BOUND = 'src/staging/blk_00c40000_od_ehs_ob1_noehsc_variant.cpp'
BOUND_END = 'src/staging/blk_00c40000_od_ob1_variant.cpp'
ARRAYS = 'src/staging/blk_00c60000_od_ob1_variant.cpp'
ARRAYS_END = 'src/staging/blk_00c60000_od.cpp'
INCLUDES = '#include "BSExtraDataTags.h"\n#include "NiFixedString.h"\n'


def bodies(out):
    # Keep each tag owner separate from the borrowed accessor and cleanup calls.
    units = {
        'bound.cpp': (section(BOUND, 'NiFixedString* BSExtraDataTags::bound =', end=';'),
                      section(BOUND, 'void __cdecl BSBound_InitSDM()')),
        'arrays.cpp': (section(ARRAYS, 'NiFixedString* BSExtraDataTags::bsw =', end=';'),
                       section(ARRAYS, 'NiFixedString* BSExtraDataTags::arrayPoint =', end=';'),
                       section(ARRAYS, 'void __cdecl BSWArray_InitSDM()'),
                       section(ARRAYS, 'void PArrayPoint_InitSDM()')),
        'cleanup.cpp': (section(BOUND_END, 'void Object_UpdateFields_00c552a0()'),
                        section(ARRAYS_END, 'void Object_UpdateFields_00c61760()'),
                        section(ARRAYS_END, 'void __cdecl Runtime_ReleaseReference_00c61990()')),
        'access.cpp': (section('src/fallout_shared/tesobject.cpp', 'const NiFixedString* __cdecl BSBound_Tag()'),),
    }
    for name, parts in units.items():
        (out / name).write_text(INCLUDES + '\n'.join(parts), encoding='latin1')
    return list(units)


PROBE = INCLUDES + r'''
#include <cassert>
#include <cstring>
#include "fnv_native_allocator.h"
#include "fnv_native_string_table.inl"

int main() {
    using namespace BSExtraDataTags;
    assert(FnvMemory::Initialize());
    NiGlobalStringTable__SDMInit();
    assert(!BSBound_Tag() && !bound && !arrayPoint && !bsw);
    NiFixedString** slots[] = {&bound, &arrayPoint, &bsw};
    const char* names[] = {"BBX", "PAP", "BSW"};
    void (*init[])() = {BSBound_InitSDM, PArrayPoint_InitSDM, BSWArray_InitSDM};
    void (*kill[])() = {Object_UpdateFields_00c552a0, Runtime_ReleaseReference_00c61990,
                        Object_UpdateFields_00c61760};
    StringHeader* records[3];
    for (int i = 0; i < 3; ++i) {
        init[i]();
        NiFixedString* tag = *slots[i];
        assert(tag && FnvMemory::Size(tag) >= sizeof(*tag));
        assert(tag->m_kHandle && !std::strcmp(tag->m_kHandle, names[i]));
        records[i] = StringRecord(tag->m_kHandle);
        assert(records[i]->refs == 1 && records[i]->length == 3);
    }
    assert(bound != bsw && bound != arrayPoint && arrayPoint != bsw);
    assert(BSBound_Tag() == bound && records[0]->refs == 1);
    {
        NiFixedString held[] = {*bound, *arrayPoint, *bsw};
        for (int cycle = 0; cycle < 2; ++cycle) {
            if (cycle)
                for (auto start : init) start();
            assert(bound && arrayPoint && bsw);
            NiFixedString* owners[] = {bound, arrayPoint, bsw};
            auto check = [&]() {
                assert(BSBound_Tag() == bound);
                for (int i = 0; i < 3; ++i) {
                    assert(*slots[i] == owners[i]);
                    assert(FnvMemory::Size(records[i]) && records[i]->refs == (owners[i] ? 2 : 1));
                    assert(!std::strcmp(held[i].m_kHandle, names[i]));
                    if (owners[i]) assert(owners[i]->m_kHandle == held[i].m_kHandle);
                }
            };
            check();
            // Reverse the order on the second pass so each tag outlives its peers once.
            for (int step = 0; step < 3; ++step) {
                const int i = cycle ? step : 2 - step;
                kill[i]();
                assert(!*slots[i] && !FnvMemory::Size(owners[i]));
                owners[i] = nullptr;
                check();
                kill[i]();
                NiGlobalStringTable_FreeUnusedStrings();
                check();
            }
        }
    }
    for (auto* entry : records) assert(entry->refs == 0);
    NiGlobalStringTable__SDMShutdown();
    for (auto* entry : records) assert(!FnvMemory::Size(entry));
}
'''


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='sdm-tags-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        probe = out / 'tags.cpp'
        probe.write_text(PROBE)
        prepare_headers(out, runtime, probe)
        units = bodies(out)
        exe = out / 'tags.exe'
        for mode in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', mode,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(probe), *units, str(runtime / 'fnv_native_allocator.cpp'),
                            str(runtime / 'fnv_native_global_new.cpp'), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 SDM tag test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=20)
            print(f'Win32 {mode}: BBX, PAP, BSW ownership, independent cleanup and reinitialization passed')


if __name__ == '__main__':
    run()
