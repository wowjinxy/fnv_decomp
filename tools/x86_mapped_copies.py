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


def mapped_copies(text, path):
    if path in COPIES:
        signature, digest = COPIES[path]
        body = definition(text, signature)
        if sha256(body.encode()).hexdigest() != digest:
            raise ValueError(f'Changed variant definition: {path}: {signature}')
        return edit(text, body, '')
    return text
