"""PC record flags, including the armor add-on's +58h secondary receiver."""
from hashlib import sha256
from x86_doors import block, edit

ROOT = 'src/fallout_shared/'
ARMOR = ROOT + 'tesobjectarma_o2_variant.cpp'
FORM = ROOT + 'tesform.cpp'
CHALLENGE = ROOT + 'teschallenge.cpp'

ARMOR_METHODS = '''#include "fnv_win32_form_record.h"
// RTTI 0110B72C: TESObjectARMA +58h, slots 4/5/6.
static FormRecordEntry* record(ArmorAddonEntry* part) {
    return reinterpret_cast<FormRecordEntry*>(reinterpret_cast<char*>(part) - 0x58);
}
// @fnv 0x005129c0
void ArmorAddonEntry::load(unsigned flags, unsigned current) {
    record(this)->load(flags, current);
}
// @fnv 0x005129d0
void ArmorAddonEntry::save(unsigned flags) {
    record(this)->save(flags);
}
// @fnv 0x005129e0
unsigned short ArmorAddonEntry::size(unsigned flags) {
    return record(this)->size(flags);
}
'''

RECORD_METHODS = '''#include "fnv_win32_form_record.h"
// @fnv 0x005a7770
unsigned short FormRecordEntry::size(unsigned flags) {
    return static_cast<unsigned short>(reinterpret_cast<TESForm*>(this)->TESForm::GetSaveSize(flags));
}
// @fnv 0x0059adb0
void FormRecordEntry::save(unsigned flags) {
    reinterpret_cast<TESForm*>(this)->TESForm::SaveGameLegacy(flags);
}
// @fnv 0x00616640
void FormRecordEntry::load(unsigned flags, unsigned current) {
    reinterpret_cast<TESForm*>(this)->TESForm::LoadGameLegacy(flags, current);
}
'''

BASE_SIZE = '''
// 484BF0 returns its size in AX; widen only at the shared TESForm interface.
unsigned TESForm::GetSaveSize(unsigned flags) {
    return reinterpret_cast<FUN_00484bf0_shell*>(this)->GetFlaggedDataSize(flags);
}
'''

BASE_SAVE = '''// @fnv 0x00484d60
void TESForm::SaveGame(BGSSaveFormBuffer* buffer) {
    if (buffer->GetChangeFlags(1).operator bool())
        buffer->SaveData(&iFormFlags, 4, 0);
}

'''


def armor_record(text, path):
    if path == ARMOR:
        if sha256(text.encode()).hexdigest() != 'a781103a7c6ad3539b5caa37cddaeebc141d3626b4e1fce2d269129ed8e9bf29':
            raise ValueError('Review changed armor add-on secondary entries')
        return ARMOR_METHODS
    if path == FORM:
        anchor = 'extern unsigned int kGroupFormType;\n\nstruct FUN_004854e0_shell'
        text = edit(text, anchor, BASE_SIZE + '\n' + anchor)
        return block(text, 'struct FakeForm\n', 'struct FUN_00485130_shell', BASE_SAVE)
    if path != CHALLENGE:
        return text
    text = block(text, '// @fnv 0x0059adb0', 'extern "C" int _memcmp', '')
    text = block(text, "// TESForm's legacy I/O at 0x00484c20", '// @fnv 0x005f5820', RECORD_METHODS + '\n')
    return edit(text, 'reinterpret_cast<ChallengeLegacyFormIO*>(this)->SaveIfChanged(apSaveGameBuffer);',
                'TESForm::SaveGame(apSaveGameBuffer);')
