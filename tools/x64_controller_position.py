"""Win32 character position and vertical distance (00C6E300, 00C70550)."""

from x64_startup_tasks import replace_region


def port_proxy_readers(source, path):
    if path == 'src/staging/blk_00440000_od.cpp':
        # Only the no-argument 00458B20; the other overload is unrelated.
        return source.replace('extern int DAT_01267e30;\n// @fnv 0x00458b20',
                              'extern __m128 DAT_01267e30;\n// @fnv 0x00458b20')
    if path == 'src/fallout/ai/mobileobject_o2_variant_rtm_variant.cpp':
        source = source.replace('    S00c73170_Vec* hkpCharacterProxy_getPosition();', '')
        source = source.replace('S00c73170_Vec position=*target->hkpCharacterProxy_getPosition();',
                                '''S00c73170_Vec position;
            static_assert(sizeof(position) == 16);
            std::memcpy(&position.m_vComponents, reinterpret_cast<const FnvCharacter::ProxyPosition*>(target)->get(), 16);''')
    elif path == 'src/fallout/ai/movement/detailedactorpathhandler.cpp':
        # 00620B80 -> 0044DDC0 reads +8. The two calls around the
        # position read are slot 37 dispatches, not queries for RTTI.
        source = replace_region(source, 'int __fastcall GetReferenceFlags(void*);\nstruct FUN_00cac910_shell',
                                '// @fnv 0x00621a40')
        source = replace_region(source, '    int code;\n    void* result;\n    code = GetReferenceFlags(this);',
                                '    return result;\n}', '''    const FnvCharacter::ProxyPosition* proxy;
    std::memcpy(&proxy, reinterpret_cast<const char*>(this) + 8, sizeof(proxy));
    void* result = hkVector4_getZero();
    if (proxy) {
        FnvCharacter::markRead(this);
        result = const_cast<void*>(proxy->get());
        FnvCharacter::markRead(this);
    }
''')
    elif path == 'src/havok/physics/dynamics/world/hkpworld.cpp':
        # 00C6D43D..44B discards the returned pointer without loading
        # any coordinates. Only the two callbacks and lookup occur.
        source = replace_region(source, 'union __declspec(align(16)) PositionQuad {', 'struct ActionObj {')
        source = source.replace('    const SavedPosition& __thiscall hkpCharacterProxy_getPosition();', '')
        source = replace_region(source, 'extern const SavedPosition zeroPosition;', '    bool __thiscall bhkCharacterController_SetShape(', '''
struct HostClass : NiObject {
    FUN_00cac910_shell* unk08;
''')
        source = source.replace('SavedPosition position(getPosition());', '''static_assert(offsetof(HostClass, unk08) == 8);
                if (auto* proxy = reinterpret_cast<const FnvCharacter::ProxyPosition*>(unk08)) {
                    FnvCharacter::markRead(this);
                    proxy->get();
                    FnvCharacter::markRead(this);
                }''')
    elif path.endswith('/characterproxy/hkpcharacterproxy_ehsc_noehsc_variant.cpp'):
        source = source.replace('const PVec& hkpCharacterProxy_getPosition() const throw();', '')
        source = source.replace('PVec position=hkpCharacterProxy_getPosition();', '''PVec position;
    LocalM128 initial;
    static_assert(sizeof(initial) == 16);
    std::memcpy(&initial, reinterpret_cast<const FnvCharacter::ProxyPosition*>(this)->get(), sizeof(initial));
    position = initial;''')
    elif path == 'src/staging/blk_00ca0000_o2.cpp':
        source = source.replace('    void* hkpCharacterProxy_getPosition();', '')
        source = source.replace('pvSrc = pkProxy->hkpCharacterProxy_getPosition();',
                                'pvSrc = reinterpret_cast<const FnvCharacter::ProxyPosition*>(pkProxy)->get();')
    else:
        return source
    if source.count('FnvCharacter::ProxyPosition') != 1:
        raise ValueError(f'Unexpected proxy position reader in {path}')
    return '#include "fnv_win32_proxy_position.h"\n#include <cstring>\n' + source


def port_controller_position(source, path):
    source = port_proxy_readers(source, path)
    header = '#include "fnv_win32_controller_position.h"\n'
    proxy = '#include "fnv_win32_proxy_position.h"\n'
    if path.endswith('/characterproxy/hkpcharacterproxy.cpp'):
        source = replace_region(source, 'struct CpuScalar {\n', 'extern float DAT_0101e2bc;', '''
// @fnv 0x00cac910
const void* FnvCharacter::ProxyPosition::get() const
{
    return phantom->transform + 0x30;
}

''')
        return proxy + source.replace('// @fnv 0x00cac9a0', '''
static_assert(offsetof(hkpCharacterProxy, m_shapePhantom) == 0x30);
const hkVector4& hkpCharacterProxy::getPosition() const
{
    return *static_cast<const hkVector4*>(reinterpret_cast<const FnvCharacter::ProxyPosition*>(this)->get());
}
// @fnv 0x00cac9a0''')
    if path == 'src/staging/blk_00c80000_o2.cpp':
        return proxy + source.replace('    void bhkCharacterProxy_MarkRead();\n};\n// @fnv 0x00c89720',
                                      '};\n// @fnv 0x00c89720').replace(
            'void FnvCpu_FUN_00c89720_CpuInterface::bhkCharacterProxy_MarkRead()\n{\n    Invoke();',
            'void __fastcall FnvCharacter::markRead(void* controller)\n{\n'
            '    static_cast<FnvCpu_FUN_00c89720_CpuInterface*>(controller)->Invoke();')
    if path == 'src/havok/common/base/math/vector/hkvector4.cpp':
        return header + replace_region(source, 'extern __m128 DAT_01267e30;', 'struct __declspec(align(16)) CastVector', '''
#include "fnv_win32_proxy_position.inl"
// @fnv 0x00c6e300
void bhkCharacterController::SubtractVectors(Vec4* arPos)
{
    static_assert(sizeof(Vec4) == sizeof(__m128));
    reinterpret_cast<FnvCharacter::PositionView*>(this)->position(reinterpret_cast<__m128*>(arPos));
}

''')
    if path == 'src/staging/blk_00c60000_od_o2_nood_variant.cpp':
        source = source.replace('    void* bhkCharacterProxy_MarkRead();', '')
        source = source.replace('    void* hkpCharacterProxy_getPosition();', '')
        source = source.replace('                bhkCharacterProxy_MarkRead();', '                FnvCharacter::markRead(this);')
        source = source.replace('n->hkpCharacterProxy_getPosition();', 'reinterpret_cast<FnvCharacter::ProxyPosition*>(n)->get();')
        header += proxy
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
        header += proxy
        source = source.replace('    const void* bhkCharacterProxy_MarkRead();', '')
        source = source.replace('arInput->bhkCharacterProxy_MarkRead();', 'FnvCharacter::markRead(arInput);')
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
        header += proxy
        source = source.replace('    void bhkCharacterProxy_MarkRead();', '')
        source = source.replace('    __m128* hkpCharacterProxy_getPosition();', '')
        source = source.replace('arInput->bhkCharacterProxy_MarkRead();', 'FnvCharacter::markRead(arInput);')
        source = source.replace('__m128* parent = (__m128*)&DAT_01267e30;', 'const __m128* parent = (const __m128*)&DAT_01267e30;')
        source = source.replace('parentObject->hkpCharacterProxy_getPosition()',
                                'static_cast<const __m128*>(reinterpret_cast<FnvCharacter::ProxyPosition*>(parentObject)->get())')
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
