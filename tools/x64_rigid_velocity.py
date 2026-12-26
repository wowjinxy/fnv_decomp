"""Win32 borrowed rigid-body velocities and the four-lane setter comparison."""

from x64_startup_tasks import replace_region


def _replace(source, old, new, count=1):
    if source.count(old) != count:
        raise ValueError(f'Review rigid-body call: {old}')
    return source.replace(old, new)


def port_rigid_velocity(source, path):
    header = '#include "fnv_win32_rigid_velocity.h"\n'
    if path == 'src/bshavok/bhkcollisionobject_h_unit_o2_nood_variant_rtm_variant.cpp':
        header = '#include "fnv_win32_rigid_velocity.inl"\n'
        source = replace_region(source, '// src: COMMUNITY 0x00560e10', '// @fnv 0x00c65b00', '''
static_assert(offsetof(Body, data) == 8);
static_assert(offsetof(MotionData, linearVelocity) == 0x1b0);
static_assert(offsetof(MotionData, angularVelocity) == 0x1c0);
''')
        source = _replace(source, 'extern hkVector4 DAT_01267e30;', '')
        source = _replace(source, 'DAT_01267e30.quad', '::DAT_01267e30', 2)
        for lane, suffix in [('Linear', '_00560d80'), ('Angular', '')]:
            source = _replace(source, f'b->bhkRigidBody_Get{lane}Velocity{suffix}()',
                              f'static_cast<const hkVector4*>(FnvHavok::{lane.lower()}Velocity(b))')
            address = '00561690' if lane == 'Linear' else '005617c0'
            setter = f'b->bhkRigidBody_Set{lane}Velocity_{address}'
            source = _replace(source, setter + '(&DAT_01267e30);', setter + '(&FnvHavok::zeroView<hkVector4>());')
    elif path == 'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp':
        source = replace_region(source, 'extern P064Quad probe_vectors[16];', 'namespace P064Intrinsics {')
        source = replace_region(source, '// These velocity helpers are not declared', 'struct QueuedShape\n')
        source = replace_region(source, '// src: COMMUNITY 0x00560e10', 'using ::_mm_set_ps1;')
        source = _replace(source, 'bhkRigidBody_GetLinearVelocity_00560d80(body)', 'FnvHavok::linearVelocity(body)')
        source = _replace(source, 'bhkRigidBody_GetAngularVelocity(body)', 'FnvHavok::angularVelocity(body)')
    elif path == 'src/fallout_shared/tesobjectrefr.cpp':
        source = replace_region(source, 'namespace fnv_00560d80 {', 'template <class T> class BSSimpleList;')
        source = replace_region(source, 'int __fastcall hkpMotion_getTransform(void* pThis);', '// pdb: class Modifier,')
        source = replace_region(source, 'struct Inner560\n', 'namespace fnv_00561b40 {')
        source = replace_region(source, 'void* bhkRigidBody_GetAngularVelocity();\nstruct FUN_00560de0_class',
                                'namespace fnv_00569080 {')
        source = _replace(source, '        activate_00c9c1d0();',
                          '        reinterpret_cast<hkpEntity*>(this)->activate_00c9c1d0();')
        source = _replace(source, '        this->activate_00c9c1d0();',
                          '        reinterpret_cast<hkpEntity*>(this)->activate_00c9c1d0();')
        source = _replace(source, '    void __thiscall activate_00c9c1d0();\n', '', 2)
        source = _replace(source, 'context->hkVector4_equals4(hkpRigidBody_getLinearVelocity(DAT_01017d00))',
                          'FnvHavok::equalLanes(context, 0, FnvHavok::nativeLinearVelocity(this), DAT_01017d00)')
        source = _replace(source, 'newVel->hkVector4_equals4(this->hkpRigidBody_getAngularVelocity(DAT_01017d00))',
                          'FnvHavok::equalLanes(newVel, 0, FnvHavok::nativeAngularVelocity(this), DAT_01017d00)')
        # 009D9F40 is the embedded motion object, not a combat timer.
        source = _replace(source, 'CombatGroup_GetLastSearchAreaUpdateTimer()->Dispatch(context);',
                          'reinterpret_cast<VirtualDispatcher*>(reinterpret_cast<char*>(this) + 0xe0)->Dispatch(context);')
        source = _replace(source, '((FUN_009d9f40_Virtual*)this->CombatGroup_GetLastSearchAreaUpdateTimer())->vf44(newVel);',
                          'reinterpret_cast<FUN_009d9f40_Virtual*>(reinterpret_cast<char*>(this) + 0xe0)->vf44(newVel);')
    elif path == 'src/fallout_shared/tesobjectrefr_o2_variant_od_oy_noo2_variant.cpp':
        source = replace_region(source, 'class S00561730_Comparison\n', 'class S005620e0_Vector\n')
        source = _replace(source, 'hkVector4 kPos(*pkBody->GetPosition());',
                          'hkVector4 kPos(*static_cast<const hkVector4*>(FnvHavok::linearVelocity(pkBody)));')
        source = _replace(source, 'kPos.equals4(*static_cast<const hkVector4*>(hkVector4_getZero()), 0.001f)',
                          'FnvHavok::equalXYZ(&kPos, 0, hkVector4_getZero(), 0.001f)')
    elif path == 'src/fallout/ai/mobileobject.cpp':
        source = _replace(source, 'bhkCharacterController_GetSupportNormal(pcon)->hkVector4_equals4(hkVector4_getZero(), 0.001f)',
                          'FnvHavok::equalLanes(bhkCharacterController_GetSupportNormal(pcon), 0, hkVector4_getZero(), 0.001f)')
    elif path == 'src/fallout/ai/actor_o2_variant_od_oy_noo2_variant.cpp':
        source = _replace(source, 'pkBody->GetLinearVelocityVector()', 'FnvHavok::nativeLinearVelocity(pkBody)')
    elif path == 'src/fallout/ai/combat/grenadeprojectile_o2_variant_od_oy_noo2_variant.cpp':
        source = _replace(source, 'pkObject->GetLinearVelocity()', 'const_cast<void*>(FnvHavok::linearVelocity(pkObject))')
    elif path == 'src/fallout/ai/mobileobject_o2_variant_od_oy_noo2_variant.cpp':
        source = _replace(source, 'e->bhkRigidBody_GetLinearVelocity_00560d80()', 'const_cast<void*>(FnvHavok::linearVelocity(e))')
    elif path == 'src/fallout/ai/playercharacter_o2_variant_od_oy_noo2_variant.cpp':
        source = _replace(source, 'v.SetRotated(bodyProc->GetRot());',
                          'v.SetRotated(const_cast<void*>(FnvHavok::linearVelocity(bodyProc)));')
    elif path == 'src/fallout_shared/havok/teshavokutilities.cpp':
        source = _replace(source, 'state->hkpRigidBody_getLinearVelocity()', 'reinterpret_cast<int>(FnvHavok::nativeLinearVelocity(state))')
    elif path == 'src/fallout_shared/havok/teswaterlistener_o2_variant_od_noo2_variant.cpp':
        for lane, count in [('Linear', 2), ('Angular', 1)]:
            source = _replace(source, f'phkBody->hkpRigidBody_get{lane}Velocity()',
                              f'static_cast<const PhysicsVector*>(FnvHavok::native{lane}Velocity(phkBody))', count)
    elif path == 'src/fallout_shared/speedtree/bstreenode_o2_variant_od_oy_noo2_variant.cpp':
        source = _replace(source, 'xFUN_00560dc0(PB)', 'static_cast<const xVec4*>(FnvHavok::nativeLinearVelocity(PB))')
        source = _replace(source, 'PB->hkpRigidBody_getAngularVelocity()', 'static_cast<const xVec4*>(FnvHavok::nativeAngularVelocity(PB))')
    elif path == 'src/staging/blk_00560000_od.cpp':
        header = '#include "fnv_win32_rigid_point.h"\n'
        source = replace_region(source, 'void __cdecl SetNiPoint3FromHkVector4(hkVector4 const&, void*);',
                                'struct ReferenceFlags : TESObjectREFR', '''
#include "fnv_win32_rigid_point.inl"
void bhkRigidBody::bhkRigidBody_GetLinearVelocity(NiPoint3& out)
{
    FnvHavok::readLinearPoint(this, 0, out);
}

void bhkRigidBody::bhkRigidBody_GetAngularVelocityNi(NiPoint3& out)
{
    FnvHavok::readAngularPoint(this, 0, out);
}

''')
    elif path == 'src/fallout_shared/havok/teswaterlistener.cpp':
        header = '#include "fnv_win32_rigid_point.h"\n'
        source = _replace(source, 'apBody->bhkRigidBody_GetLinearVelocity(vel);',
                          'FnvHavok::readLinearPoint(apBody, 0, vel);')
    elif path == 'src/staging/blk_009a0000_od.cpp':
        header = '#include "fnv_win32_rigid_point.h"\n'
        source = _replace(source, 'pCollisionEntry->bhkRigidBody_GetLinearVelocity(kMotionVelocity);', '''{
            NiPoint3 velocity;
            FnvHavok::readLinearPoint(pCollisionEntry, 0, velocity);
            kMotionVelocity = { velocity.x, velocity.y, velocity.z };
        }''')
    elif path == 'src/staging/blk_00620000_o2_od_oy_noo2_variant.cpp':
        source = _replace(source, 'pkRef->GetPosition()', 'FnvHavok::nativeLinearVelocity(pkRef)')
        source = _replace(source, 'other->bhkRigidBody_GetLinearVelocity_00560d80()',
                          'static_cast<const hkVector4*>(FnvHavok::linearVelocity(other))')
        source = _replace(source, 'kWorldPosition.add4(pkBody->GetPosition());',
                          'kWorldPosition.add4(*static_cast<const hkVector4*>(FnvHavok::linearVelocity(pkBody)));')
        source = _replace(source, 'pkWorldObject->bhkRigidBody_GetAngularVelocity()', 'FnvHavok::angularVelocity(pkWorldObject)')
    else:
        return source
    return header + source
