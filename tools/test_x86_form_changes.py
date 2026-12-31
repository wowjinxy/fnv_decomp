"""Win32 change-mask reduction and record/buffer ownership."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_save_maps import FIXTURE as MAP
from x86_save_maps import FOLDER, SAVE


def record_methods():
    game = source(SAVE)
    assert game.count('FormChangeMask::HasFormChanged(') == 3
    assert 'key->changes.TestFormChangeFlags(current)' in game
    flags = source(FOLDER + 'bgschangeflags.cpp')
    records = source(FOLDER + 'bgssaveloadchangesmap.cpp')
    ref = source('src/fallout_shared/tesobjectrefr.cpp')
    storage = source('include/NiTMapStorage.inl')
    parts = [MAP.replace('struct FormChangeRecord { int tag; };', ''), FIXTURE]
    parts += ['template <class A, class K, class V>\n' + method(storage, signature)
              for signature in ('void NiTMapBase<A, K, V>::SetAt(',
                                'bool NiTMapBase<A, K, V>::RemoveAt(',
                                'bool NiTMapBase<A, K, V>::GetAt(')]
    parts += [flags[flags.index('// 0044DEE0 /'):flags.index('static const char kStr_Flags')],
              method(flags, 'bool BGSChangeFlags::TestFormChangeFlags('),
              method(ref, 'bool TESObjectREFR::TESObjectREFR_IsCellLoaded()'),
              records[records.index('FormChangeRecord::FormChangeRecord()'):records.index('// @fnv 0x008458b0')]]
    parts += [method(records, sig + ' BGSSaveLoadChangesMap::' + name + '(')
              for sig, name in (('bool', 'CheckChangeFlags'), ('void', 'AddChangeFlags'),
                                ('void', 'SetChangeFlags'), ('void', 'SetChangeBuffer'),
                                ('bool', 'RemoveChanges'), ('bool', 'RemoveChangeFlags'))]
    return parts


HEADERS = ('include/BGSSaveLoadChangesMap.h', 'include/FormChangeMask.h', 'include/BGSChangeFlags.h',
           'tools/x64/fnv_win32_save_change_record.h')


def run():
    check('form_changes', '\n'.join([*record_methods(), TEST]), HEADERS)


FIXTURE = r'''
#include <cstdlib>
#include "BGSSaveLoadChangesMap.h"
#include "fnv_win32_save_change_record.h"
class TESForm {
public:
    int type;
    int GetFormType() { return type; }
    unsigned GetFormID() { return 7; }
};
class TESObjectREFR : public TESForm {
public:
    int* pParentCell;
    bool TESObjectREFR_IsCellLoaded();
};
struct World {
    bool IsCellBuffered(int* cell, bool mode) { assert(cell && !mode); return *cell != 0; }
} world, *g_TES = &world;
struct Handler {
    bool created;
    bool FormIDExists(unsigned id) { assert(id == 7); return created; }
} handler, *g_dataHandler = &handler;
BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() : NiTPointerMap(7) {}
BGSSaveLoadChangesMap::~BGSSaveLoadChangesMap() {}
static void* tracked;
static unsigned releases;
void* operator new(size_t n) {
    if (auto* p = malloc(n)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept {
    if (p && p == tracked) ++releases;
    free(p);
}
'''

TEST = r'''
int main() {
    TESObjectREFR ref{};
    for (int i = 0; i < 256; ++i) {
        ref.type = i;
        bool placed = (i >= 58 && i <= 64) || i == 105;
        bool actor = i == 59 || i == 60;
        for (int mode = 0; mode < 2; ++mode) {
            auto result = FormChangeMask::HasFormChanged(0xFFFFFFFFu, 0xAA000008u, i, mode != 0);
            assert(result.flags == (actor && mode ? 0xFBF7u : 0xFFF7u));
            handler.created = mode != 0;
            for (int cell = -1; cell <= 1; ++cell) {
                ref.pParentCell = cell < 0 ? nullptr : &cell;
                unsigned keep = (placed && cell == 1 ? 0x18000000u : 0) |
                                (actor ? 0x40000u : 0) | (i == 71 ? 0x40000000u : 0);
                for (unsigned bit = 0; bit < 32; ++bit) {
                    BGSChangeFlags flags;
                    assert(flags.GetFlags() == 0);
                    flags.AddFlags(static_cast<int>(1u << bit));
                    unsigned expected = keep & (1u << bit);
                    bool kept = flags.TestFormChangeFlags(&ref);
                    assert(kept == (expected != 0 || (placed && handler.created)));
                    assert(flags.GetFlags() == expected);
                }
            }
        }
    }
    BGSSaveLoadChangesMap map;
    handler.created = false;
    assert(!map.CheckChangeFlags(7,1));
    map.AddChangeFlags(7,1);
    map.AddChangeFlags(7,4);
    assert(map.CheckChangeFlags(7,5) && !map.CheckChangeFlags(7,2));
    assert(!map.RemoveChangeFlags(7,1) && map.CheckChangeFlags(7,4));
    handler.created = true;
    assert(!map.RemoveChangeFlags(7,4) && map.FUN_009a4250(7));
    handler.created = false;
    map.SetChangeFlags(7,4);
    assert(map.RemoveChangeFlags(7,4) && !map.FUN_009a4250(7));
    tracked = ::operator new(12);
    map.SetChangeBuffer(7,0x81,reinterpret_cast<unsigned>(tracked));
    map.AddChangeFlags(7,2);
    assert(map.RemoveChangeFlags(7,1));
    auto* record = map.FUN_009a4250(7);
    assert(record->buffer == tracked && record->changes.GetFlags() == 0x81 && !releases);
    assert(map.RemoveChanges(7) && !map.RemoveChanges(7) && releases == 1);
    assert(clears == frees && frees == allocs);
}
'''

if __name__ == '__main__':
    run()
