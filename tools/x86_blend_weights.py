"""PC A37260 weight normalization and C1C630 emitter blend selection."""
from x86_doors import block, edit
from x86_float_interp import ANIM, EMITTER

BLEND = ANIM + 'niblendinterpolator.cpp'
HEADER = 'include/NiBlendInterpolator.h'


def blend_weights(text, path):
    if path == HEADER:
        return edit(text, '    void NormalizeWeights();', '''    void NormalizeWeights();
    unsigned char FindHighestWeightIndex() const;
    NiInterpolator* GetInterpolatorAt(unsigned char index) const;
    float GetEvaluationTime(unsigned char index) const;''')
    if path == BLEND:
        text = block(text, 'struct FUN_00a37260_shell :', '// Recomputes per-item', '''#include <cfloat>
const float NiBlendInterpolator::INVALID_TIME = -FLT_MAX;

''')
        start = text.index('void FUN_00a37260_shell::UpdateNormalizedWeights()')
        end = text.index('\n}', start)
        body = text[start:end]
        body = edit(body, 'void FUN_00a37260_shell::UpdateNormalizedWeights()',
                    'void NiBlendInterpolator::NormalizeWeights()')
        body = edit(body, '    NiBlendInterpolator_Layout* pThis = reinterpret_cast<NiBlendInterpolator_Layout*>(this);\n\n', '')
        body = edit(body, 'pThis->', '', 39)
        body = edit(body, 'm_uiObjectFlags', 'm_uFlags', 3)
        body = edit(body, 'm_fTrailingValue', 'm_fHighEaseSpinner', 6)
        body = edit(body, 'm_pInterpArray', 'm_pkInterpArray', 9)
        body = edit(body, 'InterpArrayItem_Layout', 'NiBlendInterpolator__InterpArrayItem', 4)
        body = edit(body, 'kItem.m_spControllerInterpolator != 0',
                    'kItem.m_spControllerInterpolator.m_pObject != nullptr', 3)
        body = edit(body, '_DAT_010241b0', 'INVALID_TIME')
        return text[:start] + body + text[end:]
    if path != EMITTER:
        return text
    return emitter(text)


def emitter(text):
    text = block(text, 'struct FUN_00c1bb90_Inner', '// Returns the NiInterpolator pointer stored', '')
    text = block(text, 'struct C1BF90Entry', 'extern char* g_pcC1C280NullString;', '''extern GlobalObjectO2_00a7b610 DAT_011f407c;

// C1BF90: use the direct virtual result, then try the Boolean blend.
static NiBoolInterpolator* EmitterActiveInterpolator(NiInterpolator* input)
{
    if (NiBoolInterpolator* direct = input->IsNiBoolInterpolator())
        return direct;
    auto* blend = static_cast<NiBlendInterpolator*>(
        input->DynamicCast(reinterpret_cast<const NiRTTI*>(&DAT_011f407c)));
    if (!blend)
        return nullptr;
    const unsigned char index = blend->FindHighestWeightIndex();
    return index == 0xff ? nullptr : static_cast<NiBoolInterpolator*>(blend->GetInterpolatorAt(index));
}

''')
    text = block(text, 'struct Entry_a36', 'extern char DAT_011f3e58;', '')
    text = block(text, 'struct EmitterKeyInterpolator :', 'struct C630Modifier', '')
    text = edit(text, '    EmitterKeyInterpolator* GetObjectValueByKey();', '')
    text = edit(text, 'C630Blend* blend = (C630Blend*)', 'auto* blend = static_cast<NiBlendInterpolator*>(', 2)
    text = edit(text, '.m_pObject;\n        blend->UpdateNormalizedWeights();',
                '.m_pObject);\n        blend->NormalizeWeights();', 2)
    text = edit(text, 'index != DAT_01096968', 'index != 0xff', 2)
    text = edit(text, 'blend->GetValueForIndex(index)', 'blend->GetEvaluationTime(index)', 2)
    text = edit(text, 'EmitterKeyInterpolator* emitterActive = GetObjectValueByKey();',
                'NiBoolInterpolator* emitterActive = EmitterActiveInterpolator(m_spVisibilityInterpolator.m_pObject);')
    text = edit(text, 'emitterActive->Posed(0)', 'emitterActive->ChannelPosed(0)', 2)
    text = edit(text, '    ActiveKey* emitterKeys = emitterActive->NiBoolInterpolator_GetKeys(activeCount, activeType, boolKeySize);',
                '''    // A52D20 reads the Boolean data fields directly, including zero outputs without data.
    const NiBoolData* activeData = emitterActive->m_spBoolData.m_pObject;
    activeCount = activeData ? activeData->m_uiNumKeys : 0;
    activeType = activeData ? static_cast<unsigned>(activeData->m_eType) : 0;
    boolKeySize = activeData ? activeData->m_ucKeySize : 0;
    ActiveKey* emitterKeys = activeData ? reinterpret_cast<ActiveKey*>(activeData->m_pkKeys) : nullptr;''')
    return '#include "NiBlendInterpolator.h"\n' + text
