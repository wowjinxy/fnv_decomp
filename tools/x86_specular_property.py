"""Win32 specular property: one native factory, vtable and RTTI owner."""
from x86_doors import block, edit
from x86_scene_defaults import NI, SDM, SPECULAR

HEADER = 'include/NiSpecularProperty.h'
UNIT = NI + 'nispecularproperty.cpp'


def specular_property(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiSpecularProperty_CreateObject();',
                    'NiObject* __cdecl NiSpecularProperty_CreateObject();')
        return edit(text, 'FUN_00a64900("NiSpecularProperty", NiSpecularProperty_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiSpecularProperty", NiSpecularProperty_CreateObject);')
    if path == 'include/NiProperty.h':
        return edit(text, '        FOG = 13,', '        SPECULAR = 9,  // 00A950E0; not a scene slot\n        FOG = 13,')
    if path == HEADER:
        return edit(text, '    virtual NiObject* MakeClone(CloningProcess& cloning);', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    enum NiProperty::Type GetType() const override;
    NiObject* MakeClone(CloningProcess& cloning) override;
    void LoadBinary(NiStream& stream) override;
    void SaveBinary(NiStream& stream) override;
    bool IsEqual(NiObject* other) const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;''')
    if path == SPECULAR:
        return block(text, 'extern int DAT_010a02e4;', 'extern const void* DAT_010a0a6c;', '')
    if path in ('src/staging/blk_00a80000_o2_ehsc_noehsc_variant.cpp',
                'src/staging/blk_00a80000_o2_noehsc_variant.cpp'):
        return edit(text, 'NiProperty* __cdecl NiSpecularProperty_CreateObject();', '')
    if path == NI + 'nizbufferproperty.cpp':
        return block(text, 'extern "C" void* NiSpecularProperty_ms_RTTI;', 'struct FUN_00a62140_shell', '')
    if path == UNIT:
        # The clone and viewer were the only two definitions in this unit.
        if [l for l in text.splitlines() if l.startswith('// @fnv ')] != [
                '// @fnv 0x00a95110', '// @fnv 0x00a951f0']:
            raise ValueError('Review specular property unit')
        return text[:text.index('extern int DAT_010a02e4;')] + '#include "fnv_win32_specular.inl"\n'
    return text
