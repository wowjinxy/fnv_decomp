"""Win32: package-start records and reference accessors used during actor setup."""

from x86_doors import AI, SHARED, block, edit


def package_start(s, path):
    if path == AI + 'actor.cpp':
        # 0087EAE7 calls 00569B80 on this actor before the package flag update.
        s = block(s, 'struct FUN_00569b80_shell\n', 'struct FUN_006777b0_shell', '')
        return edit(s, '((FUN_00569b80_shell*)this)->TESObjectREFR_GetLinkedRef()',
                    'TESObjectREFR::GetLinkedRef()')
    if path == 'src/bscore/bssimplelist.cpp':
        # The shared ExtraActivateRefChildren header introduces the entry as a
        # struct before the local definition. Use that type for its list, too.
        return edit(s, 'template class BSSimpleList<TESFaction*>;', '''struct ReferenceFloatEntry;
template BSSimpleList<ReferenceFloatEntry*>::BSSimpleList();
template void BSSimpleList<ReferenceFloatEntry*>::AddHead(ReferenceFloatEntry*&);
template ReferenceFloatEntry*& BSSimpleList<ReferenceFloatEntry*>::GetItem();
template BSSimpleList<ReferenceFloatEntry*>* BSSimpleList<ReferenceFloatEntry*>::GetNext();
template bool BSSimpleList<ReferenceFloatEntry*>::IsEmpty();
template class BSSimpleList<TESFaction*>;''')
    if path == 'include/ExtraPackageStartLocation.h':
        s = edit(s, 'class NiPoint3;', '#include "NiPoint3.h"\n#include <cstddef>')
        s = edit(s, '// pdb: class ExtraPackageStartLocation', '''struct FnvPackageStart
{
    extra_save::SForm* loc;
    NiPoint3 pos;
    float rotation;
};

// pdb: class ExtraPackageStartLocation''')
        s = block(s, '    bool Compare_00432770(', '};', '    FnvPackageStart placement;\n')
        return s + '''
static_assert(sizeof(ExtraPackageStartLocation) == 0x20);
static_assert(offsetof(ExtraPackageStartLocation, placement) == 0x0C);
static_assert(sizeof(FnvPackageStart) == 0x14 && offsetof(FnvPackageStart, loc) == 0);
static_assert(offsetof(FnvPackageStart, pos) == 4 && offsetof(FnvPackageStart, rotation) == 0x10);
'''
    if path == 'include/ExtraDataList.h':
        s = edit(s, '#pragma once', '#pragma once\nstruct FnvPackageStart;')
        return edit(s, '    void RelocateTo(TESWorldSpace* apWorld, TESObjectCELL* apCell, NiPoint3* apPos, float afAngle);',
                    '''    FnvPackageStart* GetPackageStartLocation();
    TESObjectREFR* GetLinkedRef();
    void SetPackageStartLocation(TESWorldSpace*, TESObjectCELL*, const NiPoint3&, float);''')

    if path == SHARED + 'extradatalist_ctx_variant.cpp':
        ref = '((ExtraPackageStartLocation*)apCopy)->'
        s = edit(s, ref + 'loc', ref + 'placement.loc', 2)
        s = edit(s, 'RelocateTo(pWorld, m_pOwningCell, (NiPoint3*)' + ref + 'pos,',
                 'SetPackageStartLocation(pWorld, m_pOwningCell, ' + ref + 'placement.pos,')
        return edit(s, '*(float*)&' + ref + 'unk1C', ref + 'placement.rotation')
    if path == SHARED + 'extradatalist_rtti2_variant.cpp':
        s = edit(s, 'x->loc', 'x->placement.loc', 2)
        s = edit(s, 'SaveGameDataOLD(x->pos, 0xc)', 'SaveGameDataOLD(&x->placement.pos, 0xc)')
        return edit(s, '&x->unk1C', '&x->placement.rotation')
    if path == SHARED + 'extradataobjects.cpp':
        s = edit(s, 'class ReferenceFloatEntry\n', 'struct ReferenceFloatEntry\n')
        # 006D5320 only default-constructs the point; the rest stays uninitialized.
        # Vtable 01015C18 -> 0041B680 -> 00432F30: base destruction only.
        s = block(s, 'struct PackageStartPlacement\n', '// @fnv 0x00432650',
                  'ExtraPackageStartLocation::~ExtraPackageStartLocation() = default;\n\n')
        s = edit(s, '    reinterpret_cast<PackageStartPlacement*>(&loc)->PackageStartPlacement::PackageStartPlacement();\n', '', 2)
        s = edit(s, 'loc = reinterpret_cast<extra_save::SForm*>', 'placement.loc = reinterpret_cast<extra_save::SForm*>', 2)
        s = edit(s, '*reinterpret_cast<NiPoint3*>(pos) = *aPt;', 'placement.pos = *aPt;')
        s = edit(s, '*reinterpret_cast<float*>(&unk1C) = afzrotation;', 'placement.rotation = afzrotation;')
        s = edit(s, 'ExtraPackageStartLocation::Compare_00432770(', 'ExtraPackageStartLocation::Compare(')
        return edit(s, 'memcmp((void*)((char*)this + 0xc), (void*)((char*)pComp + 0xc), 0x14)',
                    'memcmp(&placement, &pComp->placement, sizeof(placement))')

    if path == SHARED + 'extradatalist.cpp':
        s = block(s, 'struct WorldLocation;\nstruct FUN_00418b70_shell', 'struct FUN_00418ba0_shell', '''// @fnv 0x00418b70
FnvPackageStart* ExtraDataList::GetPackageStartLocation()
{
    auto* item = static_cast<ExtraPackageStartLocation*>(GetExtraData(0x18));
    return item ? &item->placement : nullptr;
}

''')
        s = block(s, 'namespace fnv_0041ad00 {', '}  // namespace fnv_0041ad00', '''// @fnv 0x0041ad00
void ExtraDataList::SetPackageStartLocation(TESWorldSpace* world, TESObjectCELL* cell,
                                            const NiPoint3& pos, float rotation)
{
    auto* item = static_cast<ExtraPackageStartLocation*>(GetExtraData(0x18));
    if (!item)
        AddExtra(new ExtraPackageStartLocation(world, cell, &pos, rotation));
    else
    {
        // The PC updates the form and position but retains the original rotation.
        item->placement.loc = world ? reinterpret_cast<extra_save::SForm*>(world)
                                    : reinterpret_cast<extra_save::SForm*>(cell);
        item->placement.pos = pos;
    }
}
''')
        s = edit(s, '}  // namespace fnv_0041ad00', '')
        return block(s, 'struct FUN_0041e410_shell', 'struct FUN_0041e440_shell', '''#include "ExtraLinkedRef.h"
static_assert(offsetof(ExtraLinkedRef, m_pLinkedReference) == 0x0C);

// @fnv 0x0041e410
TESObjectREFR* ExtraDataList::GetLinkedRef()
{
    auto* item = static_cast<ExtraLinkedRef*>(GetExtraData(0x51));
    return item ? item->m_pLinkedReference : nullptr;
}

''')
    if path == 'include/TESObjectREFR.h':
        return edit(s, '    TESObjectREFR* GetLinkedRef();', '''    TESObjectREFR* GetLinkedRef();
    TESWorldSpace* GetPackageStartLocationWorld();
    TESObjectCELL* GetPackageStartLocationInteriorCell();
    const NiPoint3* GetPackageStartLocationCoord();''')
    if path == SHARED + 'tesobjectrefr.cpp':
        s = block(s, 'struct FUN_00569b80_shell : public TESObjectREFR', 'namespace fnv_0056a250 {', '''// @fnv 0x00569b80
TESObjectREFR* TESObjectREFR::GetLinkedRef()
{
    return m_Extra.GetLinkedRef();
}

''')
        s = block(s, 'struct FUN_0056ad30_shell : public TESObjectREFR', 'namespace fnv_0056b0b0 {', '''#include "ExtraPackageStartLocation.h"
// @fnv 0x0056ad30
TESWorldSpace* TESObjectREFR::GetPackageStartLocationWorld()
{
    auto* start = m_Extra.GetPackageStartLocation();
    auto* form = start ? reinterpret_cast<TESForm*>(start->loc) : nullptr;
    return form && static_cast<const TESForm&>(*form).GetFormType() == 0x41
        ? reinterpret_cast<TESWorldSpace*>(form) : nullptr;
}

''')
        s = block(s, 'namespace fnv_0056ad80 {', '#include <xmmintrin.h>\n// Placeable water collision creation:', '''// @fnv 0x0056ad80
TESObjectCELL* TESObjectREFR::GetPackageStartLocationInteriorCell()
{
    auto* start = m_Extra.GetPackageStartLocation();
    auto* form = start ? reinterpret_cast<TESForm*>(start->loc) : nullptr;
    return form && static_cast<const TESForm&>(*form).GetFormType() == 0x39
        ? reinterpret_cast<TESObjectCELL*>(form) : nullptr;
}

// @fnv 0x0056add0
const NiPoint3* TESObjectREFR::GetPackageStartLocationCoord()
{
    auto* start = m_Extra.GetPackageStartLocation();
    return start ? &start->pos : static_cast<const TESObjectREFR*>(this)->GetPos();
}

// @fnv 0x0056ae10
void TESObjectREFR::RelocateTo(TESWorldSpace* world, TESObjectCELL* cell,
                               const NiPoint3& pos, float rotation)
{
    m_Extra.SetPackageStartLocation(world, cell, pos, rotation);
    MarkAsModified(0x800);
}

''')
        return block(s, 'struct FUN_00575770_shell : public TESObjectREFR', 'struct FUN_005757d0_shell : public TESObjectREFR', '''// @fnv 0x00575770
void TESObjectREFR::TESObjectREFR_SetAngleOnReferenceX(float angle)
{
    data.Angle.x = angle;
    MarkAsModified(2);
}

''')
    if path == AI + 'mobileobject.cpp':
        return edit(s, 'RelocateTo(GetParentWorldSpace(), GetParentCell(),',
                    'RelocateTo(GetParentWorldSpace(), TESObjectREFR::GetParentCell(),')
    if path == 'include/TESObjectCELL.h':
        return edit(s, '    void CellRefLockEnter();', '    TESObjectREFR* GetFirstRefr();\n    void CellRefLockEnter();')
    if path == SHARED + 'tesobjectcell.cpp':
        return block(s, 'namespace s54cee0 {', 'namespace fnv_0054db50 {', '''// @fnv 0x0054cee0
TESObjectREFR* TESObjectCELL::GetFirstRefr()
{
    CellRefLockEnter();
    auto* ref = references.m_item;
    CellRefLockLeave();
    return ref;
}

''')
    return s
