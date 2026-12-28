#include "fnv_win32_value_entries.h"
#include "fnv_win32_form_flags.h"
#include "TESForm.h"
#include "TESValueForm.h"

static_assert(sizeof(TESValueForm) == 8 && offsetof(TESValueForm, iValue) == 4);

namespace {
template<unsigned Offset>
struct ValueRecord {
    TESForm* form;
    TESValueForm* value;
    explicit ValueRecord(void* part)
        : form(reinterpret_cast<TESForm*>(static_cast<char*>(part) - Offset)),
          value(static_cast<TESValueForm*>(part)) {}

    unsigned short size(unsigned flags) const {
        auto bytes = reinterpret_cast<FUN_00484bf0_shell*>(form)->GetFlaggedDataSize(flags);
        return bytes + value->GetFlaggedDataSize(flags);
    }
    void save(unsigned flags) const {
        form->TESForm::SaveGameLegacy(flags);
        value->SaveGame_0048e9e0(flags);
    }
    void load(unsigned flags, unsigned current) const {
        form->TESForm::LoadGameLegacy(flags, current);
        value->LoadGame_0048ea10(flags, current);
    }
};
}

// @fnv 0x004f9c90 -> 0051b070
void MiscValueEntry::Save(unsigned f) { ValueRecord<0x74>(this).save(f); }
// @fnv 0x004f9ca0 -> 0051b020
unsigned short MiscValueEntry::SaveSize(unsigned f) { return ValueRecord<0x74>(this).size(f); }
// @fnv 0x004f9cc0 -> 0051b0a0
void MiscValueEntry::Load(unsigned f, unsigned c) { ValueRecord<0x74>(this).load(f, c); }

// @fnv 0x00503bc0 -> 005039f0
unsigned short AmmoValueEntry::SaveSize(unsigned f) { return ValueRecord<0x78>(this).size(f); }
// @fnv 0x00504fe0 -> 00504420
void AmmoValueEntry::Load(unsigned f, unsigned c) { ValueRecord<0x78>(this).load(f, c); }
// @fnv 0x0059bf90 -> 0059b850
void AmmoValueEntry::Save(unsigned f) { ValueRecord<0x78>(this).save(f); }

// @fnv 0x005144f0 -> 00514470
unsigned short ArmorValueEntry::SaveSize(unsigned f) { return ValueRecord<0x58>(this).size(f); }
// @fnv 0x005160d0 -> 00516070
void ArmorValueEntry::Load(unsigned f, unsigned c) { ValueRecord<0x58>(this).load(f, c); }
// @fnv 0x005160e0 -> 00516040
void ArmorValueEntry::Save(unsigned f) { ValueRecord<0x58>(this).save(f); }

// @fnv 0x00515410 -> 005152e0
void BookValueEntry::Load(unsigned f, unsigned c) {
    ValueRecord<0x84> book(this);
    book.load(f, c);
    if (f & 0x20) book.form->LoadGameDataOLD(reinterpret_cast<char*>(book.form) + 0xc1, 1);
}
// @fnv 0x00515420 -> 00515290
void BookValueEntry::Save(unsigned f) {
    ValueRecord<0x84> book(this);
    book.save(f);
    if (f & 0x20) book.form->SaveGameDataOLD(reinterpret_cast<char*>(book.form) + 0xc1, 1);
}

// @fnv 0x0051a660 -> 0051a550
unsigned short ItemModValueEntry::SaveSize(unsigned f) { return ValueRecord<0x7c>(this).size(f); }
// @fnv 0x0051a670 -> 0051a5d0
void ItemModValueEntry::Load(unsigned f, unsigned c) { ValueRecord<0x7c>(this).load(f, c); }
// @fnv 0x0051a690 -> 0051a5a0
void ItemModValueEntry::Save(unsigned f) { ValueRecord<0x7c>(this).save(f); }

// @fnv 0x00525c10 -> 00523080
void WeaponValueEntry::Save(unsigned f) { ValueRecord<0x84>(this).save(f); }
// @fnv 0x00525c20 -> 00523020
unsigned short WeaponValueEntry::SaveSize(unsigned f) { return ValueRecord<0x84>(this).size(f); }
// @fnv 0x00525c30 -> 005230b0
void WeaponValueEntry::Load(unsigned f, unsigned c) { ValueRecord<0x84>(this).load(f, c); }

// @fnv 0x0059bf50 -> 00616640
void FormOnlyEntry78::Load(unsigned f, unsigned c) {
    ValueRecord<0x78>(this).form->TESForm::LoadGameLegacy(f, c);
}
// @fnv 0x0059bf60 -> 0059adb0
void FormOnlyEntry78::Save(unsigned f) {
    ValueRecord<0x78>(this).form->TESForm::SaveGameLegacy(f);
}
// @fnv 0x0059bf80 -> 005a7770
unsigned short FormOnlyEntry78::SaveSize(unsigned f) {
    auto* form = ValueRecord<0x78>(this).form;
    return reinterpret_cast<FUN_00484bf0_shell*>(form)->GetFlaggedDataSize(f);
}
