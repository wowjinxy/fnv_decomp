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
    if path == 'src/fallout/misc/main.cpp':
        text = block(text, 'struct FUN_004e2120_s\n', 'struct MTRenderingSystem_Helper\n', '')
        text = edit(text, 'extern FUN_004e2190_shell* g_osGlobals;\n', '')
        text = edit(text, 'namespace fnv_008727d0 {',
                    '#include "fnv_win32_water_accumulator.h"\nnamespace fnv_008727d0 {')
        return edit(text, 'g_osGlobals->Main_QDrawWorldAccum()->f(false);', 'WaterDraw::SetUnderWater(false);')
    if path == 'src/bsshader/watershader_decls.h':
        # Share the class, not this unit's local NiPointer templates.
        text = block(text, '#pragma pack(push, 4)\n// pdb: class WaterShader,',
                     '#pragma pack(pop)\n', '#include "fnv_win32_water_shader.h"\n')
        text = edit(text, '#pragma pack(pop)\n', '')
        text = edit(text, 'extern WaterShader* DAT_011ff370;\n', '')
        return edit(text, '#define FNV_STATIC_ASSERT(condition) static_assert(true, "x86 layout check")',
                    '#define FNV_STATIC_ASSERT(condition) static_assert(condition)')
    if path == 'src/bsshader/watershader.cpp':
        return edit(text, '#include "watershader_decls.h"',
                    '#include "watershader_decls.h"\nWaterShader* DAT_011ff370 = nullptr;')
    if path == 'src/bsshader/imagespaceeffectwaterfft.cpp':
        text = block(text, 'struct ImageSpaceTextureSet\n', '// @fnv 0x00ba1250',
                     '#include "fnv_win32_water_effects.h"\n\n')
        return edit(text, 'void ImageSpaceTextureSet::', 'void FUN_00ba15e0::')
    if path == 'src/staging/blk_00ba0000_o2.cpp':
        text = block(text, 'struct ISArray\n', 'extern float DAT_0120004c;',
                     '#include "fnv_win32_water_effects.h"\n\n')
        text = block(text, 'extern void* DAT_0120006c;', '// @fnv 0x00ba15e0',
                     'FUN_00ba15e0* DAT_0120006c = nullptr;\n\n')
        text = edit(text, 'struct FUN_00ba02f0;\nextern FUN_00ba02f0* g_pBA02F0Instance;',
                    'FUN_00ba02f0* g_pBA02F0Instance = nullptr;')
        return edit(text, '// @fnv 0x00ba02f0',
                    'static_assert(sizeof(FUN_00ba02f0) == 0x74);\n// @fnv 0x00ba02f0')
    if path == 'src/fallout_shared/extradatalist.cpp':
        # The 4E8030 body now lives on TESWaterSystem, not Finder.
        return block(text, 'struct Acoustic\n', 'void __cdecl BSEndian_00401080(int* p);', '')
    if path == 'src/fallout_shared/teswater_work.h':
        return edit(text, '    NiTPointerList<TESObjectREFR*> m_kWaterReferences;',
                    '    NiTPointerList<TESObjectREFR*> m_kWaterReferences;\n'
                    '    unsigned char gap30[0x28];\n'
                    '    NiPointer<NiAVObject> geometry;')
    if path == WORLD:
        text = block(text, 'struct NiAVObjectBoolFlagTest\n', '// @fnv 0x00456610', '')
        return edit(text, 'return ((NiAVObjectBoolFlagTest*)this)->NiAVObject_GetBit(1);',
                    'return (m_uFlags & APP_CULLED) != 0;')
    if path != WATER:
        return text
    text = block(text, 'struct FUN_004e2120_s\n', 'struct BSMultiBoundNode;',
                 '#include "fnv_win32_water_accumulator.h"\n\n')
    text = block(text, 'struct FUN_004e2190_shell : public Main\n', '// Wraps *aVal', '')
    text = block(text, 'struct FUN_004e2140_shell\n', '// @fnv 0x004e32a0', '')
    text = block(text, '// pdb: class WaterShader, size 0x250 (here 0x1)', 'struct WaterVectorSource\n', '')
    text = edit(text, 'extern WaterMain* waterMain;\n', '')
    for old, new, count in (('FUN_004e2120', 'SetUnderWater', 2), ('SetValue', 'SetHeight', 1),
                            ('SetByteAtOffset166', 'SetCellHasWater', 2)):
        text = edit(text, 'waterMain->Main_QDrawWorldAccum()->' + old, 'WaterDraw::' + new, count)
    text = edit(text, '#include "teswater_work.h"', '#include "teswater_work.h"\n' + LISTS)
    # 4E3520 walks the group's reference list at +24, not a list of inline zones.
    text = edit(text, 'NiTPointerList<WaterSurface>*)((char*)apList + 0x24)',
                'NiTPointerList<TESObjectREFR*>*)((char*)apList + 0x24)')
    text = edit(text, 'void __fastcall CheckWaterFlag8000000(BGSPlaceableWater* water)\n'
                '{\n    water->IsFlagSet(0x8000000);',
                'bool __fastcall CheckWaterFlag8000000(BGSPlaceableWater* water)\n'
                '{\n    return water->IsFlagSet(0x8000000);')
    text = block(text, 'struct WaterAVObject : NiNode\n', 'extern Setting DAT_011c7b54;', DISPLAY)
    # 4E21EC, 4E237D and 4E699B reference the same counter.
    text = edit(text, 'extern int DAT_011c7a68;\n', '', 2)
    # 4E91AD calls A59D30; GetProp is also a Windows header macro.
    text = edit(text, '    WProp* GetProp(int i);\n', '')
    text = edit(text, 'WProp* raw = g->obj.Get()->GetProp(3);',
                'WProp* raw = reinterpret_cast<WProp*>(\n'
                '                        reinterpret_cast<NiAVObject*>(g->obj.Get())->GetProperty(3u));')
    # 4EB540 shares the pool and both globals. Keep the unresolved
    # five-argument B6E110 borrow distinct from the other pool overload.
    text = edit(text, 'extern Handle197 g_011c7b44, g_011c7ad4, g_011c7cb8;',
                'extern Handle197 g_011c7b44;')
    text = edit(text, 'Manager197* __stdcall BSShaderManager_GetTextureManager();\n', '')
    text = edit(text, 'BSShaderManager_GetTextureManager()->BSTextureManager_BorrowRenderedTexture(',
                'reinterpret_cast<Manager197*>(::BSShaderManager_GetTextureManager())->BSTextureManager_BorrowRenderedTexture(', 2)
    text = edit(text, 'g_011c7ad4.FUN_0066b0d0(',
                'g_011c7ad4 = reinterpret_cast<BSRenderedTexture*>(')
    text = edit(text, 'if (!g_011c7ad4.Modelloader_GetReferencedThis())', 'if (!g_011c7ad4.m_pObject)')
    for suffix, count in (('ad4', 3), ('cb8', 1)):
        name = 'g_011c7' + suffix
        text = edit(text, name + '.Modelloader_GetReferencedThis()',
                    'reinterpret_cast<Texture197*>(' + name + '.m_pObject)', count)
    text = edit(text, 'BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(index);',
                '::BSShaderManager_GetTextureManager()->AddRenderedTexture(reinterpret_cast<BSRenderedTexture*>(index));')
    text = edit(text, 'unsigned char DAT_01189624 = 1;',
                'unsigned char DAT_01189624 = 1;\nint DAT_011c7a68 = 0;')
    text = block(text, 'extern int DAT_011ff370;', 'extern Setting g_011c7b2c;',
                 '#include "fnv_win32_water_access.inl"\n\n')
    return block(text, 'namespace fnv_004e6620 {\nstruct ClearPtr\n', 'float BSMAX_00404010(float, float);',
                 'static_assert(offsetof(WaterSurface, geometry) == 0x58);\n'
                 '#include "fnv_win32_water_cleanup.inl"\n\n')
