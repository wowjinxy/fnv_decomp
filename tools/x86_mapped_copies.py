"""Win32 variant definitions with identical bodies, code and relocations."""
from hashlib import sha256

from x86_curve_owners import definition
from x86_doors import edit


# Pin the variant body so an independently changed implementation must
# be reviewed. Each corresponding mapped owner stays in the native build.
COPIES = {
    # 0x00c7d480 owned by actor_o2_variant.cpp
    'src/fallout/ai/actor_o2_variant_gs_nogs_variant.cpp': (
        'void FUN_00c7d480_cls::UpdateFields_00c7d480(',
        '6b3f085525b663f1ab6845c11563755a3984f6cc3f1ab023a322b8725f9b0eff'),
    # 0x00c7d480 owned by actor_o2_variant.cpp
    'src/fallout/ai/actor_o2_variant_od_oy_noo2_variant.cpp': (
        'void FUN_00c7d480_cls::UpdateFields_00c7d480(',
        '6b3f085525b663f1ab6845c11563755a3984f6cc3f1ab023a322b8725f9b0eff'),
    # 0x00593030 owned by bgstextureset.cpp
    'src/fallout_shared/bgstextureset_iso_variant.cpp': (
        'void Owner::BGSTextureSet_SetTexturePath(',
        '64d35ef24a33de945a092f914bf9e19bafe4f1129657a1c7bc29b35bfe34e64c'),
    # 0x0064a290 owned by nikeybasedinterpolator.cpp
    'src/gamebryo2.2/corelibs/nianimation/nikeybasedinterpolator_o2_variant.cpp': (
        'bool NiQuaternion::operator!=(',
        'b34ef0c9c50df1e859767692dfebdf6549124570bc9836f9d286bbcfcdf4d6fb'),
    # 0x00dbc640 owned by hkdataobjectnative.cpp
    'src/havok/common/serialize/data/native/hkdataobjectnative_gs_ehsc_nogs_noehsc_variant.cpp': (
        'FUN_00dbc640_class* FUN_00dbc640_class::FUN_00dbc640(',
        'd8b9777aae2feca39b37ec9b902ebadbb16f1027e650957981dc58c324c12879'),
    # 0x00e49290 owned by hkpconvexpiecemeshshape.cpp
    'src/havok/physics/collide/shape/deprecated/convexpiecemesh/hkpconvexpiecemeshshape_gs_ehsc_nogs_noehsc_variant.cpp': (
        'int FUN_00e49290_Class::hkpConvexPieceMeshShape_getCollisionFilterInfo(',
        '9389c98d229ea793557725e8724d884c6e2f79b5cfd65a72aa5184d7cb6f9458'),
    # 0x00e07040 owned by hkpmoppdefaultassembler.cpp
    'src/havok/physics/internal/collide/mopp/builder/assembler/hkpmoppdefaultassembler_gs_ehsc_nogs_noehsc_variant.cpp': (
        'int __stdcall hkpMoppDefaultAssembler_calcRescaleBits(S_00e07040_A*',
        '590e14d7579deb54f74407bbe0a1ce8093defcd11542f312ac17967623574122'),
    # 0x00e07040 owned by hkpmoppdefaultassembler.cpp
    'src/havok/physics/internal/collide/mopp/builder/assembler/hkpmoppdefaultassembler_rtm_variant.cpp': (
        'int __stdcall hkpMoppDefaultAssembler_calcRescaleBits(S_00e07040_A*',
        '590e14d7579deb54f74407bbe0a1ce8093defcd11542f312ac17967623574122'),
    # 0x0046ffd0 owned by blk_00460000_od.cpp
    'src/staging/blk_00460000_od_rtti_variant.cpp': (
        'void __thiscall FUN_0045d930_class::SetVtableAndProcessState_0046ffd0(',
        '9c33526ab3157f1d67a205987fd74a831c49d117edde821593fbf3ed6db386dd'),
    # 0x00d6ae50 owned by blk_00d60000_od_o2_nood_variant.cpp
    'src/staging/blk_00d60000_od_o2_nood_variant_rtm_variant.cpp': (
        'const char* getVtablehkpConstraintInstance(',
        '0a4e93f7acf1a78dab14f6fdbcd5969aea7547acf216eb7c6e345290dc152a3f'),
}


# Compiler-equivalent local helpers (including base ctors/dtors). The
# emitted vtable references and their targets agree with the owner.
HELPERS = (
    # Owner: niquattransform_h_unit.cpp
    ('src/gamebryo2.2/corelibs/nianimation/nilookatinterpolator.cpp',
     'inline bool NiQuatTransform::IsInvalid()',
     '7322f8c89fe9bc76d285babecbd30d71a61cf1d12e9b1c9dc1eb046796a87bc2'),
    # Owner: bgsprimitive.cpp
    ('src/gamebryo2.2/corelibs/nimain/nigeometrydata.cpp',
     '__declspec(noinline) inline bool NiColorA::operator!=(',
     'e10967c790f9a54fb5f8834bd5022f9e262b38359e375aa2786e16d0c589b4af'),
    # Owner: bsstrippsysdata.cpp
    ('src/gamebryo2.2/corelibs/niparticle/nipsysdata_o2_variant.cpp',
     'NiPSysData::NiPSysData() throw()',
     '73c41c43e310d47251df592d4cc3fcc262bdeb964a12e933c6ce48244618bac5'),
    # Owner: niskinpartition_decl_variant.cpp
    ('src/gamebryo2.2/corelibs/nimain/niskinpartition_noehsc_variant.cpp',
     'S_00a82050_Base::~S_00a82050_Base()',
     '889829ee2e9aa29ae325b7c800236b8b57e5f4569fc01c60b71ef4ac71e050d7'),
    # Owner: blk_00420000_od.cpp
    ('src/staging/blk_00420000_od_rtti_variant.cpp',
     'NavMeshArr::~NavMeshArr()',
     '5b93debc0995503298ffdf68faacca29c2ab3efaab451adfcb19feb08ef2c924'),
    # Owner: blk_00420000_od.cpp
    ('src/staging/blk_00420000_od_rtti_variant.cpp',
     'NiSpawnBase::NiSpawnBase()',
     'b6e02e1250b13c5d98950e684f8bf919937ef117c924f6a2dfefd4ae9e150c05'),
    # Owner: blk_006e0000_od.cpp
    ('src/staging/blk_006e0000_od_iso_variant.cpp',
     'FUN_006f4640::~FUN_006f4640()',
     '9efd0c774a2a20cce7768f67daefcb0b9bb713622c31d99f434b405e379cc03d'),
)


def mapped_copies(text, path):
    for variant, signature, digest in HELPERS:
        if variant == path:
            body = definition(text, signature)
            if sha256(body.encode()).hexdigest() != digest:
                raise ValueError(f'Changed local helper: {path}: {signature}')
            text = edit(text, body, '')
    if path in COPIES:
        signature, digest = COPIES[path]
        body = definition(text, signature)
        if sha256(body.encode()).hexdigest() != digest:
            raise ValueError(f'Changed variant definition: {path}: {signature}')
        return edit(text, body, '')
    return text
