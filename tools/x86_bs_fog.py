"""Win32: one BSFogProperty for startup, interface and scene-node consumers."""
from x86_doors import block, edit
from x86_media_access import GLOBALS, GLOBAL_HEADER

SHADER = 'src/bsshader/'
STAGE = 'src/staging/'
FOG_OWNER = 'extern NiPointer<BSFogProperty> g_011deb00;\n'


def bs_fog(text, path):
    if path == 'include/BSFogProperty.h':
        return '#pragma once\n#include "fnv_win32_bs_fog.h"\n'
    if path == GLOBAL_HEADER:
        return edit(text, 'extern GlobalObject_00633c90 g_011deb00;\n',
                    'class BSFogProperty;\n' + FOG_OWNER)
    if path == GLOBALS:
        return edit(text, 'GlobalObject_00633c90 g_011deb00(0);', 'NiPointer<BSFogProperty> g_011deb00(0);')
    if path == SHADER + 'bsfogproperty.cpp':
        text = edit(text, '#include "bsfogproperty_decls.h"', '#include "BSFogProperty.h"')
        text = block(text, 'inline NiColor::NiColor()', '#include "../../include/NiMemObject.h"',
                     '#include "fnv_win32_bs_fog.inl"\n\n')
        return block(text, 'extern int BSFogProperty_ms_RTTI;', 'void __cdecl ReleaseObjectArray(void*);', '')
    if path == STAGE + 'blk_00ba0000_o2.cpp':
        # The destructor, clone and viewer now come from the real virtual
        # entries. FNVArray itself is still used by precipitation.
        text = block(text, 'extern const void* vftable_BSFogProperty;', '// This by-value member', '')
        text = block(text, 'struct FogProp_bb8280\n', 'struct FNVArray\n', '')
        return block(text, 'extern void* BSFogProperty_ms_RTTI;', 'struct RefTexture\n', '')
    if path == SHADER + 'shadowscenenode_fog_decls.h':
        text = block(text, '// BSFogProperty has the NiObjectNET', 'template <class T> inline NiPointer<T>&', '')
        return edit(text, 'offsetof(BSFogProperty, unk54)', 'offsetof(BSFogProperty, waterColor)')
    if path == SHADER + 'shadowscenenode.h':
        text = edit(text, 'spFog->SetPower(1.0f);', 'spFog->density = 1.0f;')
        text = edit(text, 'spFog->color =', 'spFog->m_kColor =')
        return edit(text, 'spFog->SetWaterColor(NiColor(0.5f, 0.5f, 0.5f));',
                    'spFog->waterColor = NiColor(0.5f, 0.5f, 0.5f);')
    if path == SHADER + 'shadowscenenode.cpp':
        text = block(text, 'template <> inline NiPointer<BSFogProperty>::~NiPointer()',
                     'template <> inline NiPointer<NiCamera>::~NiPointer()', '')
        text = block(text, 'struct Fog : Ref, Alloc\n', 'struct Manager', '')
        text = block(text, '    Ptr<Fog>& fog = reinterpret_cast<Ptr<Fog>&>(spFog);',
                     '    fog->color2 = NiPoint3(0.5f, 0.5f, 0.5f);',
                     '''    spFog = new BSFogProperty;
    spFog->SetFog(500000.0f, 500000.0f);
    spFog->SetWaterFog(500000.0f, 500000.0f);
    spFog->m_kColor = NiColor(0.5f, 0.5f, 0.5f);
''')
        text = edit(text, 'fog->color2 = NiPoint3(0.5f, 0.5f, 0.5f);',
                    'spFog->waterColor = NiColor(0.5f, 0.5f, 0.5f);')
        return '#include "BSFogProperty.h"\n' + text
    if path == SHADER + 'lighting30shader.cpp':
        text = edit(text, 'pFog->color', 'pFog->m_kColor')
        return edit(text, 'pFogProperty->color', 'pFogProperty->m_kColor')
    if path in (STAGE + 'blk_00b60000_o2.cpp', STAGE + 'blk_00bc0000_o2.cpp'):
        return edit(text, 'fog->color', 'fog->m_kColor', 2 if '00b60000' in path else 1)
    if path == STAGE + 'blk_00b60000_od_o2_nood_variant.cpp':
        return edit(text, 'pkFog->color', 'pkFog->m_kColor')
    if path == 'src/fallout/interface/interfacemanager.cpp':
        text = edit(text, 'void __fastcall BSFogProperty_SetDistance(BSFogProperty*, float, float);', '')
        return edit(text, 'BSFogProperty_SetDistance(m_spFogProperty, 0.0f, 0.0f);',
                    'm_spFogProperty.m_pObject->SetFog(0.0f, 0.0f);')
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'extern GO00 DAT_011deb00;', '')
        text = edit(text, 'extern Resource DAT_011deb00;', '')
        text = edit(text, 'DAT_011deb34.Modelloader_GetReferencedThis(), DAT_011deb00.Modelloader_GetReferencedThis()',
                    'DAT_011deb34.Modelloader_GetReferencedThis(), g_011deb00.m_pObject')
        text = edit(text, 'DAT_011deb00.FUN_0066b0d0((InputObject*)new BSFogProperty());',
                    'g_011deb00 = new BSFogProperty();')
        text = edit(text, 'DAT_011deb00.Modelloader_GetReferencedThis()->NiAlphaProperty_SetAlphaBlending(1);',
                    'g_011deb00.m_pObject->SetEnabled(true);')
        text = edit(text, 'DAT_011deb00.Modelloader_GetReferencedThis()->SetDepthParams(1.0f);',
                    'g_011deb00.m_pObject->SetDepthParams(1.0f);')
        text = edit(text, 'reinterpret_cast<BSFogProperty*>(DAT_011deb00.Modelloader_GetReferencedThis())',
                    'g_011deb00.m_pObject')
        return edit(text, '#include "../../../include/BSFogProperty.h"\n',
                    '#include "BSFogProperty.h"\n' + FOG_OWNER)
    if path == STAGE + 'blk_00860000_od.cpp':
        # Shared NiPointer bodies are visible here for FA2420 / FD8E60.
        return text + '\ntemplate NiPointer<BSFogProperty>::NiPointer(BSFogProperty*);\n'
    return text
