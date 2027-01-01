"""Win32 TES water lifetime: exact PC layout, bucket owners, world +64 slot."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_water_root import OWNER, WATER

HEADER = 'include/TESWaterSystem.h'
WORLD = 'src/staging/blk_00440000_od.cpp'

MEMBERS = '''    TESWaterSystem();
    ~TESWaterSystem();
    bool DisableWaterSystem(bool release, bool final);
    int m_uiPathPointIndex;
    int m04;
    NiPointer<NiRefObject> sp08, sp0c, sp10, sp14, sp18;
    NiPointer<NiSourceTexture> sp1c;
    NiPointer<NiRefObject> sp20;
    float f24;
    NiPoint2 kPoint28;
    int m30;
    bool b34;
    float f38;
    WaterZoneList m_kWaterZoneList;
    int m48;
    NiTPointerMap<TESObjectREFR*, TESObjectREFR*> k4c, k5c;
    NiTPointerMap<TESWaterForm*, bool> k6c;
    NiTPointerMap<TESObjectREFR*, WadingWaterData*> k7c;
    BSSoundHandle sound;
    float f98;
    bool b9c;

'''

CHECKS = '''
static_assert(sizeof(TESWaterSystem) == 0xa0);
static_assert(offsetof(TESWaterSystem, sp08) == 8);
static_assert(offsetof(TESWaterSystem, sp1c) == 0x1c);
static_assert(offsetof(TESWaterSystem, kPoint28) == 0x28);
static_assert(offsetof(TESWaterSystem, m_kWaterZoneList) == 0x3c);
static_assert(offsetof(TESWaterSystem, k4c) == 0x4c && offsetof(TESWaterSystem, k5c) == 0x5c);
static_assert(offsetof(TESWaterSystem, k6c) == 0x6c && offsetof(TESWaterSystem, k7c) == 0x7c);
static_assert(offsetof(TESWaterSystem, sound) == 0x8c);
static_assert(offsetof(TESWaterSystem, f98) == 0x98 && offsetof(TESWaterSystem, b9c) == 0x9c);
'''

def water_system(text, path):
    if path in (GLOBALS, GLOBAL_HEADER):
        for keys, original, native in (
            (('bcc', 'c30', 'ce4', 'b80'), 'GlobalObject_0048f200', 'WaterRenderList'),
            (('be8', 'cb8', 'b68'), 'GlobalObject_00633c90', 'NiPointer<NiRefObject>'),
            (('c2c', 'ad4'), 'GlobalObject_00633c90', 'NiPointer<BSRenderedTexture>'),
        ):
            for suffix in keys:
                name = 'g_011c7' + suffix
                if path == GLOBALS:
                    text = edit(text, original + ' ' + name, native + ' ' + name)
                else:
                    text = edit(text, f'extern {original} {name};\n', '')
        if path == GLOBAL_HEADER:
            return '#include "fnv_win32_water_globals.h"\n' + text
        return edit(text, '#include "original_global_object_initializers.h"',
                    '#include "original_global_object_initializers.h"\n#include "BSRenderedTexture.h"')
    if path == HEADER:
        text = block(text, '// TESWaterSystem:', '#include "NiAVObject.h"',
                     '#include <cstddef>\n#include "fnv_win32_water_members.h"\n')
        text = edit(text, 'size 0xa0 (here 0x48)', 'size 0xa0')
        return block(text, '    union\n', '    void UpdateWaterZone(', MEMBERS) + CHECKS
    if path == WORLD:
        # 00450C50 already lives on TES in fnv_native_tes_world_scene.inl.
        text = block(text, 'struct FUN_004e1650\n', 'extern ExteriorCellLoader* DAT_011c9618;', '')
        text = block(text, 'namespace fnv_00450d50 {', '}  // namespace fnv_00450d50\n', '')
        text = edit(text, '}  // namespace fnv_00450d50\n', '')
        text = block(text, 'struct S_00450d50\n', 'extern NiPointer<bhkWorld> g_011ca0d8;', '''
#include "TESWaterSystem.h"
// 00450D00 calls 00450D50(1), then clears the world slot.
void TES::FreeWater()
{
    static_assert(offsetof(TES, pWaterSystem) == 0x64);
    ::delete pWaterSystem;
    pWaterSystem = nullptr;
}

''')
        text = edit(text, '    void TES_FreeWater();\n', '')
        return edit(text, '    TES_FreeWater();', '    reinterpret_cast<::TES*>(this)->FreeWater();')
    if path == WATER:
        # The existing 4E6620 code uses a partial view. Check both of its
        # nontrivial member offsets before dispatching through that view.
        return text + '''
bool TESWaterSystem::DisableWaterSystem(bool release, bool final)
{
    using fnv_004e6620::WaterCleanup;
    static_assert(offsetof(WaterCleanup, groups) == offsetof(TESWaterSystem, m_kWaterZoneList));
    static_assert(offsetof(WaterCleanup, sound) == offsetof(TESWaterSystem, sound));
    return reinterpret_cast<WaterCleanup*>(this)->TESWaterSystem_DisableWaterSystem(release, final);
}
'''
    if path != OWNER:
        return text
    # Old map constructors wrote addresses of retail tables. Native virtual
    # dispatch also emits the three scalar-deleting destructors.
    text = block(text, 'extern "C" void* DAT_010231f4;', 'struct FUN_0043ba10_shell\n', '')
    text = block(text, 'struct FUN_004ed830_Class\n', 'unsigned int DAT_011c7870 = 0;', '')
    text = block(text, 'class FUN_0048f200\n', 'bool DAT_011ff100;', '''
#include "TESWaterSystem.h"
#include "fnv_startup_world.h"
#include "fnv_win32_water_containers.inl"

''')
    text = block(text, 'class FUN_004e1650\n', '// @fnv 0x004e1650', '')
    text = edit(text, 'FUN_004e1650::FUN_004e1650()', 'TESWaterSystem::TESWaterSystem()')
    text = edit(text, '    m00 = 0;\n    DAT_011c7a54', '    m_uiPathPointIndex = 0;\n    DAT_011c7a54')
    text = block(text, 'namespace fnv_004e19c0 {', '// @fnv 0x004e19c0',
                 '#include "BSRenderedTexture.h"\n#include "fnv_render_cleanup.h"\n\n')
    # 4A0EA0 returns the manager. B6DA10 takes the actual texture, not a name.
    text = edit(text, 'BSTextureManager* __stdcall BSShaderManager_GetTextureManager();\n', '')
    text = edit(text, 'CleanupObject* __stdcall BSShaderManager_GetTextureManager(CleanupObject* object);\n', '')
    # 4ED489 leaves the +30 texture on the stack for 4ED490.
    text = edit(text, 'BSShaderManager_GetTextureManager(owner->node.Modelloader_GetReferencedThis())->BSTextureManager_ReturnRenderedTexture();',
                '::BSShaderManager_GetTextureManager()->AddRenderedTexture(\n'
                '            reinterpret_cast<BSRenderedTexture*>(owner->node.Modelloader_GetReferencedThis()));')
    for key in ('011c7c2c', '011c7ad4'):
        text = edit(text, f'if (g_{key})\n        BSShaderManager_GetTextureManager()->ReleaseByName(g_{key});',
                    f'if (g_{key}.m_pObject)\n        ::BSShaderManager_GetTextureManager()->AddRenderedTexture(g_{key}.m_pObject);')
    text = edit(text, 'FUN_004e19c0::~FUN_004e19c0()\n{\n    TESWaterSystem_DisableWaterSystem(1, 1);',
                'TESWaterSystem::~TESWaterSystem()\n{\n    DisableWaterSystem(true, true);')
    return edit(text, '}  // namespace fnv_004e19c0\n\nstruct CleanupObject', '''
TESWaterSystem* FnvStartup::CreateWorldWater()
{
    return ::new TESWaterSystem;
}

struct CleanupObject''')
