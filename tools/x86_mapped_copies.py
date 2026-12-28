"""Win32 variant definitions with identical bodies, code and relocations."""
from hashlib import sha256

from x86_curve_owners import definition
from x86_doors import edit


# Pin the variant body so an independently changed implementation must
# be reviewed. Each corresponding mapped owner stays in the native build.
COPIES = {
    # retained in hkgpmesh.cpp
    'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh_ehsc_noehsc_variant.cpp': (
        'FUN_00e21e30::FUN_00e21e30()',
        'ef82e0e22b1b75eff5ba39312dba1dbb86e10c2829bb9fd017c3c09077dc8ca4'),
    # retained in hkgpmesh.cpp
    'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh_ehsc_noehsc_variant_rtm_variant.cpp': (
        'FUN_00e21e30::FUN_00e21e30()',
        'ef82e0e22b1b75eff5ba39312dba1dbb86e10c2829bb9fd017c3c09077dc8ca4'),
    # retained in hkpcontinuousgsk_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp
    'src/havok/physics/internal/collide/gjk/continuous/hkpcontinuousgsk_gs_nogs_variant_rtm_variant.cpp': (
        '__forceinline int hkVector4::getInt24W() const',
        'e232311107f767deacd6c1d988327b62ddff2eb411335c2210e030ab5e4d2fe2'),
    # retained in blk_00b00000_od.cpp
    'src/staging/blk_00b00000_od_ob1_variant.cpp': (
        'inline Mat3 Mat3::Multiply(const Mat3& rhs) const',
        'fae1ce97d59fee9b60e1fc30a4bffda7d8295778018f88a8d88c0b33347a085a'),
    # Both null-return placeholders conflict with fnv_native_obstacles.inl.
    # 9AFC30 reads a buffer at +8; 9AFC50/70 read a count at +14.
    # 458B50 forwards to 559450, which returns the first word in both cases.
    'src/fallout/ai/combat/explosion.cpp': (
        'NavMesh* NavMeshPtr::AnimatingText_GetFullText()\n',
        '71eb1b1bd7baf3ff3994bc61870e018611b40140094220468244d7649933044c'),
    'src/fallout/ai/combat/explosion_o2_nood_variant.cpp': (
        'NavMesh* NavMeshPtr::AnimatingText_GetFullText()\n',
        '71eb1b1bd7baf3ff3994bc61870e018611b40140094220468244d7649933044c'),
    # retained in listbox.cpp
    'src/fallout/interface/listbox_ob1_variant.cpp': (
        'void Helper_007228f0::Call()\n',
        'e362456aa8be8b85b46f71b063237c6e8a94042842dfadd71db3731f02ca8b69'),
    # 0x007a1930 retained in mapmenu.cpp
    'src/fallout/interface/menus/mapmenu_ctx_variant.cpp': (
        'template <> void ListBox<TESQuest*>::ClearSelection(bool notify)\n',
        'd679aee6efe6cb2255e71990992c2d19e3e63f6e916e95795b5b408315e6c4bd'),
    # 0x007a1930 retained in mapmenu.cpp
    'src/fallout/interface/menus/mapmenu_decl_variant.cpp': (
        'template <> void ListBox<TESQuest*>::ClearSelection(bool notify)\n',
        'd679aee6efe6cb2255e71990992c2d19e3e63f6e916e95795b5b408315e6c4bd'),
    # retained in bgsdistanttreeblock.cpp
    'src/fallout_shared/distant terrain system/bgsdistanttreeblock_o2_nood_variant.cpp': (
        'void Callee::FUN_0045cec0()\n',
        'b342acfb7abf3598353680293d77efad42dd3c8bc0152d45b5dd07cb650510c5'),
    # retained in effectitemlist.cpp
    'src/fallout_shared/magic/effectitemlist_ctxr_variant.cpp': (
        'ActorPathHandler::PATH_HANDLER_RESULT CallNoPathUpdate(ActorPathHandler* pHandler, float fSeconds)\n',
        '730845ac4f589c68abfba092c63e29f5fcd7da9178b5d071a66cd7fa88012fb1'),
    # 0x00669fd0 retained in bstreemodel.cpp
    'src/fallout_shared/speedtree/bstreemodel_o2_nood_nogf_variant.cpp': (
        'Tree* Model::CreateTree(float afScale)\n',
        '2d35a74a432627feabbd3ced63545196204b08b2d792bfb2d5e2bb4c577e17cf'),
    # retained in tesmodel.cpp
    'src/fallout_shared/tesmodel_decl_variant.cpp': (
        'void FUN_008c1be0_shell::bhkTTNode_TESObjectREFR_GetFlags(int param_1)\n',
        'dc79ba6d8c26e6eca24f0be7e5a8e4131e85bdc4cacd00825a72b5d6b06f6e5c'),
    # retained in bsmultitargettreadtransfcontroller.cpp
    'src/gamebryo2.2/corelibs/nianimation/bsmultitargettreadtransfcontroller_ehsc_noehsc_variant.cpp': (
        'void Holder::AssignInterpolatorRef(unsigned int idx, SmartPtr<RefObj>& out) throw()\n',
        '37eb065b54a61c6ed08bddf24f0fa4440a86c735587a6ae57ed2e6e1186030e0'),
    # retained in nigpuprogramcache.cpp
    'src/gamebryo2.2/corelibs/nimain/nigpuprogramcache_rtm_variant.cpp': (
        '__declspec(noinline) void OwnerMap::GetNextEntry(MapItem*& pos, NiFixedString& key, NiObjPtr& val)\n',
        '2722c4b3d3e623c538910a07e2651f25a7b5747187a698d32c23c9bf3386137a'),
    # retained in hkadeltacompressedanimation.cpp
    'src/havok/animation/animation/animation/deltacompressed/hkadeltacompressedanimation_gs_ehsc_nogs_noehsc_variant.cpp': (
        'void dq_call2(void)\n',
        '806656fae5f21f52a5612e5c0f03f3a248b27849451df6d1bb82eb911dc7a07b'),
    # retained in hkainterleaveduncompressedanimation.cpp
    'src/havok/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation_rtm_variant.cpp': (
        '__declspec(noinline) void S00e3fb60_Anim::hkaAnimation_getFrameAndDelta(float time, int& frameOut, float& deltaOut) const\n',
        '0e56ecd08981719a8ab8084324d7c811802e189892bf63cfa2edb8f70ae73740'),
    # retained in hkmemorysystem.cpp
    'src/havok/common/base/memory/system/hkmemorysystem_od_oy_noo2_variant.cpp': (
        'void MyCls::SetVirtualTable_00cbbfe0()\n',
        '332191b9ecb70b9227a10f884d6085dfa84e0b65d78d7e6263fb5af027384093'),
    # retained in hkserializeutil.cpp
    'src/havok/common/serialize/util/hkserializeutil_ehsc_noehsc_variant.cpp': (
        'void __cdecl S00d48680_Entry(S00d48680_Obj* obj, S00d48680_Arr* arr)\n',
        '4c3b37238ea8bbe8ac6de4a446c6267ebc67bdfe12e115564fc91b6331ff03d3'),
    # retained in hkpcpukdtreeraycastjob.cpp
    'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpukdtreeraycastjob_gs_ehsc_nogs_noehsc_variant.cpp': (
        'FUN_00e4e3c0::FUN_00e4e3c0()\n',
        '956465477e48ec2fa1e0d80844ce7f19d814efc8b87b27e6766c7fcd595cc081'),
    # retained in hkpcpukdtreeraycastjob.cpp
    'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpukdtreeraycastjob_rtm_variant.cpp': (
        'FUN_00e4e3c0::FUN_00e4e3c0()\n',
        '956465477e48ec2fa1e0d80844ce7f19d814efc8b87b27e6766c7fcd595cc081'),
    # retained in hkptoicountviewer.cpp
    'src/havok/physics/utilities/visualdebugger/viewer/collide/hkptoicountviewer_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': (
        'D681E0Object::D681E0Object()\n',
        'f872184cfdb7168a9d5d16e44b5363f419580727b7969a420b5dc268503b4ffa'),
    # retained in hkptyremarksinfo_gs_ehsc_nogs_noehsc_variant.cpp
    'src/havok/physics/vehicle/tyremarks/hkptyremarksinfo_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': (
        '__declspec(noinline) hkpTyremark* __thiscall hkpTyremarksWheel::ComputeIndex(int index)\n',
        '810736f2b9e2434a8dfbc7f1b041750f68b2b8ec5a6b2efd3890d28f133cd901'),
    # retained in blk_008c0000_od.cpp
    'src/staging/blk_008c0000_od_rtti_variant.cpp': (
        'void __thiscall FUN_008d5020_class::CharacterProgression_AllocateData()\n',
        'ab875fe30f078b120fa0bcca1e3bce1ca9218374603156ef304949a386509dd7'),
    # retained in blk_00dc0000_od_o2_nood_variant.cpp
    'src/staging/blk_00dc0000_od_o2_nood_variant_rtm_variant.cpp': (
        '__declspec(noinline) int __cdecl hkVector4_ProcessEntries_00dd6510(const LocalM128* normal, VecArr_00dd6c10* vectors, int first, int second,\n',
        'e87382d45eb8f0144f214da4e39b317ec44f0e61bb91121a28c7622a72354ecb'),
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


# Pinned local copies. These include compiler-equivalent helpers and
# matching-only arithmetic bodies whose mapped owners match the PC calls.
HELPERS = (
    # Keep one external owner per geometry operation: 004B6160 (globalfunc),
    # 004B3800 (simple decal), 004A4F40 (interface manager), 00524AC0
    # (weapon). The extra inline copies conflict with these strong symbols
    # when compiled without inlining, including in isolated staging units.
    ('src/fallout_shared/bgsprimitive_ob1_variant.cpp',
     'inline float NiPlane::Distance(const NiPoint3& kPoint) const',
     '0ccc235645592b251beee5e3f5dfc0e0a4920dfc08fb768313338d728eb03eb1'),
    ('src/gamebryo2.2/corelibs/nicollision/nicapsulebv.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    ('src/gamebryo2.2/corelibs/nicollision/nicollisiontraversals.cpp',
     'inline NiPoint2 NiPoint2::operator*(float f) const',
     'c6ca242d423cd3b3bfc30d4fdf5e278de41ab1aa925611ec4b6d4637d08cf414'),
    ('src/gamebryo2.2/corelibs/nicollision/nicollisionutils.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    ('src/gamebryo2.2/corelibs/nicollision/nihalfspacebv.cpp',
     'inline float NiPlane::Distance(const NiPoint3& kPoint) const',
     '7f8c4be8e89998baf683bae621e72be11e1dffc058f3c3b395722f83a8f23f39'),
    ('src/gamebryo2.2/corelibs/nicollision/niobbleaf.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    ('src/gamebryo2.2/corelibs/nicollision/niobbox.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    ('src/gamebryo2.2/corelibs/nimain/console/nitrishapedata_console.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    ('src/gamebryo2.2/corelibs/nimain/console/nitristripsdata_console.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    ('src/gamebryo2.2/corelibs/nimain/nirenderer.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     '87d094698e741b8ff001e012a55f73732cdd0a7f134be99b34d547037523d1db'),
    ('src/gamebryo2.2/corelibs/niparticle/nipsysplanarcollider.cpp',
     'inline float NiPlane::Distance(const NiPoint3& kPoint) const',
     'ef904ca7a0856ddb479f78323d067acbae7396cb38f03a43927b5a5a2c1a938c'),
    ('src/staging/blk_00b80000_o2.cpp',
     'inline float NiPlane::Distance(const NiPoint3& kPoint) const',
     '7730b2d28b90fba7f4f5db22d20f7dea4df2cf778918e158e11ec17e84f9188b'),
    ('src/staging/blk_00c40000_od_ob1_variant_helpers_variant.cpp',
     'inline void NiMatrix3::MakeXRotation(float fAngle)',
     '00886ffd9a3de4697f9fa89ff52043dfe2a168c2beceab94d724648d8aa85770'),
    ('src/staging/blk_00ea0000_o2.cpp',
     'inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const',
     'f851d9309ee6d8bdb898c9d28b469b4217abbf3334e8866e0bc652b0c8d8e1d9'),
    # ABA4F0 calls ABC260 (owned by blk_00aa0000_od). Both ABC260
    # and AC03A0 call the throwing AC0B00 in bsfacegenmodel_ob1_variant,
    # not the arithmetic-only global helper. Leave fnv_00ad10e0 alone.
    ('src/staging/blk_00aa0000_od_ob1_variant.cpp',
     'inline bool FUN_00abc260_cls::AllocateZeroedElementStorage(unsigned int count)\n',
     'ea86559c796fe4527d3668f7c677ea54ea472a82ea1bedddd8bcae5550c9f996'),
    ('src/staging/blk_00ac0000_od_ob1_variant.cpp',
     'inline void Object_Length_error_Thunk()\n',
     '18dfb27a5f278223f173658a5488c02e38d74520e88c23e7508a78a474f54698'),
    # The /Ob1 copies are arithmetic padding for matching. The /Od unit
    # owns the locked saturating increment and filebuf close/reset.
    ('src/staging/blk_00ac0000_od_ob1_variant.cpp',
     'inline void FUN_00ace790_class::IncrementCounter()\n',
     '6747c3879b149091b4cb1c7317b078b75515e7288ea01a94473bcdf5e0fd9d98'),
    ('src/staging/blk_00ac0000_od_ob1_variant.cpp',
     'inline void* __thiscall S_00acfb90_Class::UpdateState_00acfb90()\n',
     '78d3d3b6385841456c380462fdbf7f2b641f8632db7a8d8fae6232a931564653'),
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


# VC9 used a small driver to make the compiler emit each adjustor.
# The corresponding non-variant owns it. Match the *whole* layout,
# virtual slots and constructor, not just the repeated class name.
ADJUSTOR_COPIES = (
    ('src/havok/physics/collide/shape/compound/collection/hkpshapecollection_gs_ehsc_nogs_noehsc_variant.cpp',
     '00cf57d0', 'a1aaa8ede19845c62f27ecae6f33e61b38a98a266f4481da2b1fff1fb0eef311'),
    ('src/havok/physics/dynamics/world/hkpworld_rtm_variant.cpp',
     '00c98330', '89ed468be1ed7409242c2c3f3f7933347195845a5a5a561bbb49279455bf392e'),
    ('src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer_gs_ehsc_nogs_noehsc_variant.cpp',
     '00d661f0', 'a77b0cad7dcfdd8fd6ba4f5d695ca5d89c209b24dc9a2401bced2949599b1daa'),
    ('src/staging/blk_006e0000_od_iso_variant.cpp',
     '006e3f10', 'a71e8b0f76ac65f3d946c466a9736eb1757eb1f4c99536fd07519d5a2615e32c'),
    ('src/staging/blk_00d40000_o2_rtm_variant.cpp',
     '00d57110', 'dd7f0a1c98610aa67c42ec36bf8f69bdd2bb1cbac0f954e2784dcda132e5ab26'),
    ('src/staging/blk_00d60000_o2_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
     '00d68830', 'a264ab83e42a36daeed33a9b7e41cf0b837b36e42254f224b5b0f36e75331580'),
    ('src/staging/blk_00d60000_o2_rtm_variant.cpp',
     '00d68830', 'a264ab83e42a36daeed33a9b7e41cf0b837b36e42254f224b5b0f36e75331580'),
    ('src/staging/blk_00de0000_o2_gs_ehsc_nogs_noehsc_variant.cpp',
     '00de3040', '9cfda1dbec8126f5cb57c37c90e0d83791d29c6fa9f817b827b69f5993935c2f'),
    ('src/havok/physics/utilities/visualdebugger/viewer/collide/hkptoicountviewer_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
     '00d68200', 'e6bc5a34882c0a2098827a3c6c1b81e0b43bc4a29d482f29b10c76d113f4508c'),
    ('src/staging/blk_00de0000_o2_gs_ehsc_nogs_noehsc_variant.cpp',
     '00dff450', 'e87f4d73c3674f5188ead24dee2e0983f4cf4cd0e0c43149b05c8538cbd5939d'),
    ('src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager_rtm_variant.cpp',
     '00d089c0', 'a0ea2955591b2b8036f65f13d5fbb8e5a91e13ea51cef7e1b84ff580858ba499'),
)


def remove_adjustor_copy(text, address, digest):
    if address == '00dff450':
        first, last = 'struct AdjPrim {', 'static AdjDerived g_adjThunk;'
    elif address == '00d68200':
        first, last = 'struct AdjPrimaryBase\n', definition(text, 'AdjDerived::AdjDerived()')
    else:
        first, last = 'struct PrimaryBase\n', definition(text, 'Derived::Derived()')
    end = text.index(last) + len(last)
    start = text.rindex(first, 0, end)
    block = text[start:end]
    if sha256(block.encode()).hexdigest() != digest:
        raise ValueError('Changed secondary adjustor driver at ' + address)
    return edit(text, block, '')


def inline_geometry(text, path):
    if path == 'src/staging/blk_00c40000_od_ob1_variant.cpp':
        # Both C4CE6A (polygon mean) and 53D242 (unit cross) call
        # 0053D280 in TESLand: multiply by the reciprocal, not divide per axis.
        return edit(text, '''inline NiPoint3 NiPoint3::ProcessAndReturnValue_0053d280(float scale) const
{
    float inverse = 1.0f / scale;
    return NiPoint3(x * inverse, y * inverse, z * inverse);
}''', '')
    if path == 'src/staging/blk_00ea0000_o2.cpp':
        # EB1E06..EB1E94 uses the unnormalized normal for both the dot
        # and the length term. CrossProduct at 0053D1A0 is UnitCross.
        text = edit(text, '''inline NiPoint3 NiPoint3::CrossProduct(const NiPoint3& pt) const
{
    return NiPoint3(y * pt.z - pt.y * z, z * pt.x - x * pt.z, x * pt.y - pt.x * y);
}''', '')
        return edit(text, 'NiPoint3 kN(kTri.m_kPoint1.CrossProduct(kTri.m_kPoint2));',
                    'NiPoint3 kN(kTri.m_kPoint1.Cross(kTri.m_kPoint2));')
    if path == 'src/bsmenu/debugtext_ob1_variant.cpp':
        # A10770 and A10C00 inline X rotation before matrix multiply.
        # Keep the public 00524AC0 in TESObjectWEAP with its 004169A0 call.
        old = definition(text, '__forceinline void NiMatrix3::MakeXRotation(float fAngle)')
        text = edit(text, old, '''static void FloatingTextXRotation(NiMatrix3& matrix, float angle)
{
    float s, c;
    fnv_SinCos(angle, s, c);
    auto& m = matrix.m_pEntry;
    m[0][0] = 1; m[0][1] = 0;  m[0][2] = 0;
    m[1][0] = 0; m[1][1] = c;  m[1][2] = s;
    m[2][0] = 0; m[2][1] = -s; m[2][2] = c;
}''')
        text = edit(text, 'i.MakeXRotation(', 'FloatingTextXRotation(i, ', 2)
        return edit(text, 'mx1.MakeXRotation(', 'FloatingTextXRotation(mx1, ', 2)
    # Both C55E10 and 68D4AD call the 004B3800 definition in the decal unit.
    if path == 'src/fallout/audio/impactmixer_ob1_variant.cpp':
        return edit(text, '''inline NiPoint3 NiPoint3::Cross(const NiPoint3& pt) const
{
    const NiPoint3* self = this;
    return NiPoint3(self->y * pt.z - self->z * pt.y, self->z * pt.x - self->x * pt.z,
                    self->x * pt.y - self->y * pt.x);
}''', '')
    # B791F0 scales a local delta in place. The exported 004A4F40
    # multiplication belongs to InterfaceManager, outside BSShader.
    if path == 'src/bsshader/shadowlightshader.cpp':
        text = edit(text, '''inline NiPoint2 NiPoint2::operator*(float s) const
{
    NiPoint2 r = *this;
    r.x *= s;
    r.y *= s;
    return r;
}''', '')
        return edit(text, 'NiPoint2 uv = (DAT_011f962c - DAT_011f9634) * ratio + DAT_011f9634;',
                    '''NiPoint2 delta = DAT_011f962c - DAT_011f9634;
        delta.x *= ratio;
        delta.y *= ratio;
        NiPoint2 uv = delta + DAT_011f9634;''')
    if path == 'src/bsshader/shadowscenelight.cpp':
        # B9EA4F keeps a separate subtraction for the containment test.
        # Don't alias a sphere as a point or replace the radius check.
        text = edit(text, '''inline float NiPlane::Distance(const NiPoint3& kPoint) const
{
    return m_kNormal * kPoint.x + kPoint.y * y + kPoint.z * z - m_fConstant;
}''', '')
        return edit(text, 'const float& d = plane.Distance(reinterpret_cast<const NiPoint3&>(bound));',
                    '''const float d = plane.m_kNormal * bound.m_kCenter +
                                bound.y * plane.y + bound.z * plane.z - plane.m_fConstant;''')
    return text


def mapped_copies(text, path):
    text = inline_geometry(text, path)
    if path == 'src/staging/blk_009a0000_od.cpp':
        # Both rotation (009B88E0) and impact (009B8ADA) call 004FD420.
        text = edit(text, '''bool BGSProjectile::GetFlag(unsigned int flag) const
{
    return false;
}''', '')
    if path == 'src/fallout_shared/bgsprojectile.cpp':
        # 004EA950 returns this+60h. All five calls here address the
        # projectile's properties, not the data handler's list of races.
        text = edit(text, '''reinterpret_cast<ProjectileProperties*>(reinterpret_cast<TESDataHandler*>(this)->GetTESRaceList())
        ->InitializeDefaults();''', 'Data.InitializeDefaults();')
        text = edit(text, 'return (*(int*)((TESDataHandler*)this)->GetTESRaceList() & aeFlag) ? true : false;',
                    '''static_assert(offsetof(BGSProjectile, Data) == 0x60 && sizeof(Data) == 0x54);
    static_assert(offsetof(ProjectileProperties, iFlags) == 0 && sizeof(Data.iFlags) == 4);
    return (Data.iFlags & aeFlag) != 0;''')
        text = edit(text, '__memcpy(((TESDataHandler*)this)->GetTESRaceList(), ((TESDataHandler*)pcopy)->GetTESRaceList(), 0x54);',
                    '__memcpy(&Data, &pcopy->Data, sizeof(Data));')
        text = edit(text, '''_memcmp(reinterpret_cast<const void*>(reinterpret_cast<char*>(this) + 0x60),
                reinterpret_cast<TESDataHandler*>(pcomp)->GetTESRaceList(), 0x54)''',
                    '_memcmp(&Data, &pcomp->Data, sizeof(Data))')
    for variant, address, digest in ADJUSTOR_COPIES:
        if path == variant:
            text = remove_adjustor_copy(text, address, digest)
    if path == 'src/fallout_shared/bgsentrypointfunction_ctx_variant.cpp':
        # The case-insensitive local header also defines 5E6C30. The
        # loader only needs the declarations. Use the real component
        # header directly (the local forwarding header includes it).
        text = edit(text, '#include "BGSEntryPointFunction.h"',
                    '#include "bgsentrypointfunction_decls.h"')
        return edit(text, '#pragma include_alias("BaseFormComponent.h", "../fallout_shared/BaseFormComponent.h")', '')
    if path == 'src/fallout/ai/baseprocess.h':
        # baseprocess.cpp already owns 8D0540. Keep the other packet methods.
        return edit(text, '''static const int kCalculateMoveModeValue1 = 257;

// @fnv 0x008d0540
unsigned int BaseProcess::GetAttackChance(Actor* argument0, float argument1, float argument2, float argument3, bool argument4,
                                 bool argument5) const
{
    return kCalculateMoveModeValue1;
}''', '')
    if path == 'src/bsmenu/tiletext.cpp':
        text = edit(text, definition(text, 'inline Font* FontManager::GetFont('), '')
        return edit(text, 'data ? data->GetFont(entry) : 0', 'data ? data->pFont[entry] : 0')
    if path == 'src/bsmenu/tileimage.cpp':
        text = edit(text, definition(text, 'inline NiPoint2::NiPoint2('), '')
        for i in range(4):
            dest = f'extraBuffer_tjnslw[{i}]'
            u, v = i // 2, i % 2
            text = edit(text, f'{dest} = NiPoint2({u}.0f, {v}.0f);',
                        f'{dest}.x = {u}.0f; {dest}.y = {v}.0f;')
        return text
    if path in ('src/fallout_shared/bgsprimitive_ob1_variant.cpp',
                'src/gamebryo2.2/corelibs/nianimation/nitexturetransformcontroller.cpp'):
        # These callers can use 452DC0 directly, unlike standalone BSMenu.
        # The primitive variant also carries the 004B6160 copy in HELPERS.
        text = edit(text, definition(text, 'inline NiPoint2::NiPoint2('), '')
    if path == 'src/bsmenu/font.cpp':
        # A19D4B / A19D7C index the eight fonts without a call to 5BD5C0.
        text = edit(text, 'inline Font* FontManager::GetFont(int index) { return pFont[index]; }',
                    'static_assert(offsetof(FontManager, pFont) == 0 && sizeof(FontManager::pFont) == 32);')
        text = edit(text, 'FontMgrInstance()->GetFont(pItem->m_iType)',
                    'FontMgrInstance()->pFont[pItem->m_iType]', 2)
        # A142D0, A14650 and A1A800 store consecutive pairs. Evaluate
        # both coordinates before writing, including scaled UVs.
        text = edit(text, 'inline NiPoint2::NiPoint2(float fX, float fY) { x = fX; y = fY; }',
                    '''static_assert(sizeof(NiPoint2) == 8 && offsetof(NiPoint2, y) == 4);
static void SetFontUV(NiPoint2& point, float u, float v)
{
    point.x = u;
    point.y = v;
}''')
        for array, copies in (('pUVsA', 1), ('texCoords2', 1), ('pkUVs5', 2)):
            for i in range(4):
                dest = f'{array}[{i}]'
                text = edit(text, dest + ' = NiPoint2(', 'SetFontUV(' + dest + ', ', copies)
        return text
    if path == 'src/bsmenu/tile_ob1_variant.cpp':
        # A0B110 copies the three fields of the AD7550 result into a
        # throwaway local for Play(false). AD8830 never keeps its address.
        # The mapped ctor and assignment stay in ExtraDataList and ListBox.
        text = edit(text, definition(text, 'inline BSSoundHandle::BSSoundHandle()'),
                    '''static_assert(sizeof(BSSoundHandle) == 12);
static_assert(offsetof(BSSoundHandle, iSoundID) == 0);
static_assert(offsetof(BSSoundHandle, bAssumeSuccess) == 4);
static_assert(offsetof(BSSoundHandle, eState) == 8);''')
        text = edit(text, definition(text, 'inline BSSoundHandle& BSSoundHandle::operator=('), '')
        text = edit(text, '    BSSoundHandle soundHand;\n', '')
        return edit(text, '''soundHand = static_cast<TileAudio*>(GetAudio())->GetSoundHandleByEditorID(strSoundName, 0x121);
        soundHand.Play(false);''',
                    'static_cast<TileAudio*>(GetAudio())->GetSoundHandleByEditorID(strSoundName, 0x121).Play(false);')
    if path == 'src/bsmenu/debugtext_ob1_variant.cpp':
        # Keep the local component comparison without exporting a second
        # 4A4CC0 or making the menu library depend on BGSPrimitive.
        text = edit(text, '''inline bool NiColorA::operator==(const NiColorA& rhs) const {
    return r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a;
}''', '''static bool SamePrintColor(const NiColorA& lhs, const NiColorA& rhs) {
    return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b == rhs.b && lhs.a == rhs.a;
}''')
        return edit(text, 'slots[slotX].color==pending[i]->source->color',
                    'SamePrintColor(slots[slotX].color, pending[i]->source->color)')
    if path == 'src/gamebryo2.2/corelibs/nimain/niscreentexture.cpp':
        # A95660 calls 4A4C90, which negates 4A4CC0.
        return edit(text, '''__declspec(noinline) bool NiColorA::operator!=(const NiColorA& other) const
{
    return !(r == other.r && g == other.g && b == other.b && a == other.a);
}''', '')
    if path == 'src/staging/blk_00c60000_od_ob1_variant.cpp':
        # All three calls in C60B20 actually target A69720.
        text = edit(text, 'extern const char str_0109c360[];', '')
        return edit(text, definition(text, 'inline char* NiColorA::GetViewerString('), '')
    if path == 'src/gamebryo2.2/corelibs/nimain/nicolor.cpp':
        # A696C0 and A69720 allocate prefix length + 34 / 36 via AA1070.
        return edit(text, '_NiMalloc(', '_NiMalloc_00aa1070(', 4)
    if path == 'src/staging/blk_00aa0000_od.cpp':
        # The sole reference is ABC260's call to AC0B00. Use the C++
        # declaration from the owning unit, not a separate C import.
        return edit(text, 'extern "C" void __cdecl Object_Length_error_Thunk(void);',
                    'void __cdecl Object_Length_error_Thunk();')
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
