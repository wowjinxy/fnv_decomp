"""Register the Win32 NiRotData loader and use the typed range-copy path."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit

DATA = ANIM + 'nirotdata.cpp'
INTERP = ANIM + 'niquaternioninterpolator.cpp'
POINTERS = ('#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiRefObject_inline.h"\n'
            '#include "NiPointer.h"\n')


def rotation_data(text, path):
    if path == SDM:
        text = edit(text, 'void NiRotData_CreateObject();', '')
        text = edit(text, 'FUN_00a64900(s_sz50, NiRotData_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz50, NiRotData_CreateObject);')
        return '#include "NiRotData.h"\n' + text
    if path == 'include/NiRotData.h':
        text = edit(text, '  public:\n', METHODS)
        return text + '\nNiObject* __cdecl NiRotData_CreateObject();\n'
    if path == 'src/gamebryo2.2/corelibs/nimain/nistream.cpp':
        return block(text, 'void __fastcall _Call_a5d3a0(void*);', 'void __cdecl FUN_00a61c50', '')
    if path == DATA:
        check_functions(text, 'a48150 a48220 a47ba0 a481e0 a49d00 b665d0 b66600 a48160 a484c0 b66620 a48380 a48440 a48280')
        text = block(text, 'extern const NiRTTI NiRotData_ms_RTTI;', 'void __cdecl ReleaseObjectArray(void*);',
                     '#include "fnv_win32_rotation_data.inl"\n\n')
        text = block(text, 'extern int DAT_010984ec;', 'namespace fnv_00a49d00 {', '')
        text = block(text, 'static constexpr FnvKeys::View<void*> DAT_011f3b10', 'struct FUN_00b66620_cls', '')
        return POINTERS + text[:text.index('inline NiBinaryStream& NiStream::Istr()')]
    if path == INTERP:
        text = block(text, 'template <class T> inline NiPointer<T>::operator T*() const', '// @fnv 0x00a48a50', '')
        text = block(text, "// NiRotData's range-copy helper", '// @fnv 0x00a48bc0', '')
        return POINTERS + block(text, '        NiRefObject* pInterp = 0;', '    }\n    return pResult;', CLIP)
    return text


METHODS = '''  public:
    static const NiRTTI ms_RTTI;
    NiRotData();
    ~NiRotData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void GetSequenceData(float, float, NiPointer<NiRotData>&);
'''

CLIP = '''        NiPointer<NiRotData> extracted;
        m_spQuaternionData->GetSequenceData(a, b, extracted);
        pResult->m_spQuaternionData = extracted;
        pResult->m_uiLastIdx = 0;
'''
