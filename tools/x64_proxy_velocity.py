"""Native Win32 reads of the vector embedded at character proxy +10h."""

from x64_startup_tasks import replace_region


def port_proxy_velocity(source, path):
    if path == 'src/bshavok/bhkcollisionobject_h_unit_o2_variant.cpp':
        # 00C65EF0 uses the rigid body's +1B0 vector, not proxy +10.
        source = replace_region(source, 'void __cdecl SetNiPoint3FromHkVector4(void*, hkVector4 const&);',
                                '// @fnv 0x00c65ef0', '''NiPoint3& __cdecl SetNiPoint3FromHkVector4(NiPoint3&, const hkVector4&);
extern __m128 DAT_01267e30;
''')
        return source.replace('SetNiPoint3FromHkVector4(a1, *r);',
                              'SetNiPoint3FromHkVector4(*static_cast<NiPoint3*>(a1), *r);')
    if path == 'src/fallout/ai/highprocess.cpp':
        # A nullable wrapper (004AE750) and a vector at +20h (00891170).
        # Keep the fastcall entry nullable; no call through a null this.
        source = replace_region(source, 'struct S5620\n', '// If the +0x434 pointer', '''
void* __cdecl hkVector4_getZero();
// @fnv 0x008e5670
static const hkVector4& __fastcall boxHalfExtents(const void* wrapper)
{
    auto* box = wrapper ? FnvHavok::borrowed<const unsigned char>(wrapper) : nullptr;
    return box ? *reinterpret_cast<const hkVector4*>(box + 0x20)
               : *static_cast<const hkVector4*>(hkVector4_getZero());
}

struct S5620 { NiPoint3 GetNiPoint3(); };
// @fnv 0x008e5620
NiPoint3 S5620::GetNiPoint3()
{
    NiPoint3 k;
    return SetNiPoint3FromHkVector4(k, boxHalfExtents(this));
}

''')
        return '#include "fnv_win32_havok_object.h"\n' + source
    if path == 'src/staging/blk_00440000_o2_od_oy_noo2_variant.cpp':
        return replace_region(source, 'struct Holder\n{\n    __m128 value;',
                              'class S00458900_Comparison\n', '#include "fnv_win32_havok_component.inl"\n\n')
    header = '#include "fnv_win32_proxy_position.h"\n'
    if path == 'src/fallout/ai/actor.cpp':
        source = replace_region(source, 'struct ProxyHolder\n{\n    char const* hkpCharacterProxy_getLinearVelocity();',
                                'struct HolderFUN\n', '''class hkVector4;
NiPoint3& __cdecl SetNiPoint3FromHkVector4(NiPoint3&, const hkVector4&);
''')
        source = replace_region(source, '    auto* ppack = FnvHavok::borrowed<ProxyHolder>(this);',
                                '\n}\n', '''    if (auto* proxy = FnvHavok::borrowed<FnvCharacter::ProxyPosition>(this)) {
        FnvCharacter::markRead(this);
        const auto* velocity = reinterpret_cast<const hkVector4*>(proxy->linearVelocity());
        SetNiPoint3FromHkVector4(*static_cast<NiPoint3*>(arVel), *velocity);
        FnvCharacter::markRead(this);
    }''')
        return header + source
    if path == 'src/fallout/magic/bhkcharacterlistenerspell.cpp':
        source = replace_region(source, 'const char* __cdecl hkVector4_getZero();', 'struct Holder00807080\n',
                                'void* __cdecl hkVector4_getZero();\n')
        source = replace_region(source, '// Looks up a proxy holder via GetReferenceFlags;', '// @fnv 0x00807080')
        source = replace_region(source, '    ProxyHolder* pProxy = FnvHavok::borrowed<ProxyHolder>(this);',
                                '    return pResult;', '''    auto* proxy = FnvHavok::borrowed<FnvCharacter::ProxyPosition>(this);
    const char* pResult = static_cast<const char*>(hkVector4_getZero());
    if (proxy) {
        FnvCharacter::markRead(this);
        pResult = proxy->linearVelocity();
        FnvCharacter::markRead(this);
    }
''')
        return header + source
    if path == 'src/staging/blk_00ca0000_o2.cpp':
        source = replace_region(source, 'struct FnvCpu_FUN_00cac950_CpuObject\n', 'struct FUN_00CAFEC0_This\n', '''
// @fnv 0x00cac950
const char* FnvCharacter::ProxyPosition::linearVelocity() const
{
    return reinterpret_cast<const char*>(this) + 0x10;
}

''')
        receivers = ('((ProxyHolder*)pkProxy2)',)
    elif path == 'src/fallout/ai/playercharacter_o2_variant_rtm_variant.cpp':
        source = source.replace('    const ParticleVectorLocal_00c6f500* hkpCharacterProxy_getLinearVelocity();', '')
        source = source.replace('*source->hkpCharacterProxy_getLinearVelocity()',
                                '*reinterpret_cast<const ParticleVectorLocal_00c6f500*>(source->hkpCharacterProxy_getLinearVelocity())')
        receivers = ('source',)
    elif path == 'src/staging/blk_00c60000_od_o2_nood_variant.cpp':
        receivers = ('apProxy', 'apOtherProxy')
    elif path in ('src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp',
                  'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp'):
        receivers = ('proxy',)
    else:
        return source
    source = source.replace('const char* hkpCharacterProxy_getLinearVelocity();', '')
    for receiver in receivers:
        old = f'{receiver}->hkpCharacterProxy_getLinearVelocity()'
        if source.count(old) != 1:
            raise ValueError(f'Unexpected velocity reads on {receiver} in {path}')
        source = source.replace(old, f'reinterpret_cast<const FnvCharacter::ProxyPosition*>({receiver})->linearVelocity()')
    if 'hkpCharacterProxy_getLinearVelocity(' in source:
        raise ValueError(f'Unaccounted velocity read in {path}')
    return header + source
