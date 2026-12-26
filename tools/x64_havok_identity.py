"""Win32 identity quaternion: PC FBDE20 interleaves 0,0,0,1."""

from x64_startup_tasks import replace_region


def port_havok_identity(source, path):
    header = '#include "fnv_win32_havok_identity.h"\n'
    if path == 'src/bshavok/bhkrigidbody_h_unit.cpp':
        return '#include "fnv_win32_havok_identity.inl"\n' + source
    if path == 'src/bshavok/bhkrigidbody_worker_decls.h':
        return source.replace('extern __declspec(align(16)) float DAT_012683b0;', header)
    if path == 'src/bshavok/bhkrigidbody.h':
        return source.replace('return *(__m128*)&DAT_012683b0;', 'return FnvHavok::identity;')
    if path == 'src/staging/blk_00620000_od.cpp':
        return replace_region(source, 'extern int DAT_012683b0;', 'struct NiTriBasedGeom;', header + '''
// @fnv 0x0062aad0
const hkQuaternion& __cdecl FnvHavok::identityRotation()
{
    return reinterpret_cast<const hkQuaternion&>(identity);
}

''')
    if path == 'src/staging/blk_00620000_o2_od_oy_noo2_variant.cpp':
        old = 'reinterpret_cast<const hkQuaternion&>(hkQuaternion_getIdentity())'
        if source.count(old) != 2:
            raise ValueError('Expected both arrow target transforms')
        source = source.replace('const hkQuaternionV& __cdecl hkQuaternion_getIdentity();', '')
        return header + source.replace(old, 'FnvHavok::identityRotation()')
    if path == 'src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.cpp':
        return header + source.replace('extern const hkQuaternion g_kIdentityQuaternion;\nreturn g_kIdentityQuaternion;',
                                       'static_assert(sizeof(hkQuaternion) == sizeof(FnvHavok::identity));\n'
                                       'return reinterpret_cast<const hkQuaternion&>(FnvHavok::identity);')
    if path == 'src/havok/common/visualize/shape/hkdisplaysphere.cpp':
        source = source.replace('extern float DAT_012683b0;', '')
    elif path == 'src/havok/physics/dynamics/constraint/chain/powered/hkppoweredchaindata.cpp':
        source = source.replace('extern const __m128 DAT_012683b0;', '')
    elif path == 'src/staging/blk_00c60000_o2.cpp':
        source = source.replace('extern float DAT_012683b0;', '').replace('extern "C" __m128 DAT_012683b0;', '')
    elif path == 'src/staging/blk_00cc0000_o2.cpp':
        source = source.replace('extern "C" float DAT_012683b0[4];', '')
        source = source.replace(': DAT_012683b0;', ': FnvHavok::identity.m128_f32;')
        for index, suffix in enumerate('048c'):
            name = 'DAT_012683b' + suffix
            source = source.replace(f'extern "C" float {name};', '')
            source = source.replace(f'= {name};', f'= FnvHavok::identity.m128_f32[{index}];')
    else:
        return source
    return header + source.replace('DAT_012683b0', 'FnvHavok::identity')
