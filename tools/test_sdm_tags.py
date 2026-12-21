"""Check Win32 BSMain SDM call order and the lifetimes of all seven extra-data tags."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

MAIN = 'src/staging/blk_00c40000_od.cpp'
BOUND = 'src/staging/blk_00c40000_od_ehs_ob1_noehsc_variant.cpp'
MISC = 'src/staging/blk_00c40000_od_ob1_variant.cpp'
ARRAYS = 'src/staging/blk_00c60000_od_ob1_variant.cpp'
ARRAYS_END = 'src/staging/blk_00c60000_od.cpp'
FURNITURE = 'src/gamebryo2.2/corelibs/nimain/niintegersextradata_ob1_variant.cpp'
INCLUDES = '#include "BSExtraDataTags.h"\n#include "NiFixedString.h"\n'

# BSMain initializes and releases the tags in the same order.
TAGS = (
    ('attachPoints', 'BSAttachPoints_InitSDM', 'Runtime_ReleaseStorage_00c655d0', ARRAYS, ARRAYS),
    ('bound', 'BSBound_InitSDM', 'Object_UpdateFields_00c552a0', BOUND, MISC),
    ('furnitureMarker', 'BSFurnitureMarker_InitSDM', 'Object_UpdateFields_00c54760', FURNITURE, FURNITURE),
    ('arrayPoint', 'PArrayPoint_InitSDM', 'Runtime_ReleaseReference_00c61990', ARRAYS, ARRAYS_END),
    ('textureData', 'BSTextureData_InitSDM', 'Object_UpdateFields_00c5f2e0', MISC, MISC),
    ('bsw', 'BSWArray_InitSDM', 'Object_UpdateFields_00c61760', ARRAYS, ARRAYS_END),
    ('xFlags', 'BSXFlags_InitSDM', 'Object_UpdateFields_00c435a0', MISC, MISC),
)


def bodies(out):
    units = {}
    for slot, start, stop, owner, cleanup in TAGS:
        start_prefix = 'void ' if slot == 'arrayPoint' else 'void __cdecl '
        stop_prefix = 'void ' if slot in ('bound', 'bsw') else 'void __cdecl '
        units.setdefault(Path(owner).name, []).extend((
            section(owner, f'NiFixedString* BSExtraDataTags::{slot} =', end=';'),
            section(owner, start_prefix + start + '()\n{')))
        units.setdefault(Path(cleanup).name, []).append(section(cleanup, stop_prefix + stop + '()\n{'))
    units['access.cpp'] = [section('src/fallout_shared/tesobject.cpp', 'const NiFixedString* __cdecl BSBound_Tag()')]
    # Observe only BSMain's calls, forwarding every one to the real routine in its own TU.
    calls = [row[column] for column in (1, 2) for row in TAGS]
    units['manager.cpp'] = [
        'void RecordCall(int index, bool initialized);',
        *(f'#define {name}() (RecordCall({i}, s_tagsInitialized), ::{name}())' for i, name in enumerate(calls)),
        section(MAIN, 'static bool s_tagsInitialized =', end=';'),
        section(MAIN, 'void __cdecl BSMain_InitSDM()'),
        section(MAIN, 'void __cdecl Object_UpdateFields_00c5d520()'),
    ]
    for name, parts in units.items():
        (out / name).write_text(INCLUDES + '\n'.join(parts), encoding='latin1')
    return list(units)


PROBE = INCLUDES + r'''
#include <cassert>
#include <cstring>
#include "fnv_native_allocator.h"
#include "fnv_native_string_table.inl"

constexpr int count = 7;
static int nextCall;
void RecordCall(int index, bool initialized) {
    assert(index == nextCall && initialized == (index >= count));
    ++nextCall;
}

int main() {
    using namespace BSExtraDataTags;
    assert(FnvMemory::Initialize());
    NiGlobalStringTable__SDMInit();
    NiFixedString** slots[] = {&attachPoints, &bound, &furnitureMarker, &arrayPoint, &textureData, &bsw, &xFlags};
    const char* names[] = {"ATP", "BBX", "FRN", "PAP", "TXD", "BSW", "BSX"};
    void (*kill[])() = {Runtime_ReleaseStorage_00c655d0, Object_UpdateFields_00c552a0,
                        Object_UpdateFields_00c54760, Runtime_ReleaseReference_00c61990,
                        Object_UpdateFields_00c5f2e0, Object_UpdateFields_00c61760, Object_UpdateFields_00c435a0};
    StringHeader* records[count];
    assert(!BSBound_Tag());
    for (auto slot : slots) assert(!*slot);
    Object_UpdateFields_00c5d520();
    assert(nextCall == 0);
    BSMain_InitSDM();
    assert(nextCall == count);
    for (int i = 0; i < count; ++i) {
        NiFixedString* tag = *slots[i];
        assert(tag && FnvMemory::Size(tag) >= sizeof(*tag));
        assert(tag->m_kHandle && !std::strcmp(tag->m_kHandle, names[i]));
        records[i] = StringRecord(tag->m_kHandle);
        assert(records[i]->refs == 1 && records[i]->length == 3);
        for (int j = 0; j < i; ++j) assert(tag != *slots[j] && records[i] != records[j]);
    }
    assert(BSBound_Tag() == bound && records[1]->refs == 1);
    {
        NiFixedString held[] = {*attachPoints, *bound, *furnitureMarker, *arrayPoint, *textureData, *bsw, *xFlags};
        NiFixedString* owners[count];
        auto check = [&]() {
            assert(BSBound_Tag() == bound);
            for (int i = 0; i < count; ++i) {
                assert(*slots[i] == owners[i]);
                assert(FnvMemory::Size(records[i]) && records[i]->refs == (owners[i] ? 2 : 1));
                assert(!std::strcmp(held[i].m_kHandle, names[i]));
                if (owners[i]) assert(owners[i]->m_kHandle == held[i].m_kHandle);
            }
        };
        for (int cycle = 0; cycle < 3; ++cycle) {
            if (cycle) {
                nextCall = 0;
                BSMain_InitSDM();
            }
            for (int i = 0; i < count; ++i) {
                owners[i] = *slots[i];
                assert(owners[i] && FnvMemory::Size(owners[i]) >= sizeof(NiFixedString));
            }
            assert(nextCall == count);
            check();
            BSMain_InitSDM();
            assert(nextCall == count);
            check();

            // First run the complete pair. Then release tags individually in both orders.
            if (cycle) {
                for (int step = 0; step < count; ++step) {
                    const int i = cycle == 1 ? step : count - 1 - step;
                    kill[i]();
                    assert(!*slots[i] && !FnvMemory::Size(owners[i]));
                    owners[i] = nullptr;
                    check();
                    kill[i]();
                    NiGlobalStringTable_FreeUnusedStrings();
                    check();
                }
            }
            Object_UpdateFields_00c5d520();
            assert(nextCall == 2 * count);
            for (auto& owner : owners) {
                if (owner) assert(!FnvMemory::Size(owner));
                owner = nullptr;
            }
            check();
            Object_UpdateFields_00c5d520();
            assert(nextCall == 2 * count);
            NiGlobalStringTable_FreeUnusedStrings();
            check();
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
            print(f'Win32 {mode}: all seven BSMain SDM tags, call order, guards and ownership passed')


if __name__ == '__main__':
    run()
