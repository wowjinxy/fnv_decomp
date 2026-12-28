"""Armor add-on legacy flags vs the buffered challenge path; no savegame required."""
from test_aabb_index import function, unit
from test_x86_pair_map import check
from x86_armor_record import FORM, ARMOR, CHALLENGE, RECORD_METHODS


def run():
    form, challenge = unit(FORM), unit(CHALLENGE)
    assert RECORD_METHODS in challenge
    bodies = ''.join(function(form, marker) for marker in (
        'unsigned short __thiscall FUN_00484bf0_shell::GetFlaggedDataSize(',
        'unsigned TESForm::GetSaveSize(', 'void TESForm::SaveGame(',
        'void TESForm::SaveGameLegacy(', 'void TESForm::LoadGameLegacy('))
    bodies += function(challenge, 'void __thiscall TESChallenge::SaveGame_005f5780(')
    check('armor_record', r'''
#include <cassert>
#include <cstring>
#include <initializer_list>
#include "fnv_win32_form_flags.h"
struct BGSSaveFormBuffer {
    unsigned flags, data[3], n;
    struct Change { bool result; explicit operator bool() const { return result; } };
    Change GetChangeFlags(unsigned mask) { assert(mask == 1); return {bool(flags & mask)}; }
    void SaveData(void* ptr, unsigned bytes, unsigned mode) {
        assert(n < 3 && bytes == 4 && mode == 0);
        memcpy(&data[n++], ptr, 4);
    }
};
struct TESForm {
    virtual ~TESForm() {}
    unsigned guard, iFormFlags;
    unsigned char tail[0x6c - 12];
    unsigned GetSaveSize(unsigned);
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGameLegacy(unsigned);
    void LoadGameLegacy(unsigned, unsigned);
    void SaveGameDataOLD(void*, unsigned);
    void LoadGameDataOLD(void*, unsigned);
};
struct TESChallenge : TESForm {
    unsigned first, second;
    void SaveGame_005f5780(BGSSaveFormBuffer*);
};
struct TESObjectREFR : TESForm {};
static_assert(offsetof(TESChallenge, first) == 0x6c);
static TESForm* owner;
static unsigned count, saved;
void TESForm::SaveGameDataOLD(void* p, unsigned n) {
    assert(owner == this && n == 4 && p == &iFormFlags); ++count;
    memcpy(&saved, p, 4);
}
void TESForm::LoadGameDataOLD(void* p, unsigned n) {
    assert(owner == this && n == 4); ++count;
    memcpy(p, &saved, 4);
}
''' + (unit('tools/x64/fnv_win32_form_record.h').split('#include "TESForm.h"')[1])
        + bodies + (RECORD_METHODS + unit(ARMOR)).replace('#include "fnv_win32_form_record.h"', '') + r'''
int main() {
    TESChallenge challenge{};
    TESObjectREFR ref{};
    challenge.first = 1234;
    challenge.second = 5678;
    for (unsigned mask : {0u,1u,2u,0x20u,0x80000000u,0xffffffffu}) {
        for (int k = 0; k < 2; ++k) {
            owner = k ? static_cast<TESForm*>(&ref) : static_cast<TESForm*>(&challenge);
            owner->guard = 12345;
            owner->iFormFlags = 0x55555555;
            auto* part = reinterpret_cast<ArmorAddonEntry*>(reinterpret_cast<char*>(owner)+0x58);
            assert(part->size(mask) == 4*(mask & 1));
            count = 0;
            part->save(mask);
            assert(count == (mask & 1));
            if (count) assert(saved == 0x55555555);
            owner->iFormFlags = 0xaaaaaaaa;
            part->load(mask, ~mask);
            unsigned change = mask & 1 ? (k ? 0x00912860 : 0x40000c20) : 0;
            assert(count == 2*(mask & 1) && owner->iFormFlags == (0xaaaaaaaau ^ change));
            assert(owner->guard == 12345);
        }
        BGSSaveFormBuffer out{mask};
        challenge.SaveGame_005f5780(&out);
        assert(out.n == 2 + (mask & 1));
        if (mask & 1) assert(out.data[0] == challenge.iFormFlags);
        assert(out.data[out.n-2] == 1234 && out.data[out.n-1] == 5678);
    }
}
''')


if __name__ == '__main__':
    run()
