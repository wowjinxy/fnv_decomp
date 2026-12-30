"""NiPosData vtable, stream loader and Win32 position track ownership."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit
from x86_position_io import DATA

POINT = ANIM + 'nipoint3interpolator.cpp'
PATH = ANIM + 'nipathinterpolator.cpp'


def position_data(text, path):
    if path == SDM:
        text = edit(text, 'void NiPosData_CreateObject();', '')
        text = edit(text, 'FUN_00a64900(s_sz47, NiPosData_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz47, NiPosData_CreateObject);')
        return '#include "NiPosData.h"\n' + text
    if path == 'include/NiPosData.h':
        text = edit(text, '    virtual void LoadBinary(NiStream&);', METHODS)
        return text + '\nNiObject* __cdecl NiPosData_CreateObject();\n'
    if path == DATA:
        check_functions(text, 'a490e0 a49240 a49020 a48f70 a48fb0 a48fe0 a49060 a49300 a49380 a49140')
        # Other units depend on the stream reader formerly emitted here
        # only because the old load method happened to call its inline body.
        start = text.index('inline unsigned int NiStream::ReadUnsignedInteger()')
        reader = text[start:text.index('\n}', start) + 2].removeprefix('inline ')
        reader = edit(reader, 'Istr().Read(&raw, 4);', 'm_pkIstr->Read(&raw, 4);')
        return ('#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiRefObject_inline.h"\n'
                '#include "NiPointer.h"\n#include "NiPosData.h"\n'
                '#include "fnv_win32_position_data.inl"\n'
                '#include "fnv_win32_position_io.inl"\n' + reader + '\n')
    if path == PATH:
        text = block(text, 'extern "C" void* g_011f3f68;', '// Returns the pointer stored at offset 8', '')
        return block(text, 'extern "C" void __cdecl FUN_00a48fb0();',
                     'static constexpr FnvKeys::View<void*> DAT_011f3ca8', '')
    if path == POINT:
        text = block(text, 'struct FUN_00a48f70_shell', '// @fnv 0x00a49500', '')
        text = block(text, '    FUN_00a48f70_shell* p =', '\n}', '''    if (m_spPosData)
        m_spPosData->GuaranteeKeysAtStartAndEnd(afArg1, afArg2);''')
        text = block(text, 'struct NiPosDataRangeHelper : NiPosData',
                     'NiPoint3Interpolator* __stdcall NiInterpolator_GetSequenceInterpolator(', '')
        return block(text, '        NiPosData* extractedData = 0;', '    }\n    return result;', CLIP)
    return text


METHODS = '''    static const NiRTTI ms_RTTI;
    NiPosData();
    ~NiPosData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void SetAnim(PositionKeyInterpolator*, unsigned, NiAnimationKey::KeyType);
    void GuaranteeKeysAtStartAndEnd(float, float);
    void GetSequenceData(float, float, NiPointer<NiPosData>&);'''

CLIP = '''        NiPointer<NiPosData> extracted;
        m_spPosData->GetSequenceData(fStartTime, fEndTime, extracted);
        AssignPosData(result->m_spPosData, extracted.m_pObject);
        result->m_uiLastKeyIndex = 0;
'''
