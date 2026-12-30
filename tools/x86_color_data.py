"""Win32 NiColorData loader, registry bindings and range ownership."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit
from x86_key_release import CRT, OWNER

DATA = ANIM + 'nicolordata.cpp'
INTERP = ANIM + 'nicolorinterpolator.cpp'
IMAGE = 'src/fallout_shared/tesimagespacemodifier.cpp'
READERS = {
    'src/staging/blk_00a20000_o2_ehsc_noehsc_variant.cpp': ('struct LoadKey20 {', 'struct ArrayElementA2BE60 {'),
    'src/staging/blk_00a20000_o2_noehsc_variant.cpp': ('struct A2CF60Elem\n', 'namespace fnv_00a2d000 {'),
}
CALLBACKS = (
    ('Create', 19, 'Object_ProcessEntries_00a2a320', 'ReadLinearColors'),
    ('Create', 23, 'Object_ProcessEntries_00a2cf60', 'ReadStepColors'),
    ('Allocate', 19, 'NiColorKey_K_AllocateStorage_00a2a1b0', 'AllocateLinearColors'),
    ('Allocate', 23, 'Runtime_AllocateStorage_00a2ced0', 'AllocateStepColors'),
    ('Save', 19, 'Runtime_ProcessEntries_00a2cfd0', 'WriteColors'),
    ('Save', 23, 'Runtime_ProcessEntries_00a2cfd0', 'WriteColors'),
)


def color_data(text, path):
    # Retire only the six registry entries' former implementations. Both
    # staging variants still contain unrelated functions needed by the link.
    if path in READERS:
        return block(text, *READERS[path], '')
    if path == OWNER:
        text = block(text, 'void __cdecl Object_ProcessState_00a29660(void* dst, const void* src);',
                     'namespace fnv_00a2d1d0 {', '')
        text = block(text, 'struct ElemA2 {', 'struct FUN_00a2d470_Entry {', '')
        return block(text, 'namespace LinearColorArrayDetail', '// @fnv 0x00a2cc30', '')
    if path == CRT:
        for op, slot, old, new in CALLBACKS:
            decl = 'void __cdecl ' if slot == 23 else 'void '
            text = edit(text, decl + old + '();\n', '')
            prefix = f'FnvKeys::registry.functions[FnvKeys::{op}][{slot}] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, prefix + f'(&{old});', prefix + f'(&::{new});')
        return '#include "fnv_win32_color_keys.h"\n' + text
    if path == SDM:
        text = edit(text, 'void CreateNiColorData();', '')
        text = edit(text, 'FUN_00a64900(s_sz22, CreateNiColorData);',
                    'NiStream::RegisterObjectLoader(s_sz22, CreateNiColorData);')
        return '#include "NiColorData.h"\n' + text
    if path == 'include/NiColorData.h':
        text = edit(text, '    virtual ~NiColorData();\n    virtual const NiRTTI* GetRTTI() const;', METHODS)
        return text + '\nNiObject* __cdecl CreateNiColorData();\n'
    if path == DATA:
        check_functions(text, 'a3d210 a3d120 a3d0e0 a3d150 a3d190 a3d370 a3d410 a3d490 a3d270')
        return ('#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiRefObject_inline.h"\n'
                + text[:text.index('extern const void* vftable_NiColorData;')]
                + '#include "fnv_win32_color_data.inl"\n')
    if path == IMAGE:
        text = block(text, 'class TESImageSpaceColorDataPointer\n',
                     'FNV_STATIC_ASSERT(sizeof(TESImageSpaceModifier::ImageSpaceModifierEffectData)', '')
        text = edit(text, 'reinterpret_cast<TESImageSpaceColorDataPointer&>(m_spColorData) = pkColorData;',
                    'm_spColorData = pkColorData;')
        text = block(text, 'extern NiRTTI NiColorData_ms_RTTI;', 'const NiRTTI* NiColorData::GetRTTI()', '')
        return edit(text, '    return &NiColorData_ms_RTTI;', '    return &ms_RTTI;')
    if path == INTERP:
        text = block(text, 'struct ColorDataTimeRange\n', '// If m_spColorData is set,', '')
        text = edit(text, '((ColorDataTimeRange*)(NiColorData*)m_spColorData)->SetActiveTimeRange(afArg1, afArg2);',
                    'm_spColorData.m_pObject->GuaranteeKeysAtStartAndEnd(afArg1, afArg2);')
        text = block(text, 'struct ColorDataTimeRangeClone\n', '// Creates a color interpolator for', '')
        return block(text, '        NiColorData* clippedData = 0;', '    }\n    return interpolator;', CLIP)
    return text


METHODS = '''    static const NiRTTI ms_RTTI;
    ~NiColorData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void GuaranteeKeysAtStartAndEnd(float, float);
    void GetSequenceData(float, float, NiPointer<NiColorData>&);'''

CLIP = '''        NiPointer<NiColorData> clippedData;
        m_spColorData.m_pObject->GetSequenceData(fStartTime, fEndTime, clippedData);
        interpolator->m_spColorData = clippedData;
        interpolator->m_uiLastIdx = 0;
'''
