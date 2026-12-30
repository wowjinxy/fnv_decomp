"""Register both PC transform-track names against the same native factory."""
from x86_blend_loaders import ANIM, SDM, check_functions
from x86_doors import block, edit
from x86_rotation_data import POINTERS

DATA = ANIM + 'nitransformdata.cpp'
INTERP = ANIM + 'nitransforminterpolator.cpp'


def transform_data(text, path):
    if path == SDM:
        text = edit(text, 'void FUN_00a4e040();\n', '', 2)
        for slot in (35, 57):  # NiKeyframeData, NiTransformData
            text = edit(text, f'FUN_00a64900(s_sz{slot}, FUN_00a4e040);',
                        f'NiStream::RegisterObjectLoader(s_sz{slot}, CreateTransformData);')
        return '#include "NiTransformData.h"\n' + text
    if path == 'include/NiTransformData.h':
        text = edit(text, '  public:\n', METHODS)
        return text + '\nNiObject* __cdecl CreateTransformData();\n'
    if path == DATA:
        check_functions(text, 'a4e2e0 a4e350 a4e3b0 a4ead0 a4eb10 a4eb40 a4e270 a4e5b0 a4e0a0 '
                        'a4eaa0 a4e040 a29ad0 a4e0b0 a4e0f0 a4e990 a4df40 a4e130 a4e410 a4e810 '
                        'a4eaf0 a4eb00 a4e5d0')
        text = block(text, '#include "nitransformdata_accepted_decls.h"', '// @fnv 0x00a4ead0',
                     '#include "fnv_win32_transform_data.inl"\n\n')
        text = block(text, 'extern int DAT_01099004;', '// @fnv 0x00a4eaa0', '')
        text = block(text, 'inline TransformDataOperations::TransformDataOperations()',
                     'extern void FUN_00a57630();', '')
        return POINTERS + text[:text.index('template <class T> inline void TransformDataReadEnum(')]
    if path == INTERP:
        text = block(text, 'struct NiTransformDataTimeRange : NiTransformData',
                     '// The shared class has no transform-data setter;', '')
        text = edit(text, 'NiTransformDataTimeRange* pkData = (NiTransformDataTimeRange*)m_spData.m_pObject;',
                    'NiTransformData* pkData = m_spData.m_pObject;')
        return block(text, '        NiTransformData* spNewData = 0;',
                     '    }\n    return (NiInterpolator*)pkSeqInterp;', CLIP)
    return text


METHODS = '''  public:
    static const NiRTTI ms_RTTI;
    NiTransformData();
    ~NiTransformData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void GuaranteeTimeRange(float, float);
    void GetSequenceData(float, float, NiPointer<NiTransformData>&);
    void SetPositionKeyStorage(PositionKeyInterpolator*, unsigned, NiAnimationKey::KeyType);
    void SetScaleKeyStorage(TimedAnimationKey*, unsigned, NiAnimationKey::KeyType);
'''

CLIP = '''        NiPointer<NiTransformData> spNewData(static_cast<NiTransformData*>(nullptr));
        m_spData.m_pObject->GetSequenceData(m_fStartTime, m_fMaximumDistance, spNewData);
        ((TransformDataAssignment*)pkSeqInterp)->SetTransformData(spNewData.m_pObject);
'''
