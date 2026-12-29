"""Connect 0086CF8B -> 00877730 -> 0063A630 in the Win32 native build."""
from x86_doors import block, edit
from x86_sky_settings import MAIN, SKY

PRECIP = 'src/fallout_shared/sky/precipitation.cpp'
STAGING = 'src/staging/blk_00620000_od.cpp'
SHADER = 'src/bsshader/bsshadermanager.cpp'


def remove_constructors(text, start, end, addresses):
    first = text.index(start)
    last = text.index(end, first) + len(end)
    body = text[first:last]
    mapped = [line.split('0x')[-1] for line in body.splitlines() if line.startswith('// @fnv ')]
    if mapped != addresses:
        raise ValueError(f'Unexpected sky constructor range: {mapped!r}')
    return edit(text, body, '')


def world_sky(text, path):
    if path == SHADER:
        # 00B57E30 updates properties (00A5A040), then prepares the subtree
        # at 00B57BD0. The two-argument object type setter is unrelated.
        text = edit(text, '// @fnv 0x00b57e30',
                    'void __cdecl BSShaderManager_PrepareObjectRecurse(NiAVObject*, '
                    'BSShaderManager::eObjectType, bool, bool);\n\n// @fnv 0x00b57e30')
        text = edit(text, '    apObject->UpdateSceneObject();', '    apObject->UpdateProperties();')
        return edit(text, '    SetObjectTypeRecursively(apObject, type, abFaceGenModel, abSkipPreCache);',
                    '    BSShaderManager_PrepareObjectRecurse(apObject, type, abFaceGenModel, abSkipPreCache);')
    if path == STAGING:
        text = remove_constructors(text, 'struct ObjBaseA\n', '}  // namespace fnv_00636a40\n\n',
                                   ['00633080', '00636a40'])
        return remove_constructors(text, 'struct FUN_0063fc70 : ObjBaseA', '    m_f = 0.0f;\n}\n',
                                   ['0063fc70'])
    if path == 'src/fallout_shared/sky/atmosphere.cpp':
        return remove_constructors(text, 'struct FUN_00633cc0_SkyObject\n', '    m_5a = 0;\n}\n',
                                   ['00633cc0'])
    if path == 'include/Clouds.h':
        return edit(text, '    virtual ~Clouds();', '    Clouds();\n    virtual ~Clouds();')
    if path == PRECIP:
        return text + '\n#include "fnv_win32_precipitation.inl"\n'
    if path == 'include/Sky.h':
        text = edit(text, 'class BGSLoadGameBuffer;', 'class NiNode;\nclass NiFogProperty;\nclass BGSLoadGameBuffer;')
        return edit(text, '    static Sky* __cdecl GetInstance();',
                    '    void Initialize(NiNode*, NiFogProperty*);\n    static Sky* __cdecl GetInstance();')
    if path == SKY:
        text = '#define FNV_X86_POINTER_DEFAULT\n' + text
        text = block(text, 'namespace fnv_0063a630 {', '}  // namespace fnv_0063a630', '')
        return edit(text, '}  // namespace fnv_0063a630',
                    '#include "BSMultiBoundNode.h"\n#include "NiTexture.h"\n#include "NiGeometry.h"\n'
                    '#include "fnv_win32_sky_components.inl"\n'
                    '#include "fnv_win32_sky_init.inl"')
    if path != MAIN:
        return text
    text = edit(text, '#include "fnv_startup_world.h"',
                '#include "fnv_startup_world.h"\nstatic Sky* worldSky; // borrowed 011DEA20')
    text = edit(text, '    auto* sky = Sky::GetInstance();\n    FnvStartup::InitializeWorldSky(sky);',
                '    worldSky = Sky::GetInstance();\n    FnvStartup::InitializeWorldSky(worldSky);')
    text = edit(text, 'land, sky, FnvStartup::WaterLodRoot()', 'land, worldSky, FnvStartup::WaterLodRoot()')
    text = block(text, 'namespace fnv_00877730 {', '// @fnv 0x00877730', MAIN_DECL)
    text = edit(text, 'void TESMain_InitSky()', 'void FnvStartup::InitializeWorldSky(Sky* sky)')
    text = block(text, '    DAT_011dea20->Sky_Initialize(', '    g_011deb34.m_pObject->UpdateProperties();', INITIALIZE)
    text = block(text, '    FUN_00b57e30(g_011deb34.m_pObject,', '}  // namespace fnv_00877730', UPDATE)
    text = edit(text, '}  // namespace fnv_00877730', '')
    text = block(text, 'struct CameraView\n', 'struct ProjectionResult\n', '')
    text = edit(text, 'extern CameraHolder* DAT_011dea20;\n', '')
    text = edit(text, 'DAT_011dea20 && DAT_011dea20->FUN_0045cd60()', 'worldSky && worldSky->pSun')
    return edit(text, 'DAT_011dea20->FUN_0045cd60()->v1()->NiAVObject_GetWorldTranslate()',
                'worldSky->pSun->GetRoot()->NiAVObject_GetWorldTranslate()')


MAIN_DECL = '''#include "Sun.h"
#include "NiDirectionalLight.h"
void __fastcall SetSunLight(ShadowSceneNode*, int, NiDirectionalLight*);
static_assert(offsetof(Sky, pSun) == 0x28);
static_assert(offsetof(Sun, spSunGlareNode) == 0x0c && offsetof(Sun, spLight) == 0x1c);

'''

INITIALIZE = '''    sky->Initialize(g_011deb34.m_pObject, g_011deb00.m_pObject);
    g_011deda4.m_pObject->AttachChildInAvailableSlot(static_cast<Sun*>(sky->pSun)->spSunGlareNode.m_pObject, true);
    auto* sun = static_cast<Sun*>(sky->pSun);
    auto* light = sun ? static_cast<NiDirectionalLight*>(sun->spLight.m_pObject) : nullptr;
    ::SetSunLight(NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0), 0, light);
'''

UPDATE = '''    BSShaderManager::UpdateObjectTypeRecurse(g_011deb34.m_pObject, false, false);
    BSShaderManager::UpdateObjectTypeRecurse(static_cast<Sun*>(sky->pSun)->spSunGlareNode.m_pObject, false, false);
}
'''
