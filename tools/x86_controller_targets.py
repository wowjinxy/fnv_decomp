"""Win32 interpolator selection, single-target defaults and controller IDs."""
from x86_doors import block, edit

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
PARTICLE = 'src/gamebryo2.2/corelibs/niparticle/'

PROPERTY_TEST = '''#include "NiObjectNET.h"
#include "NiRTTI.h"
namespace {
bool HasControllerProperty(NiObjectNET* target, const NiRTTI& required)
{
    for (auto* type = target ? target->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &required)
            return true;
    return false;
}
}
'''


def controller_targets(text, path):
    # 01096BD4 + E8 is __purecall. Do not give unrelated descendants
    # a common default predicate: each tests a particular property.
    if path == 'include/NiSingleInterpController.h':
        decl = '    virtual bool TargetIsRequired(NiObjectNET* object) const;'
        return edit(text, decl, decl[:-1] + ' = 0;')
    if path == 'include/NiTextureTransformController.h':
        decl = '    virtual const char* GetControllerID() const;'
        return edit(text, decl, decl + '\n    bool TargetIsRequired(NiObjectNET*) const override;')
    if path == ANIM + 'nitexturetransformcontroller.cpp':
        return PROPERTY_TEST + text + '''
// 01098184 + E8 -> 00A4F5E0, shared with NiFlipController.
extern const NiRTTI NiTexturingProperty_ms_RTTI;
bool NiTextureTransformController::TargetIsRequired(NiObjectNET* target) const
{
    return HasControllerProperty(target, NiTexturingProperty_ms_RTTI);
}
'''
    if path == ANIM + 'niflipcontroller.cpp':
        return edit(text, 'extern NiRTTI NiTexturingProperty_ms_RTTI;',
                    'extern const NiRTTI NiTexturingProperty_ms_RTTI;')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return text + '''
// 00FB5970: 011F49A4, parent 011F4420.
extern const NiRTTI NiTexturingProperty_ms_RTTI("NiTexturingProperty", &NiProperty::ms_RTTI);
'''
    if path == 'src/gamebryo2.2/corelibs/nimain/nitexturingproperty.cpp':
        decl = 'extern GlobalObjectO2_00a7b610 NiTexturingProperty_ms_RTTI;'
        if text.count(decl) != 2:
            raise ValueError('Review texturing property RTTI consumers')
        text = text.replace(decl, 'extern const NiRTTI NiTexturingProperty_ms_RTTI;')
        text = edit(text, 'char* NiViewerStrings_NiGetViewerString_Title(char*);',
                    'char* NiViewerStrings_NiGetViewerString_Title(const char*);')
        return '#include "NiRTTI.h"\n' + edit(text, 'GlobalObjectO2_00a7b610* NiTexturingProperty_GetRTTI()',
                                              'const NiRTTI* NiTexturingProperty_GetRTTI()')
    if path == 'src/staging/blk_00bc0000_o2.cpp':
        # 010BAA38 + E8 -> BC3260; 010BA858 + E8 -> BC3050.
        for cls, prop in (('InterpDerivedBc36', 'BSShaderPPLightingProperty'),
                          ('BSMaterialEmittanceMultController', 'NiMaterialProperty')):
            start = f'struct {cls} : NiFloatInterpController\n{{\n'
            text = edit(text, start + '};', start + f'''    bool TargetIsRequired(NiObjectNET* target) const override
    {{
        return HasControllerProperty(target, {prop}::ms_RTTI);
    }}
}};''')
        return PROPERTY_TEST + '#include "NiMaterialProperty.h"\n' + text
    if path == 'include/NiInterpController.h':
        # MSVC groups overloads in reverse declaration order. PC 01096BD4,
        # 01096CEC and 01096694 take C strings at 47, interned handles at 48.
        plain = '    virtual unsigned short GetTargetIndex(const char* id) const;'
        fixed = '    virtual unsigned short GetTargetIndex(const NiFixedString& id) const;'
        text = edit(text, plain + '\n' + fixed, fixed + '\n' + plain)
        # 0109632C slots 45, 47, 48 and 49 are 00EC60FA (__purecall).
        # Single, multi-target and geometry-morph controllers override them.
        for decl in (plain, fixed, '    virtual unsigned short GetTargetCount() const;',
                     '    virtual NiInterpolator* GetInterpolator(unsigned short index) const;'):
            text = edit(text, decl, decl[:-1] + ' = 0;')
        return text
    if path == 'include/NiPSysModifierCtlr.h':
        return edit(text, '    virtual void vf59();',
                    '    const char* GetControllerID() const override;\n    virtual void vf59();')
    if path == ANIM + 'niinterpcontroller.cpp':
        return block(text, 'class NiInterpControllerFlagCheck :',
                     '// The shared controller headers do not declare', '''// 01096320 (read as a word); the adjacent time sentinel is separate.
const unsigned short NiInterpController::INVALID_INDEX = 0xffff;
const char* NiInterpController::GetControllerID() const { return nullptr; } // 00E7CD40

// 00A2F8F0
void NiInterpController::AdvanceControllerTime()
{
    if (!(m_uiObjectFlags & 0x20))
    {
        m_fLoKeyTime = 0.0f;
        m_fHiKeyTime = 0.0f;
    }
}

''')
    if path == ANIM + 'nisingleinterpcontroller.cpp':
        text = edit(text, 'extern "C" short DAT_01096320;', '')
        text = edit(text, 'return DAT_01096320;', 'return NiInterpController::INVALID_INDEX;')
        return text + '''
// 01096BD4: slots 45..48. Unlike the interned handle lookup (00A39080),
// the C string overload always selects the single interpolator.
unsigned short NiSingleInterpController::GetTargetCount() const { return 1; }
const char* NiSingleInterpController::GetTargetName(unsigned short) const { return nullptr; }
unsigned short NiSingleInterpController::GetTargetIndex(const char*) const { return 0; }

// 00A35850 -> 00C9A6B0 -> 00A6D500.
void NiSingleInterpController::LinkObject(NiStream& stream)
{
    NiInterpController::LinkObject(stream);
}
'''
    if path == PARTICLE + 'nipsysmodifierctlr.cpp':
        return text + '''
static_assert(offsetof(NiPSysModifierCtlr, m_kModifierName) == 0x38);
// 010C08AC slots 52 and 59: 00BE0BC0 borrows the name, 00A29680 is ret.
const char* NiPSysModifierCtlr::GetControllerID() const { return m_kModifierName.m_kHandle; }
void NiPSysModifierCtlr::vf59() {}
'''
    if path in (ANIM + 'bsmultitargettreadtransfcontroller.cpp', ANIM + 'nicontrollersequence.cpp'):
        text = edit(text, 'extern unsigned short DAT_01096320;', '', 2)
        return edit(text, 'DAT_01096320', 'NiInterpController::INVALID_INDEX',
                    7 if path.endswith('nicontrollersequence.cpp') else 5)
    if path == PARTICLE + 'nipsysemitterctlr.cpp':
        text = edit(text, 'extern const unsigned short DAT_NiInterpController_INVALID_INDEX;', '')
        return edit(text, 'return DAT_NiInterpController_INVALID_INDEX;', 'return NiInterpController::INVALID_INDEX;')
    return text
