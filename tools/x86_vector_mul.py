"""Route Win32 vector operations to the TESWaterListener out-of-line methods."""
import hashlib
import re

from x64_quat_normalize import VECTOR
from x86_curve_owners import definition
from x86_vector_owner import OWNER


# Only the audited overloads emitted by these units. Leave the float and
# intrinsic overloads and the ordinary header-defined vector multiply alone.
PREFIX = {
    'S': r'setMul4\((?:const hkSimdReal&|hkSimdRealParameter)',
    'B': r'setBroadcast\(',
}
COPIES = {
    'src/havok/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('S', '7f35e7752584a66d406151cf1ac19a52f2fd6467c2c01b1b21ae3337edfb7818'),
    'src/havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe_gs_ehsc_nogs_noehsc_variant.cpp': ('B', 'c6b28c8170c96cf3856f960db35fbcc25d139f41ddc0b22f689b3533994681f8'),
    'src/havok/animation/ragdoll/utils/hkaragdollutils.cpp': ('B', '1596888bba65ef2164bb2b34d72f3371233ddef3ebb5ff2182bce2cc8c9959ca'),
    'src/havok/common/base/math/matrix/hkmatrix4_gs_ehsc_nogs_noehsc_variant.cpp': ('SB', 'f2a0e6947cba4a98c67f8b2882f6f92e5542a5c6c52486b0c0432acd4a90e419'),
    'src/havok/common/base/math/matrix/hkmatrix4_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('S', '7f35e7752584a66d406151cf1ac19a52f2fd6467c2c01b1b21ae3337edfb7818'),
    'src/havok/common/base/math/swepttransform/hkswepttransformutil.cpp': ('S', '7f35e7752584a66d406151cf1ac19a52f2fd6467c2c01b1b21ae3337edfb7818'),
    'src/havok/common/internal/collide/tree/aabbtree/queryutils/hkaabbtreequeryutils.cpp': ('B', 'b62ac34eba154d2f61d3811b0fc1def2f51ec48b6dcbc2cfa7753829626a8402'),
    'src/havok/physics/collide/agent/compoundagent/bvtreestream/hkpbvtreestreamagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('S', '6f49e067b1e7b1b49354ff33c4060d9c13f9e16c2cac886427c7ab33d8817a97'),
    'src/havok/physics/collide/agent3/bvtree3/hkpbvtreeagent3_rtm_variant.cpp': ('S', '2c443fa232ff8f47f82bb1cafeab276b6bf6e17f9019a030759523204cc644a1'),
    'src/havok/physics/collide/agent3/machine/1n/hkpagent1nmachineprocess_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('SB', '8d5561b60f89066143f6e122a3f08c41ffef2669bb6779a4ea21d7697754682d'),
    'src/havok/physics/collide/agent3/machine/nn/hkpagentnnmachine_rtm_variant.cpp': ('S', '7f35e7752584a66d406151cf1ac19a52f2fd6467c2c01b1b21ae3337edfb7818'),
    'src/havok/physics/constraintsolver/constraint/chain/hkpchainbuildjacobian.cpp': ('B', 'e4fa992bb75f3d1a6e9856f39708d32f2f6aacddeee8393d6a74eb866405848f'),
    'src/havok/physics/constraintsolver/constraint/chain/hkppoweredchainsolverutil_gs_nogs_variant.cpp': ('B', '32c0076d122ecbd38d29890764744aacbc84e5e2f16f3236f3eb115820e02a5c'),
    'src/havok/physics/constraintsolver/constraint/contact/hkpsimplecontactconstraintinfo_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('B', 'fbf4e626b2a72cab0816ad86e8d01a62c5fc6090823ed893003816fac720c0b7'),
    'src/havok/physics/constraintsolver/solve/hkpsolver_gs_nogs_variant.cpp': ('SB', '2e9324c34034bbac46b3491e45eb4ca2281eb9374ed56084d7ec45bbe8755be0'),
    'src/havok/physics/dynamics/constraint/setup/hkpconstraintsolversetup_rtm_variant.cpp': ('S', '110871e8dbd522a0db0051a91651a2b048475e40e7e677cd2a498f7a6f42019b'),
    'src/havok/physics/dynamics/motion/rigid/hkpspheremotion.cpp': ('S', 'e899e2b7dea982de6dfd37ba9f66ee8c65cb26e8bdde1b741f43ac936376509c'),
    'src/havok/physics/dynamics/motion/util/hkprigidmotionutil_rtm_variant.cpp': ('S', '7f35e7752584a66d406151cf1ac19a52f2fd6467c2c01b1b21ae3337edfb7818'),
    'src/havok/physics/internal/collide/gjk/continuous/hkpcontinuousgsk_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('SB', '10b7cae58e42a58828393b2e4ed7b48ec67625d8317395f38eb6f3d6c5a43a29'),
    'src/havok/physics/internal/collide/gjk/continuous/hkpcontinuousgsk_gs_nogs_variant_rtm_variant.cpp': ('SB', 'a16652f6beb3cc3bfc111b2b17a819ad2c79a3b77d376b3a5736114a0fff3122'),
    'src/havok/physics/utilities/actions/motor/hkpmotoraction_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('S', 'e899e2b7dea982de6dfd37ba9f66ee8c65cb26e8bdde1b741f43ac936376509c'),
    'src/havok/physics/utilities/visualdebugger/viewer/dynamics/constraint/drawer/hkphingelimitsdrawer_ehsc_noehsc_variant_rtm_variant.cpp': ('S', '2c443fa232ff8f47f82bb1cafeab276b6bf6e17f9019a030759523204cc644a1'),
    'src/havok/physics/utilities/visualdebugger/viewer/vehicle/hkpvehicleviewer_ehsc_noehsc_variant_rtm_variant.cpp': ('SB', 'aa86a9d5e4e0b49c3691a681248d6a5bf8b6b67e64b86b0f7c7db7093c77ae70'),
    'src/staging/blk_00ce0000_o2_gs_nogs_variant_rtm_variant.cpp': ('SB', 'a70e4307dbd7cc5e298d9cf738efb66307b03012d74058b6d0dcf892bd6a2536'),
    'src/staging/blk_00d60000_o2_rtm_variant.cpp': ('S', '2c443fa232ff8f47f82bb1cafeab276b6bf6e17f9019a030759523204cc644a1'),
    'src/staging/blk_00e40000_o2_gs_nogs_variant_rtm_variant.cpp': ('SB', '9aa83726be27db76d628d5effba6ef17cf594bea517dfd8ba2609ce9efb17966'),
    'src/staging/blk_00e60000_o2_rtm_variant.cpp': ('S', '2c443fa232ff8f47f82bb1cafeab276b6bf6e17f9019a030759523204cc644a1'),
}
INCLUDE = '#include "fnv_win32_scalar_packet.h"'


