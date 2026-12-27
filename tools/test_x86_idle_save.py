"""Exercise the real idle writer with a recording chunk sink, outside the game."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree


def run():
    collection = source('src/fallout_shared/bgsidlecollection.cpp')
    endian = source('src/fallout_shared/tesdescription.cpp')
    form = source('src/fallout_shared/tesform.cpp')
    ids = (ROOT / 'tools/x64/fnv_native_tes_form_types.inl').read_text()
    code = r'''
#include <cassert>
#include <malloc.h>
#include <cstring>
#include <cstdlib>
#include "fnv_chunk_array.h"
#include "fnv_save_endian.h"
#include "fnv_idle_save.h"
#include "TESIdleForm.h"
#include "BGSIdleMarker.h"
static int stage;
static unsigned expected;
void __cdecl TESForm_AddChunk_3(unsigned tag, unsigned char value) {
    if (!stage) assert(tag == 0x464c4449 && value == 0xa1);
    else assert(stage == 1 && tag == 0x434c4449 && value == expected);
    ++stage;
}
void __cdecl _FUN_00485910(unsigned tag, float value) {
    assert(stage == 2 && tag == 0x544c4449 && value == 0.75f);
    ++stage;
}
static bool swapBytes;
static unsigned swaps, allocations;
static const void* original;
void* FormHeap_Allocate(unsigned size) { ++allocations; return malloc(size); }
void FormHeapFreeAndLog_00401030(void* p) { --allocations; free(p); }
void* FUN_00401460(void* dst, void* src, unsigned size) {
    original = src;
    return memcpy(dst, src, size);
}
void BSEndian_00401080(void* slot, bool flag) {
    assert(!flag);
    ++swaps;
    auto* word = static_cast<unsigned*>(slot);
    *word = _byteswap_ulong(*word);
}
void AppendChunk(unsigned tag, const void* data, unsigned bytes) {
    assert(stage == 3 && tag == 0x414c4449 && bytes == expected * 4);
    assert(allocations == unsigned(swapBytes));
    if (swapBytes) assert(original != data);
    for (unsigned i = 0; i < expected; ++i) {
        unsigned value = i % 2 ? 0 : 0x81234567;
        if (swapBytes) assert(static_cast<const unsigned*>(original)[i] == value);
        unsigned actual;
        memcpy(&actual, static_cast<const char*>(data) + 4*i, 4);
        assert(actual == (swapBytes && value ? 0x67452381u : value));
    }
    ++stage;
}
''' + next(line for line in ids.splitlines() if line.startswith('unsigned TESForm::GetFormID() {')) + '\n'
    code += next(line for line in endian.splitlines() if line.startswith('unsigned char DAT_011c54ba =')) + '\n'
    code += method(endian, 'unsigned char TESForm_QEndianSwapOnSave()') + '\n'
    code += form[form.index('struct BoolBox\n'):form.index('namespace fnv_0069da40 {', form.index('struct BoolBox\n'))]
    code += method(form, 'void __cdecl TESForm_AddChunkArray_00485710(') + '\n'
    code += method(collection, 'void __fastcall BGSIdleCollection_Save(') + r'''
int main()
{
    alignas(16) unsigned char package[sizeof(TESPackage)]{}, marker[sizeof(BGSIdleMarker)]{};
    alignas(16) unsigned char form[sizeof(TESIdleForm)]{};
    auto* owner = reinterpret_cast<TESPackage*>(package);
    auto* item = reinterpret_cast<TESIdleForm*>(form);
    auto* self = static_cast<BGSIdleCollection*>(reinterpret_cast<BGSIdleMarker*>(marker));
    assert(reinterpret_cast<unsigned char*>(self) == marker + 0x30);
    assert(!FnvIdle::Collection(owner));
    assert(!TESForm_QEndianSwapOnSave());
    for (unsigned n = 0; n <= 255; ++n) {
        DAT_011c54ba = static_cast<unsigned char>(n);
        assert(TESForm_QEndianSwapOnSave() == n);
    }
    DAT_011c54ba = 0;
    owner->pIdleCollection = reinterpret_cast<unsigned long>(self);
    assert(FnvIdle::Collection(owner) == self);
    BGSIdleCollection_Save(self);
    assert(!stage);
    item->iFormID = 0x81234567;
    TESIdleForm* items[255]{};
    for (unsigned i = 0; i < 255; i += 2) items[i] = item;
    self->pIdleArray = items;
    self->cIdleFlags = 0xa1;
    self->fTimerCheckForIdle = 0.75f;
    for (expected = 1; expected <= 255; ++expected) {
        self->cIdleCount = static_cast<unsigned char>(expected);
        for (int mode = 0; mode < 2; ++mode) {
            swapBytes = mode != 0;
            DAT_011c54ba = static_cast<unsigned char>(mode);
            swaps = stage = 0;
            BGSIdleCollection_Save(FnvIdle::Collection(owner));
            assert(stage == 4 && self->pIdleArray == items);
            assert(!allocations && swaps == (swapBytes ? expected : 0));
        }
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-idle-') as tmp:
        out = Path(tmp)
        generated = out / 'generated'
        prepare_selected_tree(ROOT, generated, [], 'x86')
        inc = generated / 'include'
        cpp = out / 'idle.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(inc), '/FI' + str(inc / 'fnv_x64.h'), str(cpp),
                            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 idle test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: idle offsets, 0-255 records, order, nulls and form IDs passed')


if __name__ == '__main__':
    run()
