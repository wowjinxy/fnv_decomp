"""Win32 save form wire IDs, size widths, initial-data choice and borrowed map views."""
from test_x86_actor_stop import method, source
from test_x86_form_changes import HEADERS, record_methods
from test_x86_pair_map import check
from x86_save_maps import FOLDER, SAVE


def run():
    game = source(SAVE)
    refs = source(FOLDER + 'bgssaveloadreferencesmap.cpp')
    types = source(FOLDER + 'bgssaveloadstructs.cpp')
    obj = source('src/fallout_shared/tesobjectrefr.cpp')
    assert (game + refs).count('fnv_0084e730::BGSSaveLoadInitialData_GetInitialDataType(') == 7
    assert (game + refs).count('.Payload()') == 7
    assert game.count('pChangesMap->GetChangeBuffer(') == 2
    parts = record_methods()
    parts += [
        '#include <cstring>\n#include "fnv_win32_unloaded_form.h"',
        method(source(FOLDER + 'bgssaveloadchangesmap.cpp'), 'FnvSave::Unloaded BGSSaveLoadChangesMap::GetChangeBuffer('),
        method(source(FOLDER + 'bgsloadformbuffer.cpp'), 'unsigned __fastcall BGSSaveLoadFormInfo_GetSizeType('),
        method(source(FOLDER + 'bgssaveloaddefines.cpp'), 'unsigned int GetSizeTypeSize('),
        method(source(FOLDER + 'bgsunloadedformbuffer.cpp'), 'char* FnvSave::Unloaded::Payload('),
        types[types.index('int DAT_011a2428[] ='):types.index('unsigned int DAT_011de3e0;') + len('unsigned int DAT_011de3e0;')],
        method(types, 'int __fastcall BGSSaveLoadFormInfo_GetFormType('),
        method(types, 'int FnvSave::Unloaded::Type('),
        method(types, 'void BGSSaveLoadFormInfo_InitSaveGameFormTypes('),
        method(source('src/fallout_shared/extradatalist.cpp'), 'bool FormChangeMask::ContainsAnyFlags('),
        method(obj, 'bool __cdecl TESObjectREFR_IsReferenceFormType('),
        'namespace fnv_0084e730 {',
        method(obj, 'int __cdecl BGSSaveLoadInitialData_GetInitialDataType('),
        '}',
        TEST,
    ]
    check('unloaded_form', '\n'.join(parts), HEADERS + ('tools/x64/fnv_win32_unloaded_form.h',))


TEST = r'''
int main() {
    using fnv_0084e730::BGSSaveLoadInitialData_GetInitialDataType;
    BGSSaveLoadChangesMap map;
    assert(!map.GetChangeBuffer(7).Payload());
    map.SetChangeFlags(7, 4);
    assert(!map.GetChangeBuffer(7).data);
    tracked = ::operator new(16);
    auto* bytes = static_cast<char*>(tracked);
    memset(bytes, 0x6b, 16);
    map.SetChangeBuffer(7, 8, reinterpret_cast<unsigned>(bytes));
    assert(!map.GetChangeBuffer(14).Payload()); // colliding missing key
    BGSSaveLoadFormInfo_InitSaveGameFormTypes();
    unsigned seen = 0;
    assert(DAT_011de3e0 == 55 && DAT_011de360[57] == 7 && DAT_011de360[58] == 0);
    for (int type = 0; type < 121; ++type) {
        unsigned code = DAT_011de360[type];
        if (code == 255) continue;
        assert(code < 55 && DAT_011a2428[code] == type);
        ++seen;
        for (unsigned size = 0; size < 3; ++size) {
            bytes[0] = static_cast<char>(code | (size << 6));
            auto view = map.GetChangeBuffer(7);
            assert(view.data == bytes && view.Type() == type);
            assert(view.Payload() == bytes + 2 + (1u << size));
            assert(bytes[0] == static_cast<char>(code | (size << 6)));
            for (int j = 1; j < 16; ++j) assert(bytes[j] == 0x6b);
        }
    }
    assert(seen == 55 && !releases);
    assert(map.RemoveChanges(7) && releases == 1);
    assert(!map.GetChangeBuffer(7).Payload());
    for (int i = 0; i < 121; ++i) {
        bool ref = (i >= 58 && i <= 64) || i == 105;
        for (int created = 0; created <= 1; ++created) {
            handler.created = created != 0;
            for (unsigned hi = 0; hi < 8; ++hi) {
                for (unsigned lo = 0; lo < 16; ++lo) {
                    unsigned flags = hi << 28 | lo;
                    int expected = 0;
                    if (ref) {
                        if (lo & 6) expected = 4;
                        if (lo & 8) expected = 6;
                        if (created) expected = 5;
                    } else if (i == 57 && hi >= 4) {
                        static const int cell[4] = {3, 2, 1, 1};
                        expected = cell[hi - 4];
                    }
                    assert(BGSSaveLoadInitialData_GetInitialDataType(7, i, flags) == expected);
                }
            }
        }
    }
}
'''

if __name__ == '__main__':
    run()
