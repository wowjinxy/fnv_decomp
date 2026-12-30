"""Native Win32 light dispatch. Keep matching and other ABIs unchanged."""
import re

from x86_doors import block, edit
from x86_light_types import MAIN

UNITS = {
    MAIN + 'niambientlight.cpp': ('ambient_light', (
        0xa9b3a0, 0xa9b430, 0xa75c00, 0xa75c10, 0xa9b3d0)),
    MAIN + 'nipointlight.cpp': ('point_light', (
        0xa7d730, 0xa7d790, 0xa7d7a0, 0xa9b390, 0xa7d7c0, 0xa7d840, 0xa7d8d0,
        0xa7d960, 0xa9b360, 0xa9b370, 0xa9b380)),
    MAIN + 'nispotlight.cpp': ('spot_light', (
        0xa94d50, 0xa94d60, 0xa94e20, 0xa94c80, 0xa94d90, 0xa94f70, 0xa94ce0,
        0xa94e40, 0xa94ee0, 0xa94dd0, 0xa94c60, 0xa94c70)),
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
        result = f'#include "fnv_win32_{name}.inl"\n'
        if name in ('point_light', 'spot_light'):
            # Retain the already-tested comparisons, including the spot field order.
            start = text.index('bool NiPointLight::IsEqual(' if name == 'point_light' else 'bool NiSpotLight::IsEqual(')
            result += text[start:text.index('\n}', start) + 2] + '\n'
        return result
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
        for kind in ('Ambient', 'Point', 'Spot'):
            cls = f'Ni{kind}Light'
            text = edit(text, f'void __cdecl {cls}_CreateObject();', f'NiObject* __cdecl {cls}_CreateObject();')
            text = edit(text, f'FUN_00a64900("{cls}",', f'NiStream::RegisterObjectLoader("{cls}",')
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
    if path == 'include/NiPointLight.h':
        text = edit(text, '    NiPointLight();', '    NiPointLight();\n    void CopyMemberData(NiPointLight*, CloningProcess&);')
        # A9B360 and A75C10 forward to the inherited slots.
        text = edit(text, '    virtual void LinkObject(NiStream& stream);\n', '')
        text = edit(text, '    virtual bool RegisterStreamables(NiStream& stream);\n', '')
        return edit(text, '    void UpdateWorldData_00a7d7a0(NiUpdateData& update);\n', '')
    if path == 'include/NiSpotLight.h':
        return edit(text, '    NiPoint3 m_kWorldDir;',
                    '    NiSpotLight();\n    void CopyMemberData(NiSpotLight*, CloningProcess&);\n'
                    '    const NiRTTI* GetRTTI() const override;\n    NiObject* MakeClone(CloningProcess&) override;\n'
                    '    void LoadBinary(NiStream&) override;\n    void SaveBinary(NiStream&) override;\n'
                    '    void UpdateWorldData(NiUpdateData&) override;\n'
                    '    void GetViewerStrings(NiViewerStringsArray*) override;\n    NiPoint3 m_kWorldDir;')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        text = block(text, 'void __fastcall FUN_00a71f60(void*);', 'extern "C" int __cdecl tolower(int);', '')
        return block(text, '// @fnv 0x00a7d6e0', '__declspec(nothrow) void _NiFree(void*);', '')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = block(text, 'extern const void* DAT_010a12cc;', 'extern unsigned int kVtbl_NiAlphaAccumulator;', '')
        return block(text, 'extern "C" void __cdecl NiPointLight_CopyMembers();', 'extern MemoryManager g_memoryManager;', '')
    return text
