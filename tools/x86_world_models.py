"""Win32 model selection: keep model length and owner sex distinct."""
from x86_doors import block, edit

SHARED = 'src/fallout_shared/'
LOOKUP = SHARED + 'bgsdestructibleobjectform.cpp'
EXTRA = SHARED + 'extradatalist.cpp'
ACTOR = SHARED + 'tesactorbase.cpp'
BIPED = SHARED + 'tesbipedmodelform.cpp'
WEAPON = SHARED + 'tesobjectweap.cpp'
LOADER = 'src/staging/blk_00440000_od.cpp'


def world_models(text, path):
    if path == LOOKUP:
        return text + '\n#include "fnv_win32_world_models.inl"\n'
    if path == EXTRA:
        text = block(text, 'struct FUN_0042e250_shell : public ExtraDataList',
                     'struct FUN_0042e2a0_shell : public ExtraDataList', '''// @fnv 0x0042e250
TESModel* ExtraDataList::ExtraDataList_GetModelSwap()
{
    static_assert(sizeof(BSExtraData) == 0xc);
    // 0042E150 stores two adjacent words. Only the first is the model.
    auto* extra = GetExtraData(0x5b);
    TESModel* model = nullptr;
    if (extra)
        memcpy(&model, extra + 1, sizeof(model));
    return model;
}

''')
        text = block(text, 'struct FUN_0042e560_shell : public ExtraDataList', 'struct TESActorBase;\nstruct TESFaction;\nstruct FUN_0042e760_shell',
                     '''// @fnv 0x0042e560
unsigned char ExtraDataList::GetWeaponModIndex()
{
    static_assert(offsetof(ExtraWeaponModFlags, m_ucWeaponModFlags) == 0xc);
    auto* flags = static_cast<ExtraWeaponModFlags*>(GetExtraData(0x8d));
    return flags ? flags->m_ucWeaponModFlags : 0;
}

''')
        return '#include "ExtraWeaponModFlags.h"\n#include <cstring>\n' + text
    if path == ACTOR:
        # Non-const callers also use 005F0CC0. The const implementation
        # lives in bsfacegenmanager.cpp; 0048CEE0 belongs to the model.
        return edit(text, '''// @fnv 0x0048cee0
SEX TESActorBase::GetSex()
{
    return reinterpret_cast<MissileProjectile*>(reinterpret_cast<char*>(this) + 4)->GetCharacterSex();
}''', '''SEX TESActorBase::GetSex()
{
    return static_cast<const TESActorBase*>(this)->GetSex();
}''')
    if path == BIPED:
        return block(text, 'struct FUN_00481110_shell : public TESBipedModelForm', 'struct FUN_00480ad0_shell', '')
    if path == WEAPON:
        text = block(text, 'struct ModelPathIface {', 'struct FUN_00525450_shell {', '')
        return block(text, 'struct FUN_00522d80_virtual_object {', 'struct ConversionTag {};', '')
    if path == LOADER:
        text = block(text, 'struct TESObjectWEAP_GetWorldTESModel_Helper', '// Returns a TESModel for form:', '')
        text = edit(text, 'TESObjectWEAP_GetWorldTESModel_Helper*', 'TESObjectWEAP*', 2)
        text = edit(text, '((TESNPC_GetSex_Helper*)pOwner)->GetSex()', 'static_cast<TESActorBase*>(pOwner)->GetSex()')
        return '#include "TESObjectWEAP.h"\n#include "TESActorBase.h"\n' + text
    return text
