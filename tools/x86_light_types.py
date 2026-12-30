"""Restore the PC light hierarchy and its descriptor consumers (Win32)."""
from x86_doors import block, edit

ROOT = 'src/gamebryo2.2/corelibs/'
MAIN = ROOT + 'nimain/'
HEADER = '#include "fnv_win32_light_types.h"\n'
VIEW = '#include "NiViewerStrings.h"\n'
TITLE = '::NiViewerStrings_NiGetViewerString_Title'


def light_types(text, path):
    if path == MAIN + 'nilight.cpp':
        text = edit(text, 'extern const char* const g_011f4a68_arg1;', '')
        text = edit(text, 'reinterpret_cast<const NiRTTI*>(&g_011f4a68_arg1)', '&FnvLightTypes::Light')
        return '#include "fnv_win32_light_types.inl"\n' + VIEW + edit(
            text, '_FUN_00a7d330(g_011f4a68_arg1)', TITLE + '(FnvLightTypes::Light.m_pcName)')
    if path == MAIN + 'nidynamiceffect.cpp':
        text = edit(text, 'extern const char* const g_011f4a28_arg1;', '')
        return HEADER + edit(text, 'Title(g_011f4a28_arg1)', 'Title(FnvLightTypes::DynamicEffect.m_pcName)')
    if path == MAIN + 'nitexturingproperty.cpp':
        text = edit(text, 'extern const char* const g_011f4a28_arg1;', '')
        text = edit(text, 'const char* const* NiDynamicEffect_GetRTTI()', 'const NiRTTI* NiDynamicEffect_GetRTTI()')
        return HEADER + edit(text, 'return &g_011f4a28_arg1;', 'return &FnvLightTypes::DynamicEffect;')
    if path == MAIN + 'nidirectionallight.cpp':
        text = edit(text, 'extern GlobalObjectO2_00a7b610 g_011f4a68;', '')
        text = edit(text, 'GlobalObjectO2_00a7b610 g_011f4a68;', '')
        text = edit(text, 'void* __fastcall NiDirectionalLight_GetRTTI', 'const NiRTTI* __fastcall NiDirectionalLight_GetRTTI')
        text = edit(text, 'return &g_011f4a68;', 'return &FnvLightTypes::Directional;')
        return HEADER + VIEW + edit(text, '_FUN_00a7d330(g_011f4a68.p)', TITLE + '(FnvLightTypes::Directional.m_pcName)')
    if path == MAIN + 'niambientlight.cpp':
        text = edit(text, 'extern void const* const g_011f5f6c;', '')
        return HEADER + VIEW + edit(text, '= _FUN_00a7d330(g_011f5f6c);', '= ' + TITLE + '(FnvLightTypes::Ambient.m_pcName);')
    if path == MAIN + 'nispotlight.cpp':
        text = edit(text, 'extern GlobalObjectO2_00a7b610 NiSpotLight_ms_RTTI;', '')
        text = edit(text, 'GlobalObjectO2_00a7b610* __cdecl NiSpotLight_GetRTTI', 'const NiRTTI* __cdecl NiSpotLight_GetRTTI')
        text = edit(text, 'return &NiSpotLight_ms_RTTI;', 'return &FnvLightTypes::Spot;')
        return HEADER + VIEW + edit(text, '_FUN_00a7d330(*reinterpret_cast<void**>(&NiSpotLight_ms_RTTI))',
                                    TITLE + '(FnvLightTypes::Spot.m_pcName)')
    if path == MAIN + 'nipointlight.cpp':
        text = edit(text, 'extern const char* const g_011f5ec4_arg1;', '')
        text = edit(text, 'const char* const* __cdecl NiPointLight_GetRTTI', 'const NiRTTI* __cdecl NiPointLight_GetRTTI')
        text = edit(text, 'return &g_011f5ec4_arg1;', 'return &FnvLightTypes::Point;')
        text = edit(text, 'extern const void* g_011f5f6c;', '')
        text = edit(text, 'const void* __cdecl NiAmbientLight_GetRTTI', 'const NiRTTI* __cdecl NiAmbientLight_GetRTTI')
        text = edit(text, 'return &g_011f5f6c;', 'return &FnvLightTypes::Ambient;')
        text = edit(text, 'extern unsigned int DAT_011f4a98;', '')
        text = edit(text, 'char* __cdecl NiViewerStrings_NiGetViewerString_Title(unsigned int v);', '')
        return HEADER + VIEW + edit(text, 'NiViewerStrings_NiGetViewerString_Title(DAT_011f4a98)',
                                    TITLE + '(FnvLightTypes::Point.m_pcName)')
    if path == 'src/bsshader/shadowscenenode.cpp':
        # B9DDA0 walks the base chain. B5C979/B5C98E compare exact descriptors.
        text = edit(text, 'extern const NiRTTI g_011f5ec4_arg1;\nextern const NiRTTI g_011f5f6c;', '')
        text = edit(text, '&g_011f5ec4_arg1', '&FnvLightTypes::Point')
        text = edit(text, '&g_011f5f6c', '&FnvLightTypes::Ambient')
        text = block(text, 'struct NiRTTI_b5\n', 'struct UpdData_b5\n', '')
        text = edit(text, '    struct Cast_b5* DynamicCast(const NiRTTI_b5* rtti);', '')
        text = edit(text, 'NiRTTI_b5*', 'NiRTTI*', 3)
        text = edit(text, 'r = r->m_pBaseRTTI;', 'r = r->m_pkBaseRTTI;')
        text = edit(text, 'IsKindOf_b5(&DAT_011f4a28, child)', 'IsKindOf_b5(&FnvLightTypes::Light, child)')
        text = edit(text, 'obj->DynamicCast(&DAT_011f4a98)',
                    'reinterpret_cast<NiObject*>(obj)->DynamicCast(&FnvLightTypes::Point)')
        text = block(text, 'extern NiRTTI g_kDirLightRTTI;', 'static inline bool IsExactLightType', '')
        text = edit(text, '&g_kDirLightRTTI', '&FnvLightTypes::Directional')
        text = edit(text, '&g_kPointLightRTTI', '&FnvLightTypes::Point')
        text = edit(text, 'extern char DAT_011f4a68[];', '')
        return HEADER + edit(text, '(void*)DAT_011f4a68', '&FnvLightTypes::Directional')
    if path in ('src/fallout/interface/forenderedmenu.cpp', 'src/fallout_shared/teslight.cpp'):
        text = edit(text, 'extern NiRTTI DAT_011f4a98;', '')
        text = edit(text, '&DAT_011f4a98', '&FnvLightTypes::Point')
        if path.endswith('forenderedmenu.cpp'):
            return HEADER + text
    if path in ('src/fallout_shared/teslight.cpp', 'src/staging/blk_004c0000_od_ctx_variant.cpp',
                ROOT + 'nianimation/nilightdimmercontroller.cpp'):
        text = edit(text, 'extern NiRTTI DAT_011f4a28;', '')
        return HEADER + edit(text, '&DAT_011f4a28', '&FnvLightTypes::Light')
    if path == ROOT + 'nianimation/nilightcolorcontroller.cpp':
        text = edit(text, 'extern NiRTTI g_011f4a68_arg1;', '')
        text = edit(text, '&g_011f4a68_arg1', '&FnvLightTypes::Light')
        text = edit(text, 'extern NiRTTI g_011f4a28;', '')
        return HEADER + edit(text, '&g_011f4a28', '&FnvLightTypes::Light')
    if path == ROOT + 'niconsolerenderer/niconsolerenderer.cpp':
        text = edit(text, 'extern const char* const g_011f4a68_arg1;', '')
        return HEADER + edit(text, '&g_011f4a68_arg1', '&FnvLightTypes::Light')
    if path == ROOT + 'niconsolerenderer/nid3dshaderconstantmap.cpp':
        text = edit(text, 'extern const NiRTTI DAT_011f4a98;', '')
        text = edit(text, '&DAT_011f4a98', '&FnvLightTypes::Point')
        text = edit(text, 'extern unsigned int DAT_011f5f6c;', '')
        text = edit(text, 'light->FUN_00653290(&DAT_011f5f6c)',
                    'reinterpret_cast<NiObject*>(light)->DynamicCast(&FnvLightTypes::Ambient)')
        text = block(text, 'class LightObject\n', 'class PointExt : public NiPoint3', '')
        return HEADER + '#include "NiObject.h"\n' + edit(text,
            'Light* light = LightObject::Cast(&g_011f5f6c, reinterpret_cast<LightObject*>(pkEffects->Next(iter)));',
            'auto* entry = reinterpret_cast<NiObject*>(pkEffects->Next(iter));\n'
            '                Light* light = entry ? reinterpret_cast<Light*>(entry->DynamicCast(&FnvLightTypes::Ambient)) : nullptr;')
    return text
