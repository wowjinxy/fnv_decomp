"""Win32: grouped water display (4E6370) and borrowed cleanup lists."""
from x86_doors import block, edit
from x86_water_system import WATER, WORLD

LISTS = '''
#include "NiTListItem.h"
static_assert(offsetof(WaterSurface, m_kWaterReferences) == 0x24);
static_assert(offsetof(NiTListItem<WaterSurface*>, m_pkNext) == 0);
static_assert(offsetof(NiTListItem<TESObjectREFR*>, m_element) == 8);
using WaterListAlloc = NiTPointerAllocator<unsigned int>;
''' + ''.join('''
// 559450, 7B52D0 and 6317A0: Get returns the address of the payload.
template <> inline void* NiTListBase<WaterListAlloc, WaterValue*>::GetHeadPos() const
{
    return m_pkHead;
}
template <> inline void* NiTListBase<WaterListAlloc, WaterValue*>::GetNextPos(void* pos) const
{
    return pos ? static_cast<NiTListItem<WaterValue*>*>(pos)->m_pkNext : nullptr;
}
template <> inline WaterValue* const& NiTPointerListBase<WaterListAlloc, WaterValue*>::Get(void* pos) const
{
    return static_cast<NiTListItem<WaterValue*>*>(pos)->m_element;
}
'''.replace('WaterValue', cls) for cls in ('WaterSurface', 'TESObjectREFR'))

DISPLAY = '''
// @fnv 0x004e6370
void TESWaterSystem::DisplayWater(bool visible, bool lod, bool inverse)
{
    auto* group = m_kWaterZoneList.GetHeadPos();
    while (group)
    {
        auto* next = m_kWaterZoneList.GetNextPos(group);
        auto& refs = m_kWaterZoneList.Get(group)->m_kWaterReferences;
        auto* item = refs.GetHeadPos();
        while (item)
        {
            auto* following = refs.GetNextPos(item);
            TESObjectREFR* ref = refs.Get(item);
            if (!lod || CheckWaterFlag8000000(static_cast<BGSPlaceableWater*>(ref->GetObjectReference())))
            {
                // The inverse path calls the virtual getter twice, read then write.
                bool culled = inverse ? !ref->GetNiNode()->GetAppCulled_00456610() : !visible;
                ref->GetNiNode()->NiAVObject::SetAppCulled(culled);
            }
            item = following;
        }
        group = next;
    }
}

'''


def water_display(text, path):
    if path == WORLD:
        text = block(text, 'struct NiAVObjectBoolFlagTest\n', '// @fnv 0x00456610', '')
        return edit(text, 'return ((NiAVObjectBoolFlagTest*)this)->NiAVObject_GetBit(1);',
                    'return (m_uFlags & APP_CULLED) != 0;')
    if path != WATER:
        return text
    text = edit(text, '#include "teswater_work.h"', '#include "teswater_work.h"\n' + LISTS)
    # 4E3520 walks the group's reference list at +24, not a list of inline zones.
    text = edit(text, 'NiTPointerList<WaterSurface>*)((char*)apList + 0x24)',
                'NiTPointerList<TESObjectREFR*>*)((char*)apList + 0x24)')
    # 4E697F calls AD8D10 (notify manager), not 4188D0 (only reset the handle).
    text = edit(text, '        if (sound.IsValid())\n            sound.Clear();',
                '        if (sound.IsValid())\n            sound.Release();')
    text = edit(text, 'void __fastcall CheckWaterFlag8000000(BGSPlaceableWater* water)\n'
                '{\n    water->IsFlagSet(0x8000000);',
                'bool __fastcall CheckWaterFlag8000000(BGSPlaceableWater* water)\n'
                '{\n    return water->IsFlagSet(0x8000000);')
    text = block(text, 'struct WaterAVObject : NiNode\n', 'extern Setting DAT_011c7b54;', DISPLAY)
    # 4E21EC, 4E237D and 4E699B reference the same counter.
    text = edit(text, 'extern int DAT_011c7a68;\n', '', 2)
    text = edit(text, 'unsigned char DAT_01189624 = 1;',
                'unsigned char DAT_01189624 = 1;\nint DAT_011c7a68 = 0;')
    text = block(text, 'struct WaterList\n', 'struct WaterGroup\n', '')
    text = edit(text, '    WaterList objects;', '    NiTPointerList<TESObjectREFR*> objects;')
    text = edit(text, '    WaterList groups;', '    NiTPointerList<WaterGroup*> groups;')
    text = edit(text, '    ClearPtr geometry;\n};\nstruct TexturePool',
                '    ClearPtr geometry;\n};\n'
                'static_assert(offsetof(WaterGroup, objects) == 0x24);\n'
                'static_assert(offsetof(WaterGroup, geometry) == 0x58);\nstruct TexturePool')
    text = edit(text, '        void* pos2 = groups.Head();\n        void* next2 = 0;',
                '        auto* pos2 = groups.m_pkHead;')
    text = edit(text, 'next2 = groups.Next(pos2);', 'auto* next2 = pos2->m_pkNext;')
    text = edit(text, 'group = (WaterGroup*)groups.Item(pos2);', 'group = pos2->m_element;')
    text = edit(text, '                void* child = group->objects.Head();\n                void* childNext9 = 0;',
                '                auto* child = group->objects.m_pkHead;')
    text = edit(text, 'childNext9 = group->objects.Next(child);', 'auto* childNext9 = child->m_pkNext;')
    return edit(text, 'void* geomAlias2 = group->objects.Item(child);', 'auto* geomAlias2 = child->m_element;')
