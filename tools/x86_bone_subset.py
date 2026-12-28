"""Separate the owning partition array entries from the common sorted view."""
from x86_doors import edit
from x86_curve_owners import definition


def bone_subset(text, path):
    main = 'src/gamebryo2.2/corelibs/nimain/'
    if path in (main + 'niskinpartition.cpp', main + 'niskinpartition_decl_variant.cpp'):
        text = edit(text, definition(text, 'struct Holder\n') + ';', '#include "fnv_win32_bone_subset.h"')
        if path.endswith('_decl_variant.cpp'):
            text = edit(text, definition(text, 'bool Holder::ContainsSortedSubset('), '')
    elif path == 'src/staging/blk_00a80000_o2_noehsc_variant.cpp':
        text = edit(text, definition(text, '__declspec(noinline) bool Holder::ContainsSortedSubset('), '')
        text = edit(text, '''struct Holder
{
    void* data;
    unsigned int size;
    unsigned int count;
    unsigned short index;
    unsigned short flags;
    ~Holder()
    {
        NiFree(data);
    }''', '''#include "fnv_win32_bone_subset.h"
struct PartitionBoneSet : Holder
{
    unsigned short index;
    unsigned short flags;
    ~PartitionBoneSet()
    {
        NiFree(m_pusData);
    }''')
        text = edit(text, '    bool ContainsSortedSubset(const Holder* other);\n};',
                    '};\nstatic_assert(sizeof(PartitionBoneSet) == 16 && offsetof(PartitionBoneSet, index) == 12);')
        text = edit(text, 'bones->count', 'bones->m_uiCount', 4)
        text = edit(text, 'bones->data', 'bones->m_pusData', 2)
        text = edit(text, 'current->count == previous->count', 'current->m_uiCount == previous->m_uiCount')
        text = edit(text, 'Holder**', 'PartitionBoneSet**', 3)
        text = edit(text, 'Holder* current', 'PartitionBoneSet* current', 2)
        text = edit(text, 'Holder* previous', 'PartitionBoneSet* previous')
    elif path == 'src/staging/blk_005e0000_od.cpp':
        # 005F31C4 -> 00891B90(part 2); 0044DDC0 reads +8.
        # 005F3418 deletes an inventory record, not a bone set.
        text = edit(text, 'struct Holder\n{\n    ~Holder();\n    SndTable* GetTable();\n};', '')
        text = edit(text, '    Holder* GetHolder(int aePart);\n', '')
        text = edit(text, 'Holder* pHolder3 = pActor->GetHolder(2);',
                    'auto* pHolder3 = reinterpret_cast<Actor*>(pActor)->Actor_GetArmorBeingWorn(2);')
        text = edit(text, 'pHolder3->GetTable()', 'reinterpret_cast<SndTable*>(pHolder3->pContainerObj)')
        text = '#include "InventoryStackRecord.h"\n' + text
    return text
