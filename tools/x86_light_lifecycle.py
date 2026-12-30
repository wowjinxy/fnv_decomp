"""Native Win32 light dispatch. Keep matching and other ABIs unchanged."""
import re

from x86_doors import block, edit
from x86_light_types import MAIN

UNITS = {
    MAIN + 'nidynamiceffect.cpp': ('dynamic_effect', (
        0xa68ea0, 0xa69070, 0xa69320, 0xa69390, 0xa69140, 0xa68f80, 0xa68d80)),
    MAIN + 'nidirectionallight.cpp': ('directional_light', (
        0xa71ec0, 0xa75c20, 0xa75c70, 0xa75c80, 0xa75cb0, 0xa75d70, 0xa75d50, 0xa75cf0)),
}


def light_lifecycle(text, path):
    if path in UNITS:
        name, expected = UNITS[path]
        if tuple(int(x, 16) for x in re.findall(r'@fnv (0x[0-9a-f]+)', text)) != expected:
            raise ValueError(f'Unexpected light routines in {path}')
        return f'#include "fnv_win32_{name}.inl"\n'
    if path == 'include/NiDynamicEffect.h':
        text = edit(text, 'shadowGenerator;', 'affectedNodes;')
        return edit(text, '    void AppendEffectProperties(StrArr* strings);',
                    '    const NiRTTI* GetRTTI() const override;\n'
                    '    NiObject* MakeClone(CloningProcess&) override { return this; }\n'
                    '    void GetViewerStrings(NiViewerStringsArray*) override;\n'
                    '    void CopyMemberData(NiDynamicEffect*, CloningProcess&);')
    if path == 'include/NiLight.h':
        text = edit(text, '    virtual void DeleteThis();\n', '')
        return block(text, '    void DestroyMembers();', '    void IncRefCount();',
                     '    void GetViewerStrings(NiViewerStringsArray*) override;\n\n')
    if path == 'include/NiDirectionalLight.h':
        text = edit(text, '    void CopyMemberData(NiDirectionalLight* dst, CloningProcess& process);',
                    '    const NiRTTI* GetRTTI() const override;\n'
                    '    NiObject* MakeClone(CloningProcess&) override;\n'
                    '    void UpdateWorldData(NiUpdateData&) override;\n'
                    '    void GetViewerStrings(NiViewerStringsArray*) override;')
        return edit(text, '    char unkF0[4];\n    char _pad_f4[8];', '    NiPoint3 m_kDirection;')
    if path == MAIN + 'nitexturingproperty.cpp':
        # The destructor and RTTI accessor belong to NiDynamicEffect's vtable.
        text = block(text, 'void __fastcall NiDynamicEffect_DetachAllUnaffectedNodes(void* pThis);',
                     'bool __fastcall VisitSkinGraphLinks(', '')
        return block(text, '// @fnv 0x00a69060', 'struct FUN_00a69e00', '')
    if path == MAIN + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl CreateNiDirectionalLight();', 'NiObject* __cdecl CreateNiDirectionalLight();')
        return edit(text, 'FUN_00a64900("NiDirectionalLight",', 'NiStream::RegisterObjectLoader("NiDirectionalLight",')
    if path == MAIN + 'nilight.cpp':
        text = block(text, 'template <class T> inline void ReadBinaryValue(', 'inline NiColor::NiColor()',
                     '#include "fnv_native_stream_bytes.h"\n\n')
        text = edit(text, 'ReadBinaryValue(stream, m_fDimmer);', 'FnvStartup::ReadStreamValue(stream, m_fDimmer);')
        text = edit(text, 'stream.m_pkOstr->Write(static_cast<const void*>(&m_fDimmer), 4);',
                    'FnvStartup::WriteStreamValue(stream, m_fDimmer);')
        text = edit(text, 'void NiLight::CopyMemberData(NiLight* clone,',
                    'void NiDynamicEffect::CopyMemberData(NiDynamicEffect* clone,')
        text = block(text, 'extern int DAT_0109ce4c;\nvoid __fastcall DestroyDynamicEffect',
                     '// @fnv 0x00a72160', '#include "fnv_win32_light_base.inl"\n\n')
        text = block(text, 'char* __cdecl _FUN_00a7d330(', '// Initializes the base and colors', '')
        return block(text, 'void __cdecl NiDynamicEffect_RegisterStreamables();', '#include "fnv_light_updates.inl"', '')
    if path == MAIN + 'niambientlight.cpp':
        # A75C10 -> A90010 -> A6FF10 -> A59F00. The base slot is inherited.
        return block(text, 'void NiLight_RegisterStreamables();', 'class CloningProcessA9B3;', '')
    if path == 'include/NiPointLight.h':
        return edit(text, '    NiPointLight();', '    NiPointLight();\n    void CopyMemberData(NiPointLight*, CloningProcess&);')
    if path == 'include/NiSpotLight.h':
        return edit(text, '    NiPoint3 m_kWorldDir;', '    void CopyMemberData(NiSpotLight*, CloningProcess&);\n    NiPoint3 m_kWorldDir;')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        text = edit(text, '#include "../../include/NiDirectionalLight.h"', '#include "NiPointLight.h"')
        text = block(text, '// Extra copy operation absent from the shared class;', 'extern "C" int __cdecl tolower(int);',
                     '// 00A7D6A0\nvoid NiPointLight::CopyMemberData(NiPointLight* dst, CloningProcess& proc)\n'
                     '{\n    NiLight::CopyMemberData(dst, proc);\n'
                     '    for (unsigned i = 0; i < 3; ++i)\n'
                     '        dst->m_afAttenuation[i] = m_afAttenuation[i];\n}\n\n')
        return edit(text, 'NiDirectionalLight*', 'NiPointLight*', 4)
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = edit(text, '#include "../../include/NiDirectionalLight.h"', '#include "NiSpotLight.h"')
        return block(text, 'extern "C" void __cdecl NiPointLight_CopyMembers();', 'extern MemoryManager g_memoryManager;',
                     '// 00A94C00\nstatic_assert(sizeof(NiSpotLight) == 0x114 && offsetof(NiSpotLight, m_kWorldDir) == 0xfc);\n'
                     'void NiSpotLight::CopyMemberData(NiSpotLight* dst, CloningProcess& proc)\n'
                     '{\n    NiPointLight::CopyMemberData(dst, proc);\n    dst->m_kWorldDir = m_kWorldDir;\n'
                     '    dst->m_f0108 = m_f0108;\n    dst->m_f010c = m_f010c;\n    dst->m_f0110 = m_f0110;\n}\n\n')
    return text
