"""Bind the three PC shader float controller registrations to their concrete types."""
from x86_doors import block, edit
from x86_float_slots import TEXTURE
from x86_shader_loaders import MANAGER

UNIT = 'src/staging/blk_00bc0000_o2.cpp'
POWER = 'src/staging/blk_00b60000_o2.cpp'


def shader_controllers(text, path):
    if path == MANAGER:
        return edit(text, 'CreateInterpDerivedBc36', 'BSRefractionStrengthController_CreateObject', 2)
    if path == POWER:
        return block(text, 'extern double _gModifierZero;\nstruct FUN_00b66700_class',
                     '// Releases the two global string holders', '''// 00B66700. The second ordered comparison maps NaN to 1, preserving -0.
void BSShaderPPLightingProperty::SetRefractionPower(float value)
{
    fRefractionPower = value < 0.0 ? 0.0f : (value < 1.0f ? value : 1.0f);
}

''')
    if path == 'include/NiFloatInterpController.h':
        # 0109AB44 slot 59 is __purecall, not a shared default.
        return edit(text, 'virtual void UpdateFloatValue(float* value);',
                    'virtual void UpdateFloatValue(float* value) = 0;')
    if path == 'include/NiTextureTransformController.h':
        return edit(text, '    bool IsTextureMapValid();',
                    '    void UpdateFloatValue(float*) override;\n    bool IsTextureMapValid();')
    if path == TEXTURE:
        text = edit(text, 'AdvanceController(UpdateData.fTime)', 'DontDoUpdate(UpdateData.fTime)')
        text = block(text, 'struct FUN_00a46660_shell :', '// @fnv 0x00a46660', '')
        return block(text, 'void FUN_00a46660_shell::GetTextureTransformValue(float& value)',
                     '// 00A46270', '''void NiTextureTransformController::UpdateFloatValue(float* output)
{
    if (!IsTextureMapValid())
        return;
    const auto* transform = m_pkMap->transform;
    if (!transform)
    {
        *output = 0.0f;
        return;
    }
    switch (m_eMember)
    {
    case NiTextureTransformController__TransformMember_TT_TRANSLATE_U: *output = transform->translate.x; break;
    case NiTextureTransformController__TransformMember_TT_TRANSLATE_V: *output = transform->translate.y; break;
    case NiTextureTransformController__TransformMember_TT_ROTATE:      *output = transform->rotate; break;
    case NiTextureTransformController__TransformMember_TT_SCALE_U:     *output = transform->scale.x; break;
    case NiTextureTransformController__TransformMember_TT_SCALE_V:     *output = transform->scale.y; break;
    }
}

''')
    if path != UNIT:
        return text

    # These recovered ranges contain only the three controllers. Require
    # the same PC entry set before replacing them with their native bodies.
    for begin, end, expected in (
        # Leave the signed-size delete overload visible to the other
        # deleting destructors (the later C declaration is unsigned).
        ('struct Unknown\n{\n    void ReleaseReference_00a360d0();', 'void __cdecl _delete(void* p, int size);', ''),
        ('// Calls FUN_00a360d0, then deletes this with size 0x38', 'struct NiStream;', '3350 34a0'),
        ('// @fnv 0x00bc3040', 'struct GlobalObjectO2_00a7b610\n', '3040'),
        ('extern GlobalObjectO2_00a7b610 g_01201f90;', 'struct ShadowSceneLight;', '31f0'),
        ('struct GlobalObjectO2_00a7b610_2\n', '// Adds a pass (0x1e5', '3450'),
        ('struct FUN_00bc3240_class', 'struct FUN_00bc3750_class', '3240 3340 3700'),
        ('struct CpuOpaque;\nextern CpuOpaque DAT_01201f90;', 'extern unsigned char DAT_01201fb0;',
         '3100 3110 3260 3370 33f0 3610 3620 36a0'),
        ('// 0x00bc34c0 evaluates', 'extern "C" void _ReadWriteBarrier();', '34c0 3540'),
        ('struct FloatTarget3080\n', 'namespace sbc8d40 {', '3080 3290'),
        ('// pdb: class BSMaterialEmittanceMultController,', 'struct ParticleBound\n', '3190'),
    ):
        chunk = text[text.index(begin):text.index(end, text.index(begin))]
        entries = [line.split()[2] for line in chunk.splitlines() if line.startswith('// @fnv ')]
        if entries != ['0x00bc' + addr for addr in expected.split()]:
            raise ValueError('Review shader controller range: ' + begin)
        text = block(text, begin, end, '')
    return '#define FNV_X86_POINTER_ASSIGN\n' + text + '\n#include "fnv_win32_shader_controllers.inl"\n'
