"""Win32 light and value records: secondary entries and legacy serialization."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='light-record-') as folder:
        temp = Path(folder)
        tree = temp / 'sources'
        paths = ['src/fallout_shared/teslight_o2_variant.cpp', 'src/fallout_shared/tesvalueform.cpp']
        prepare_selected_tree(ROOT, tree, paths, 'x86')
        light = unit('src/fallout_shared/teslight.cpp')
        form = unit('src/fallout_shared/tesform.cpp')
        value = unit('src/fallout_shared/tesvalueform_od_variant.cpp')
        source = r'''
#include <cassert>
#include <cstring>
#include <type_traits>
#include "fnv_win32_light_entries.h"
#include "fnv_win32_value_entries.h"
#include "fnv_win32_form_flags.h"
static unsigned char* expected;
static unsigned record[3], pos;
static bool reference;
static void put(void* data, unsigned n) {
    assert(pos < 3 && (n == 4 || (n == 1 && data == expected + 0xc1)));
    record[pos] = 0;
    memcpy(&record[pos++], data, n);
}
static void get(void* data, unsigned n) {
    assert(pos < 3 && (n == 4 || (n == 1 && data == expected + 0xc1)));
    memcpy(data, &record[pos++], n);
}
void TESForm::SaveGameDataOLD(void* p, unsigned n) {
    assert((void*)this == expected);
    put(p, n);
}
void TESForm::LoadGameDataOLD(void* p, unsigned n) {
    assert((void*)this == expected);
    get(p, n);
}
void* LightRecordAccess::DestroyIfFlagged(unsigned flags) {
    assert((void*)this == expected && flags == 0x12345678);
    return this;
}
'''
        source += function(form, 'unsigned short __thiscall FUN_00484bf0_shell::GetFlaggedDataSize')
        source += function(form, 'void TESForm::SaveGameLegacy(')
        # The fixture owns bytes, not a polymorphic object. Exercise both RTTI results.
        source += function(form, 'void TESForm::LoadGameLegacy(').replace(
            'dynamic_cast<TESObjectREFR*>(this) != nullptr', 'reference')
        source += function(value, 'unsigned short TESValueForm::GetFlaggedDataSize')
        source += function(value, 'void TESValueForm::SaveGame_0048e9e0').replace(
            '::g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(', 'put(')
        source += function(value, 'void TESValueForm::LoadGame_0048ea10').replace(
            '::g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(', 'get(')
        source += function(light, 'unsigned short __thiscall LightRecordAccess::GetSize')
        source += function(light, 'void LightRecordAccess::MarkChanged')
        source += function(light, 'void LightRecordAccess::MarkUnchanged')
        source += r'''
template<class Entry, unsigned Offset> void check() {
    constexpr bool book = std::is_same_v<Entry, BookValueEntry>;
    constexpr bool baseOnly = std::is_same_v<Entry, FormOnlyEntry78>;
    alignas(16) unsigned char obj[512], want[512];
    expected = obj;
    auto* entry = reinterpret_cast<Entry*>(obj + Offset);
    if constexpr (std::is_same_v<Entry, LightValueEntry>)
        assert(reinterpret_cast<LightModelEntry*>(obj + 0x3c)->Destroy(0x12345678) == obj);
    for (unsigned i = 0; i < 16; ++i) {
        reference = (i & 4) != 0;
        const unsigned flags = 0x80000000 | (i & 3) | ((i & 8) << 2);
        const bool hasValue = !baseOnly && (flags & 2);
        const bool hasBookByte = book && (flags & 0x20);
        const unsigned saved = 0xa53fc184, value = 0x13579bdf, initial = ~saved;
        memset(obj, 0xcc, sizeof obj);
        memcpy(obj + 8, &saved, 4);
        memcpy(obj + Offset + 4, &value, 4);
        obj[0xc1] = 0x7b;
        const unsigned count = (flags & 1) + hasValue + hasBookByte;
        if constexpr (!book) assert(entry->SaveSize(flags) == 4 * count);
        pos = 0;
        entry->Save(flags);
        assert(pos == count);
        if (flags & 1) assert(record[0] == saved);
        if (hasValue) assert(record[flags & 1] == value);
        if (hasBookByte) assert(record[count - 1] == 0x7b);
        memset(obj, 0x53, sizeof obj);
        memcpy(obj + 8, &initial, 4);
        memcpy(want, obj, sizeof obj);
        if (flags & 1) {
            const unsigned merged = initial ^ (reference ? 0x00912860u : 0x40000c20u);
            memcpy(want + 8, &merged, 4);
        }
        if (hasValue) memcpy(want + Offset + 4, &value, 4);
        if (hasBookByte) want[0xc1] = 0x7b;
        pos = 0;
        entry->Load(flags, ~flags);
        assert(pos == count && !memcmp(obj, want, sizeof obj));
    }
}
int main() {
    check<LightValueEntry, 0x8c>();
    check<MiscValueEntry, 0x74>();
    check<AmmoValueEntry, 0x78>();
    check<ArmorValueEntry, 0x58>();
    check<BookValueEntry, 0x84>();
    check<ItemModValueEntry, 0x7c>();
    check<WeaponValueEntry, 0x84>();
    check<FormOnlyEntry78, 0x78>();
}
'''
        cpp = temp / 'check.cpp'
        cpp.write_text(source, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/' + mode,
                            '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                            str(cpp), *(str(tree / path) for path in paths),
                            '/Fe:' + str(exe), '/link', '/OPT:REF', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'light and value save, load, masks and receiver adjustments passed')


if __name__ == '__main__':
    run()
