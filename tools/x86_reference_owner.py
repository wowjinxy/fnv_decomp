"""PC ownership resolution: direct extra, linked door, encounter zone, then cell."""
import re
from x86_doors import block, edit

SHARED = 'src/fallout_shared/'
REF = SHARED + 'tesobjectrefr.cpp'
CELL = SHARED + 'tesobjectcell.cpp'
EXTRA = SHARED + 'extradatalist.cpp'
ZONE = 'src/bgsencounterzone.cpp'


def reference_owner(s, path):
    if path == ZONE:
        # 00526340 stores the newly constructed sentinel before registration.
        # Use the native world's resolved pointer, not its pending FormID.
        return s + '''
BGSEncounterZone* BGSEncounterZone::ms_pDefaultEncounterZone = nullptr;

// @fnv 0x00458400
BGSEncounterZone* TESWorldSpace::FindEncounterZone() const
{
    return pEncounterZone;
}
'''
    if path == EXTRA:
        s = block(s, 'struct FUN_00418660_shell : public ExtraDataList', 'struct FUN_00418690_shell', '')
        s = block(s, 'struct FUN_00421c30_shell : public ExtraDataList', 'struct TESForm;', '')
        return s + '''
static_assert(offsetof(ExtraOwnership, pOwner) == 0x0c);
static_assert(offsetof(ExtraEncounterZone, pZone) == 0x0c);

// @fnv 0x00418660
TESForm* ExtraDataList::GetOwner()
{
    auto* entry = static_cast<ExtraOwnership*>(GetExtraData(0x21));
    return entry ? static_cast<TESForm*>(entry->pOwner) : nullptr;
}

// @fnv 0x00421c30
BGSEncounterZone* ExtraDataList::FindEncounterZone() const
{
    auto* entry = static_cast<ExtraEncounterZone*>(BaseExtraList::GetExtraData(0x74));
    return entry ? entry->pZone : nullptr;
}
'''
    if path == CELL:
        # fnv_native_tes_cell.inl already owns both cell methods. Remove the
        # second shell that incorrectly used a data handler and a scene node.
        s = block(s, '// @fnv 0x00546c20\n// pdb: TESObjectCELL::GetEncounterZone',
                  '// Returns the interior cell', '')
        s = edit(s, 'reinterpret_cast<DoorCell*>(this)->GetOwner()', 'reinterpret_cast<::TESObjectCELL*>(this)->GetOwner()')
        return edit(s, '((DoorCell*)this)->GetOwner()', 'GetOwner()', 4)
    if path == SHARED + 'doorlock.cpp':
        return '#include "../../include/TESObjectCELL.h"\n' + edit(
            s, 'reinterpret_cast<DoorCell*>(m_pDestinationCell)->GetOwner()', 'm_pDestinationCell->GetOwner()')
    if path == 'src/fallout/ai/highprocess.cpp':
        for field in ('ownerCell', 'cell'):
            found, = re.findall(r'\(\(DoorCell\*\)\s*' + field + r'\)\s*->GetOwner\(\)', s)
            s = edit(s, found, field + '->GetOwner()')
        return edit(s, '((DoorCell*)g_thePlayer->GetParentCell())->GetOwner()',
                    'g_thePlayer->GetParentCell()->GetOwner()')
    if path != REF:
        return s
    s = edit(s, 'extern BGSEncounterZone* DAT_011c9520;\n', '')
    s = edit(s, 'return DAT_011c9520;', 'return BGSEncounterZone::ms_pDefaultEncounterZone;')
    s = block(s, 'namespace fnv_00567770 {', 'class FormRecordHeader;', '''// @fnv 0x00567770
static TESForm* DirectReferenceOwner(TESObjectREFR* reference)
{
    return reference->GetExtraData()->GetOwner();
}

''')
    s = block(s, 'struct FUN_00568680_shell : public TESObjectREFR', 'namespace s5693d0 {', '''// @fnv 0x00568680
bool TESObjectREFR::TESObjectREFR_IsFurniture()
{
    return data.m_pPlacedObject && GetObjectReference()->GetFormType() == 0x27;
}

''')
    s = block(s, 'struct OwnerLookupView : public TESObjectREFR', 'struct HealthValueOwner', '''
static_assert(offsetof(BGSEncounterZone, Data) + offsetof(EncounterZoneData, m_pOwnerForm) == 0x18);

// @fnv 0x00567790
TESForm* TESObjectREFR::GetOwner()
{
    TESForm* owner = DirectReferenceOwner(this);
    if (IsActor())
        return owner;
    if (!owner) {
        auto* teleport = GetTeleport();
        // Read the other door's own extra only. A link can point back here.
        if (teleport && teleport->m_pLinkedDoorReference)
            owner = DirectReferenceOwner(teleport->m_pLinkedDoorReference);
    }
    if (!owner && !TESObjectREFR_IsFurniture() && GetObjectReference() &&
        GetObjectReference()->GetFormType() != 0x1c && GetObjectReference()->GetFormType() != 0x15) {
        auto* zone = FindEncounterZone();
        if (zone && zone != BGSEncounterZone_GetNoZone())
            owner = zone->Data.m_pOwnerForm;
        if (!owner && GetParentCell())
            owner = GetParentCell()->GetOwner();
    }
    return owner;
}

''')
    # IsAnOwner, 0057860C/00578618.
    return edit(s, '((OwnerHelper*)this)->GetOwner()', 'TESObjectREFR::GetOwner()', 2)