def vector_mul(text, path):
    # 00630CE0 matches the inline definition in hkVector4.h. Both units
    # must use that header instead of competing with its other consumers.
    if path == 'src/fallout/ai/actor_o2_gs_nood_nogs_variant.cpp' or path.rsplit('/', 1)[-1] == OWNER:
        sig, = re.findall(r'^(?:__forceinline )?void hkVector4::setMul4\(const hkVector4&', text, re.M)
        body = definition(text, sig)
        if ''.join(body.split('{', 1)[1].split()) != 'm_vComponents=_mm_mul_ps(a.m_vComponents,b.m_vComponents);}':
            raise ValueError('Recheck vector multiply in ' + path)
        guard, = re.findall(r'^#define FNV64_HKVECTOR4_OWN_SETMUL4_consthkVector4_consthkVector4\b.*', text, re.M)
        text = text.replace(guard, '', 1).replace(body, '\n' * body.count('\n'), 1)
    if path == VECTOR:
        decl = definition(text, 'struct S00561240_Vector\n') + ';'
        return text.replace(decl, INCLUDE, 1)
    if path.rsplit('/', 1)[-1] == OWNER:
        decl = definition(text, 'class S00630ae0_Source\n') + ';'
        old = 'reinterpret_cast<const S00630ae0_Source&>(r).hkSimdReal_broadcast().m_vComponents'
        if text.count(old) != 1:
            raise ValueError('Unexpected scalar multiply implementation')
        # 00630AE0 broadcasts lane zero via 00561240 before writing the output.
        return text.replace(decl, INCLUDE, 1).replace(
            'm_vComponents = _mm_mul_ps(' + old + ', x.m_vComponents);',
            'S00561240_Vector source{r.m_vValue}, scale;\n'
            '    source.hkSimdReal_broadcast(&scale);\n'
            '    m_vComponents = _mm_mul_ps(scale.m_vComponents, x.m_vComponents);')
    if path not in COPIES:
        return text
    kinds, expected = COPIES[path]
    copies = []
    for kind in kinds:
        sig, = re.findall(r'^(?:__forceinline|inline) void hkVector4::' + PREFIX[kind], text, re.M)
        copies.append(definition(text, sig))
    if hashlib.sha256('\n'.join(copies).encode()).hexdigest() != expected:
        raise ValueError('Recheck vector operations in ' + path)
    for body in copies:
        text = text.replace(body, '\n' * body.count('\n'), 1)
    return text
