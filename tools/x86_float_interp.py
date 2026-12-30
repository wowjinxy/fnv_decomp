"""Win32 float interpolation: A3C570 loader and 01096F34 dispatch."""
from x86_bool_interp import ANIM, EMITTER, SDM
from x86_doors import block, edit

FLOAT = ANIM + 'nifloatinterpolator.cpp'
KEY = ANIM + 'nifloatkey.cpp'
FACTORY = 'src/staging/blk_00a20000_o2.cpp'
PART = 'src/gamebryo2.2/corelibs/niparticle/'
IMAGE = 'src/fallout_shared/tesimagespacemodifier.cpp'
HEADER = 'include/NiFloatInterpolator.h'
EXTRA = ANIM + 'nifloatextradatacontroller.cpp'
CTRL = ANIM + 'nifloatinterpcontroller.cpp'
EXTRAS = ANIM + 'nifloatsextradatacontroller.cpp'
MORPH = ANIM + 'nigeommorphercontroller.cpp'
MORPH_VIEW = ANIM + 'nigeommorphercontroller_od_variant_o2_nood_variant.cpp'
RATE = PART + 'nipsysemitterctlr_od_variant.cpp'
MODIFIER = PART + 'nipsysmodifierfloatctlr.cpp'


def float_interp(text, path):
    if path == HEADER:
        text = edit(text, '    virtual void DeleteThis();', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    explicit NiFloatInterpolator(float value);
    void SaveBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    bool IsFloatValueSupported() const override;
    void SetActiveTimeRange(float, float) override;
    NiInterpolator* CloneForTimeRange(float, float) override;''')
        text = edit(text, '    NiFloatInterpolator* FUN_00a3c390(float value);\n', '')
        return edit(text, 'void FUN_007fc2b0(NiFloatData* data);', 'void SetFloatData(NiFloatData* data);')
    if path == IMAGE:
        # 52B8F0 and 52BAF0 call A3C340, not the floating-point pose constructor.
        text = edit(text, 'Interpolator(0)', 'Interpolator(nullptr)', 12)
        return edit(text, '.FUN_007fc2b0(0);', '.SetFloatData(nullptr);', 12)
    if path == ANIM + 'nimorphdata_noehsc_variant.cpp':
        text = edit(text, 'new NiFloatInterpolator(0);', 'new NiFloatInterpolator(nullptr);')
        return edit(text, 'pkInterp->SetKeyData(pkKeys, uiNumKeys, eType);',
                    'pkInterp->SetAnimationKeys(static_cast<TimedAnimationKey*>(pkKeys), uiNumKeys, static_cast<NiAnimationKey::KeyType>(eType));')
    if path == ANIM + 'nifloatinterpolator.inl':
        text = edit(text, 'm_spFloatData.operator->()', 'm_spFloatData.m_pObject', 2)
        text = edit(text, 'm_spFloatData = new NiFloatData;', 'SetFloatData(new NiFloatData);')
        return edit(text, 'm_spFloatData->ReplaceAnim(', 'm_spFloatData.m_pObject->ReplaceAnim(', 2)
    if path == KEY:
        return block(text, '// Local fallback: include/NiFloatKey.h', 'extern float g_fDefaultValueA26;',
                     '#include "fnv_win32_float_key.h"\n\n')
    if path == SDM:
        if 'static const char s_sz30[] = "NiFloatInterpolator";' not in text:
            raise ValueError('Check float registration')
        text = edit(text, 'void CreateNiFloatInterpolator();', 'NiObject* __cdecl CreateNiFloatInterpolator();')
        return edit(text, 'FUN_00a64900(s_sz30, CreateNiFloatInterpolator);',
                    'NiStream::RegisterObjectLoader(s_sz30, CreateNiFloatInterpolator);')
    if path == FACTORY:
        return edit(text, 'NiFloatInterpolator* __cdecl CreateNiFloatInterpolator() {',
                    'NiObject* __cdecl CreateNiFloatInterpolator() {')
    if path != FLOAT:
        return consumers(text, path)

    text = block(text, '// @fnv 0x00a3c3c0', '// @fnv 0x00a3c5e0', '#include "fnv_win32_float_interp.inl"\n\n')
    text = edit(text, 'bool NiFloatInterpolatorEquality::NiFloatInterpolator_IsEqual(const NiObject* pkObject)',
                'bool NiFloatInterpolator::IsEqual(NiObject* pkObject) const')
    text = edit(text, 'reinterpret_cast<KeyBasedInterpolatorEqualityOps*>(this)->bhkCharacterProxy_IsEqual(pkObject)',
                'NiObject::IsEqual(pkObject)')
    text = block(text, '// Additional float-data operations', '// @fnv 0x00a3c780', '')
    text = block(text, '// GetViewerStrings: base strings', 'class TimedAnimationKey\n', '')
    text = block(text, 'template <class T> FNV_FORCEINLINE void NiPointerAssign(', '// @fnv 0x00a3c420', '')
    text = edit(text, 'void FUN_00a3c420_cls::CollapseConstantKeys()', 'void NiFloatInterpolator::Collapse()')
    text = edit(text, 'NiPointerAssign<NiFloatData>(m_spFloatData, 0);', 'SetFloatData(nullptr);', 2)
    return edit(text, 'm_fFloatValue = DAT_0109a918;', 'm_fFloatValue = -FLT_MAX;')


def consumers(text, path):
    if path not in (EXTRA, CTRL, EXTRAS, MORPH, MORPH_VIEW, EMITTER, RATE, MODIFIER):
        return text
    if path == RATE:
        if not text.rstrip().endswith('    return 0;\n}'):
            raise ValueError('Check emitter rate variant')
        return '''#include "NiFloatInterpolator.h"
#include "NiBlendInterpolator.h"
#include "../nianimation/niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
struct GlobalObjectO2_00a7b610;
extern GlobalObjectO2_00a7b610 g_011f3e58;
#include "fnv_win32_birth_rate.inl"
'''
    if path == EMITTER:
        # C1C12E and A41BF7 both call A3C340 with null data, then 52CE40.
        text = block(text, '// LocalNiFloatInterpolator:', '#include "nipsysemitterctlr_external.h"', '')
        text = edit(text, 'LocalNiFloatInterpolator', 'NiFloatInterpolator', 4)
        text = edit(text, '::new (floatMemory) NiFloatInterpolator(0);', '::new (floatMemory) NiFloatInterpolator(nullptr);')
        text = edit(text, 'floatInterpolator->SetAnimationKeys(reinterpret_cast<void*>(fields[3]), fields[2], fields[4]);',
                    'floatInterpolator->SetAnimationKeys(reinterpret_cast<TimedAnimationKey*>(fields[3]), fields[2], static_cast<NiAnimationKey::KeyType>(fields[4]));')
        text = edit(text, 'extern char DAT_011f3738;', '')
        text = edit(text, '&DAT_011f3738', '&NiFloatInterpolator::ms_RTTI')
        text = edit(text, '    EmitterKeyInterpolator* NiPSysEmitterCtlr_GetBirthRateInterpolator();', '')
        text = edit(text, '    EmitterKeyInterpolator* rateInterp = NiPSysEmitterCtlr_GetBirthRateInterpolator();',
                    '    NiFloatInterpolator* rateInterp = FnvBirthRate(m_spControllerInterpolator.m_pObject);')
        text = edit(text, 'rateInterp->Posed(0)', 'rateInterp->ChannelPosed(0)')
        text = edit(text, '        ActiveKey* birthKeys = rateInterp->NiFloatInterpolator_GetKeys_0(rateCount, rateType, ucRateSize);',
                    '''        rateCount = rateInterp->GetColorKeyCount(0);
        rateType = rateInterp->ChannelType(0);
        ucRateSize = rateInterp->GetColorKeySize(0);
        ActiveKey* birthKeys = reinterpret_cast<ActiveKey*>(rateInterp->GetChannelKeys(0));''')
        return '#include "NiFloatInterpolator.h"\nNiFloatInterpolator* FnvBirthRate(NiInterpolator*);\n' + text
    if path == MORPH_VIEW:
        text = edit(text, 'extern NiRTTI DAT_011f3e58, DAT_011f3738;', 'extern NiRTTI DAT_011f3e58;')
        text = edit(text, '#include "nigeommorphercontroller.h"',
                    '#include "nigeommorphercontroller.h"\n#include "../../../../include/NiFloatInterpolator.h"')
        return edit(text, '&DAT_011f3738', '&NiFloatInterpolator::ms_RTTI')
    if path == MODIFIER:
        text = edit(text, 'extern int g_011f3738;', '')
        text = edit(text, '&g_011f3738', '&NiFloatInterpolator::ms_RTTI')
        text = edit(text, 'new LocalNiFloatInterpolator(pFloatData)', 'new NiFloatInterpolator(pFloatData)')
        text = edit(text, '((LocalNiFloatInterpolator*)pkFloatInterp)', 'static_cast<NiFloatInterpolator*>(pkFloatInterp)')
        return '#include "NiFloatInterpolator.h"\n' + text

    text = '#include <new>\n' + text
    if path in (EXTRA, CTRL):
        text = edit(text, 'extern "C" void FUN_00a3c390();', '')
        target = 'p' if path == EXTRA else 'pkInterp'
        text = edit(text, 'reinterpret_cast<NiFloatInterpolator* (__thiscall*)(NiFloatInterpolator*, float)>(&FUN_00a3c390)('
                    + ('\n            ' if path == EXTRA else '') + target + ', ',
                    f'::new ({target}) NiFloatInterpolator(')
    if path == EXTRA:
        text = block(text, 'struct FadeNode\n', 'struct FUN_00a412d0_cls', '')
        text = edit(text, 'ApplyFadeValue(FadeNode* pkInterp', 'ApplyFadeValue(NiInterpolator* pkInterp', 2)
        text = block(text, '// Looks up the fade node for g_011f3738', '// @fnv 0x00a412d0', '')
        text = edit(text, '    FadeNode* pTarget;', '    NiFloatInterpolator* pTarget;')
        text = edit(text, 'pkInterp->LookupNode(&g_011f3738)',
                    'static_cast<NiFloatInterpolator*>(pkInterp->DynamicCast(&NiFloatInterpolator::ms_RTTI))')
        return edit(text, 'pTarget->SetValue(pExtraData->m_fValue);', 'pTarget->SetFloatValue(pExtraData->m_fValue);')
    kind = {CTRL: 'const NiRTTI', EXTRAS: 'char', MORPH: 'GlobalObjectO2_00a7b610'}[path]
    text = edit(text, f'extern {kind} g_011f3738;', '')
    text = edit(text, '&g_011f3738', '&NiFloatInterpolator::ms_RTTI')
    if path == CTRL:
        text = edit(text, 'extern "C" void FUN_00a3c500();', '')
        return edit(text, 'reinterpret_cast<void (__thiscall*)(NiFloatInterpolator*, float)>(&FUN_00a3c500)(pkFloatInterp, fValue);',
                    'pkFloatInterp->SetFloatValue(fValue);')
    text = edit(text, 'p->FUN_00a3c390(', '::new (p) NiFloatInterpolator(')
    if path == MORPH:
        text = edit(text, '((DynCastHelper*)pkInterp)->DynamicCast(', 'pkInterp->DynamicCast(')
    return text
