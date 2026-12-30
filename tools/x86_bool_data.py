"""Win32 NiBoolData / legacy NiVisData loader, class and emitter owner."""
from x86_bool_keys import ANIM, EMITTER
from x86_doors import block, edit
from x86_string_palette import SDM

UNIT = ANIM + 'nibooldata.cpp'
SHELL = 'src/staging/blk_00a40000_o2.cpp'


def bool_data(text, path):
    if path == SDM:
        text = edit(text, 'void NiBoolData_CreateObject();', '', 2)
        for tag, name in (('09', 'NiBoolData'), ('70', 'NiVisData')):
            if f'static const char s_sz{tag}[] = "{name}";' not in text:
                raise ValueError('Check Boolean loader name')
            text = edit(text, f'FUN_00a64900(s_sz{tag}, NiBoolData_CreateObject);',
                        f'NiStream::RegisterObjectLoader(s_sz{tag}, NiBoolData_CreateObject);')
        return '#include "NiBoolData.h"\n' + text
    if path == SHELL:
        return block(text, 'namespace fnv_00a537f0 {', 'struct FUN_00a57890_shell', '')
    if path == 'include/NiBoolData.h':
        text = edit(text, '    void* Destroy(unsigned int);\n', '')
        text = edit(text, '    virtual void LoadBinary(NiStream& kStream);', METHODS)
        return text + '\nNiObject* __cdecl NiBoolData_CreateObject();\n'
    if path == EMITTER:
        text = block(text, 'extern GlobalObjectO2_00a7b610 NiBoolData_ms_RTTI;', '// @fnv 0x00c1ba30', '')
        text = block(text, 'extern int DAT_0109a1d4;', '// Compares pcID against two strings', '')
        return block(text, 'struct CBaseA\n', 'struct C1BF90Entry', SET_KEYS)
    if path == UNIT:
        text = edit(text, '#include "../../../../include/StrArr.h"', '#include "fnv_win32_bool_data.inl"')
        text = block(text, 'struct GlobalObjectO2_00a7b610\n', 'typedef bool(__cdecl* FUN_00a53830_elemcmp)', '')
        text = edit(text, 'bool __fastcall EqualsBoolData(NiBoolData* data, void*, NiBoolData* other)\n'
                    '{\n    if (!data->IsSameAs(other))',
                    'bool NiBoolData::IsEqual(NiObject* object) const\n{\n'
                    '    auto* data = this;\n    if (!NiObject::IsEqual(object))')
        text = edit(text, '    if (data->m_uiNumKeys != other->m_uiNumKeys)',
                    '    auto* other = static_cast<const NiBoolData*>(object);\n'
                    '    if (data->m_uiNumKeys != other->m_uiNumKeys)')
        text = edit(text, 'void __fastcall SaveBoolData(NiBoolData* data, void*, NiStream& stream)\n{',
                    'void NiBoolData::SaveBinary(NiStream& stream)\n{\n    auto* data = this;')
        return text
    return text


METHODS = '''    static const NiRTTI ms_RTTI;
    NiBoolData();
    ~NiBoolData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;'''

SET_KEYS = '''// @fnv 0x00c1bf10
void NiBoolInterpolator::SetAnimationKeys(void* keys, unsigned int keyType, unsigned int count)
{
    if (count > 0)
    {
        if (!m_spBoolData.m_pObject)
            m_spBoolData = new NiBoolData;
        m_spBoolData.m_pObject->SetColorKeys(static_cast<BooleanKey*>(keys), count,
                                            static_cast<NiAnimationKey::KeyType>(keyType));
        m_uiLastIdx = 0;
    }
    else if (m_spBoolData.m_pObject)
        m_spBoolData.m_pObject->SetColorKeys(nullptr, 0, NiAnimationKey::NOINTERP);
}

'''
