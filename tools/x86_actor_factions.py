"""Win32 008B8E90 faction lookup and the two distinct list traversal rules."""
from x86_doors import block, edit


def actor_factions(s, path):
    if path in ('include/TESObjectREFR.h', 'src/fallout_shared/doorlock.cpp'):
        count = 1 if path.startswith('include/') else 2
        s = edit(s, 'GetReferenceLockLevel()', 'GetOwnershipRank()', count)
        return edit(s, 'GetLockLevelGlobal()', 'GetOwnershipGlobal()', count)
    if path == 'include/ExtraFactionChanges.h':
        return edit(s, 'bool HasFactionEntry(TESFaction* faction);', 'bool HasActiveRank(TESFaction* faction);')
    if path == 'include/Actor.h':
        s = edit(s, '    bool HasFaction(TESForm*);\n', '')
        return edit(s, '    bool Actor_IsInFaction(void*);\n', '')
    if path == 'src/fallout_shared/extradatalist.cpp':
        return block(s, 'struct FUN_0042e800_shell : public ExtraDataList', 'struct FUN_0042eb40_shell', '''
// @fnv 0x0042e800
ExtraFactionChanges* ExtraDataList::GetFactionChangesExtra()
{
    return static_cast<ExtraFactionChanges*>(GetExtraData(0x5e));
}

''')
    if path == 'src/fallout_shared/extradataobjects.cpp':
        s = block(s, '// Walks the quest info list and returns true if any perk entry', '// @fnv 0x00430ae0', '')
        s = block(s, 'struct FUN_00437010_item\n', 'struct FUN_00437240_Struct', '''
#include "../../include/TESActorBaseData.h"
static_assert(offsetof(TESActorBaseData, listFactions) == 0x2c, "Win32 base faction list");
static_assert(offsetof(ExtraFactionChanges, m_pFactionChanges) == 0xc, "Win32 change list");
#include "fnv_win32_faction_ranks.inl"

''')
        return block(s, 'struct PredicateValue\n', 'struct MergeItem\n', '')
    if path == 'src/fallout/ai/actor.cpp':
        s = block(s, 'namespace fnv_008b8e90 {', 'struct BaseH\n',
                  '#include "fnv_win32_actor_factions.inl"\n\n')
        s = edit(s, 'target->Actor_IsInFaction(item->unk00)',
                 'reinterpret_cast<::Actor*>(target)->HasFaction(reinterpret_cast<::TESFaction*>(item->unk00))')
        s = edit(s, 'pactor->Actor_IsInFaction(', 'reinterpret_cast<::Actor*>(pactor)->HasFaction(', 2)
        return edit(s, 'apActor->Accepts(pFaction)',
                    'reinterpret_cast<::Actor*>(apActor)->HasFaction(reinterpret_cast<::TESFaction*>(pFaction))')
    if path == 'src/fallout/ai/highprocess.cpp':
        return edit(s, 'target->HasFaction((TESForm*)', 'target->HasFaction((::TESFaction*)')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        s = block(s, 'namespace fnv_00567960 {', '// @fnv 0x00567ab0', '')
        s = block(s, 'namespace s5679f0 {', 'namespace fnv_00567e10 {', '')
        return block(s, 'struct OwnershipReferenceView : public TESObjectREFR', 'using ::TESMagicTargetForm;', '''
#include "../../include/ExtraGlobal.h"
#include "../../include/ExtraRank.h"
#include "../../include/TESActorBase.h"
static_assert(offsetof(ExtraRank, m_iRank) == 12 && offsetof(ExtraGlobal, pGlobalForm) == 12);
static_assert(offsetof(TESObjectCELL, extraData) == 0x28);
static_assert(offsetof(BGSEncounterZone, Data) + offsetof(EncounterZoneData, m_cRank) == 0x1c);
static_assert(offsetof(TESFaction, data) + offsetof(FactionSaveData, iFlags) == 0x34);
#include "fnv_win32_door_ownership.inl"

''')
    if path == 'src/fallout_shared/tesconditionfunctions.cpp':
        return edit(s, 'pact->HasFaction(pfac)', 'pact->HasFaction(static_cast<::TESFaction*>(pfac))')
    if path == 'src/fallout/interface/menus/vatsmenu.cpp':
        return edit(s, 'V::DAT_011f21cc->Actor_IsInFaction(perk)',
                    'V::DAT_011f21cc->HasFaction(static_cast<::TESFaction*>(perk))')
    return s
