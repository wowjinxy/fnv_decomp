"""Win32 character position and vertical distance (00C6E300, 00C70550)."""

from x64_startup_tasks import replace_region


def port_controller_position(source, path):
    header = '#include "fnv_win32_controller_position.h"\n'
    if path == 'src/havok/common/base/math/vector/hkvector4.cpp':
        # Preserve the original member and the two calls local to its TU.
        return header + source + '''
void FnvCharacter::PositionView::writePosition(void* out)
{
    static_assert(sizeof(Vec4) == sizeof(__m128));
    reinterpret_cast<bhkCharacterController*>(this)->SubtractVectors(reinterpret_cast<Vec4*>(out));
}
'''
    if path == 'src/staging/blk_00c60000_od_o2_nood_variant.cpp':
        source = replace_region(source, 'struct S00c70550_Point3\n', '#pragma strict_gs_check(pop)', '''
#include "fnv_win32_fall_state.h"
NiPoint3& __cdecl SetNiPoint3FromHkVector4(NiPoint3&, const hkVector4&);
#pragma strict_gs_check(push, on)
// @fnv 0x00c70550
float FnvCharacter::PositionView::fallDistance()
{
    const auto* state = reinterpret_cast<const FallStateView*>(this);
    if (state->startHeight == 0.0f)
        return 0.0f;
    hkVector4 pos;
    position(&pos.m_vComponents);
    NiPoint3 point;
    SetNiPoint3FromHkVector4(point, pos);
    return state->startHeight - point.z;
}
''')
        return header + source
    if path == 'src/fallout/ai/actor.cpp':
        source = source.replace('    float bhkCharacterController_GetFallDistance();', '')
        return header + source.replace('hit->bhkCharacterController_GetFallDistance()',
                                       'reinterpret_cast<FnvCharacter::PositionView*>(hit)->fallDistance()')
    if path == 'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp':
        source = source.replace('struct S00cd3fb0_FUN_00c70550_class { float bhkCharacterController_GetFallDistance(); };', '')
        source = source.replace('((S00cd3fb0_FUN_00c70550_class*)arInput)->bhkCharacterController_GetFallDistance()',
                                'reinterpret_cast<FnvCharacter::PositionView*>(arInput)->fallDistance()')
        source = source.replace('struct S00cd3fb0_FUN_00c6e300_class { void SubtractVectors(LocalM128*); };', '')
        source = source.replace('void SubtractVectors(LocalM128*);', '').replace('void SubtractVectors(LocalM128* arPos);', '')
        source = source.replace('((S00cd3fb0_FUN_00c6e300_class*)arInput)->SubtractVectors(&v);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(arInput)->position(&v);')
        source = source.replace('arInput->SubtractVectors(reinterpret_cast<LocalM128*>(&amount));',
                                'reinterpret_cast<FnvCharacter::PositionView*>(arInput)->position(&amount);')
        source = source.replace('arInput->SubtractVectors(&reciprocal.v);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(arInput)->position(&reciprocal.v);')
        expected = 3
    elif path == 'src/staging/blk_00cc0000_o2_rtm_variant.cpp':
        source = source.replace('    void SubtractVectors(GroundVector* arPos);', '')
        source = source.replace('arInput->SubtractVectors(&position);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(arInput)->position(&position);')
        expected = 1
    elif path == 'src/fallout/ai/mobileobject_o2_variant_rtm_variant.cpp':
        source = source.replace('    void SubtractVectors(S00c73170_Vec*);', '')
        source = source.replace('self->SubtractVectors(&position);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(self)->position(&position);')
        expected = 1
    elif path == 'src/staging/blk_00800000_o2_od_oy_noo2_variant.cpp':
        source = source.replace('    void SubtractVectors(hkVector4& arPos);', '')
        source = source.replace('SubtractVectors(kVector);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(this)->position(&kVector.m_vComponents);')
        expected = 1
    elif path == 'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp':
        # The object interaction callback gets the secondary base.
        # The constraints callback is already a ParentC member: no
        # second adjustment to the compiler-provided complete object.
        source = source.replace('    void getPosition(LocalM128*);', '')
        source = source.replace('    void SubtractVectors(Vec4C*);', '')
        source = source.replace('    void SubtractVectors(hkVector4& arPos);', '')
        source = source.replace(
            '(this->*static_cast<void (Controller::*)(LocalM128*)>(&Owner::getPosition))(reinterpret_cast<LocalM128*>(deltaStorage));',
            '''static_assert(sizeof(Prefix) == 0x410);
            auto* full = static_cast<Owner*>(this);
            reinterpret_cast<FnvCharacter::PositionView*>(full)->position(reinterpret_cast<LocalM128*>(deltaStorage));''')
        source = source.replace('SubtractVectors(&transformBody);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(owner)->position(&transformBody.value);')
        source = source.replace('SubtractVectors(pos);',
                                'reinterpret_cast<FnvCharacter::PositionView*>(this)->position(&pos.m_vComponents);')
        expected = 4
    else:
        return source
    if source.count('->position(') != expected:
        raise ValueError(f'Unexpected controller position calls in {path}')
    return header + source
