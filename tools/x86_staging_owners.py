"""Win32 method ownership for staging blocks, viewers and renderer variants."""
import hashlib

from x86_curve_owners import definition


CC = 'src/staging/blk_00cc0000_o2'
C6 = 'src/staging/blk_00c60000_od_o2_nood_variant'
DE = 'src/staging/blk_00de0000_o2'
E0 = 'src/staging/blk_00e00000_o2'
VIEW = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpcontactpointviewer'

C6_SIGS = (
    'DST* __cdecl HK2NI_00c74d50(',
    '__declspec(noinline) void P064Quaternion::setMul(',
    '__declspec(noinline) void P064Quaternion::setMulInverse(',
    '__declspec(noinline) float P064Controller::bhkRagdollController_LimitBoneRot(',
)
DE_SIGS = (
    'extern "C" hkClass* __cdecl Object_GetGlobalObjectAddress_00df64c0(',
    'void __thiscall S_00dfc110_vt::m0(',
    'extern "C" __m128 __cdecl Object_GetDAT_011b9490_00df2740(',
    '__declspec(noinline) void S00de0fe0_Arr::hkpShapeDisplayBuilder_hkpShapeDisplayBuilderEnvironment_',
)

CC_METHODS = (
    'G9410::~G9410(',
    'void* SpawnedThing::operator new(',
    'void Object_SetActiveSlotFlags(',
    '__declspec(noinline) void S00ccd2c0_Obj::UpdateState_00ccd170(',
    'void Obj::bhkConvexTransformShape_SaveBinary(',
    'extern "C" void __cdecl Animation_CopyActiveEntries(',
    'int Cls::hkBreakableConstraintCinfo_CloneData(',
)
E0_METHODS = (
    'void S_00e003d0_Base::unk00(',
    'void S_00e00610_P::unk00(',
    'void S_00e00610_S::unk00(',
    'void S_00e00610_Mid::unk00(',
    'extern "C" void __cdecl Object_InvokeVirtualMethod_00e009c0(',
    'SpawnedDerived::SpawnedDerived(',
)
VIEW_METHODS = (
    'hkpContactPointViewer::hkpContactPointViewer(',
    'HkDisplayConvexObj* FUN_00de4340_cls::GetOrCreateConvex(',
    'void hkpPhysicsContextWorldListener::UpdateFields_00de2980(',
    'void hkpPhysicsContextWorldListener::WorldAddedCallback(',
    'void hkpContactPointViewer::drawAllContactPointsInIsland_00de2da0(',
    'void hkpContactPointViewer::hkpContactPointViewer_dtor(',
)

# The CC owner uses hkReferencedObject allocation for the 0x28-byte
# clone. The two other copies call an unimplemented local allocator.
CC_COPY = (CC_METHODS, '162b162d02d26c2672c82907ec4e6d9b8f93e8b5305fc8f742ea520b0f72a5a0')
E0_FULL = (E0_METHODS, '9dfa57f1cd87ce1c7630eda30d564d2fe0e2b584d5c3cd387ec08884dca7b3ed')
# DE2950 and DE2980 in the base viewer preserve the original listener
# adjustment and null case. Keep the RTM-only displayArrow routine.
VIEW_BASE = (*VIEW_METHODS[:2], '__declspec(noinline) ' + VIEW_METHODS[2], *VIEW_METHODS[3:])
C6_GROUP = (C6_SIGS, 'dd9acf2e0d26f34a401a9a7c6f753a93017bd62e2db8a8057a0e7f2c18a66bc1')
DE_GROUP = (DE_SIGS, '0510dd1b02f4da691d6ba9d23cfdb3af979bfd4ef3f335395665ee36a37d914f')
WORLD = (
    'Own_00d0a200::Own_00d0a200(',
    'void Own_00d0a200::key_fn(',
    'Own_00d0a200* make_00d0a200(',
    'D0A230Listener::D0A230Listener(',
    'FUN_00d9a040::FUN_00d9a040(',
)
SHAPE = (
    'D661E0Object::D661E0Object(',
    'Own_00d66200::Own_00d66200(',
    'void Own_00d66200::key_fn(',
    'Own_00d66200* make_00d66200(',
)
CONSOLE = (
    'bool IsExact(void* type,Shape* p)',
    'void FUN_00e72df0::operator delete(',
    'void FUN_00e7a610::operator delete(',
    'void CallbackArray::SetAt(',
    'void Renderer::NiXenonRenderer_InitToDefault(',
)

TREE_PATH = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager'
SHAPE_PATH = 'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer'
CONSOLE_PATH = 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer'
TREE_GROUP = (WORLD, '9eee02676f540695682a0cefff959e8058352cad3971c9c3b2f5d4d2cf932780')
SHAPE_GROUP = (SHAPE, 'e471d75934016ce883bb6f0a92d80c77a5031f593607a3d681998d393dfc9676')

PROJECTION = ('void S00cec3d0_Base::InternalInertiaTensorComputer_compProjectionIntegrals(',)
TENSOR = (
    '__declspec(noinline) void __cdecl hkpInertiaTensorComputer_computeBoxVolumeMassProperties(',
    '__declspec(noinline) void __cdecl Hkpinertiatensorcomputer_ComputePointsAabbCenterAndExtent(',
    '__declspec(noinline) __int64 __cdecl hkpInertiaTensorComputer_computeBoxVolumeMassProperties(',
    '__declspec(noinline) void Solver::InternalInertiaTensorComputer_computeInertialTensorInternal(',
    '__declspec(noinline) void Solver::ProcessEntries_00ced390(',
)
E2_METHODS = (
    'float delta_hkConvertEndianF32(',
    'void Runtime_ClearCellBitPair(',
    'void Mesh::ForwardCall_00e3d200(',
    'int S_00e3f280_Class::GetEntryValue(',
    'int FanBuilder::AllocateTriangleFan(',
    'hkpTyremarksInfo::~hkpTyremarksInfo(',
)

INERTIA = 'src/havok/physics/utilities/dynamics/inertia/hkpinertiatensorcomputer'
SOLVER = INERTIA + '_gs_ehsc_nogs_noehsc_variant'
E2 = 'src/staging/blk_00e20000_o2'
PROJECTION_GROUP = (PROJECTION, '905589f93091b9906ad50d724bdd202ef548cc99729170e1ec9bc9143e894717')
TENSOR_GROUP = (TENSOR, '0e5ac9d6a338204e3a83ec4d268e04d56b5024b95a786e3ec710c39185666975')

# Keep the four mapped adjusting thunks in the non-variant units.
OWNERS = {
    INERTIA + '.cpp': PROJECTION_GROUP,
    SOLVER + '.cpp': TENSOR_GROUP,
    E2 + '.cpp': (E2_METHODS, '257eb81b9d5573d43438345ef7a1619925f3b6ad6ad730d2100ab5059d49d29e'),
    TREE_PATH + '.cpp': TREE_GROUP,
    SHAPE_PATH + '.cpp': SHAPE_GROUP,
    CONSOLE_PATH + '.cpp': (CONSOLE, '21c924ae7ca21c5aa23794150d13b76c46818d0f10bdc04aad86feed3926d356'),
    C6 + '.cpp': C6_GROUP,
    DE + '.cpp': DE_GROUP,
    CC + '.cpp': (CC_METHODS, '9c0e1eadbaf15ecf75444493463f68797769977b758648ae0549aa7550bc8b34'),
    E0 + '.cpp': E0_FULL,
    VIEW + '.cpp': (VIEW_BASE, '5d16f71c17e4ff64bd1c21fc56a5d3f318e739e651f9d38ccf1eb437e70234da'),
}
COPIES = {
    INERTIA + '_ehsc_noehsc_variant_rtm_variant.cpp': PROJECTION_GROUP,
    SOLVER + '_rtm_variant.cpp': TENSOR_GROUP,
    E2 + '_rtm_variant.cpp': (
        E2_METHODS, '4cf703422787554fd91623b3a5af8deaf130f49b0dc703910b82699447ab90d3'),
    TREE_PATH + '_rtm_variant.cpp': TREE_GROUP,
    SHAPE_PATH + '_gs_ehsc_nogs_noehsc_variant.cpp': SHAPE_GROUP,
    CONSOLE_PATH + '_rtm_variant.cpp': (
        CONSOLE, '2541368708f520c7213b89994a2ae883ff53651d2817aac76fbc0d75c3b82901'),
    C6 + '_iso_variant.cpp': C6_GROUP,
    C6 + '_rtm_variant.cpp': C6_GROUP,
    DE + '_gs_ehsc_nogs_noehsc_variant.cpp': (
        DE_SIGS, '4a1230184f382c95a66549b7a1433b0961fb6f16acaa410b1cd2da829807925c'),
    DE + '_gs_nogs_variant.cpp': DE_GROUP,
    DE + '_gs_nogs_variant_rtm_variant.cpp': DE_GROUP,
    CC + '_decl_variant.cpp': ((CC_METHODS[1], CC_METHODS[4]),
                              'c938b1a9de7e65788df72514f182a7c4bd0b638b8a2c81df41aa071f3aaaf843'),
    CC + '_gs_nogs_variant.cpp': CC_COPY,
    CC + '_rtm_variant.cpp': CC_COPY,
    E0 + '_gs_nogs_variant_rtm_variant.cpp': (
        E0_METHODS[:-1], 'ebd6fa64b14d2359bda60a02e0265db58d5fca78cadf934860121f8c6d2ca9b8'),
    E0 + '_rtm_variant.cpp': E0_FULL,
    VIEW + '_rtmfull_variant.cpp': (
        VIEW_METHODS, '8dfe6c15e286ffd7bfdbc428197e771f3052ac675dbea89dd69314acf2c01795'),
}


def contact_arrow(text, owner):
    # The base unit's local shortcut draws only a shaft. 00DE2AA0 in
    # the RTM variant has the PC's threshold, profiling and three draws.
    start = text.index('struct Vec67')
    end = text.index('};', text.index('struct Target', start)) + 2
    text = text[:start] + '#include "fnv_win32_contact_arrow.h"' + text[end:]
    prefix = 'static __declspec(noinline) void hkContactPointViewer_displayArrow('
    body = definition(text, prefix)
    if owner:
        if body.count('handler->Draw(') != 3:
            raise ValueError('Recheck contact arrow geometry')
        decl, = [line for line in text.splitlines() if line.startswith(prefix[7:])]
        exported = body[7:].replace('Contact67* contact,', 'Contact67* volatile contact,', 1)
        text = text.replace(decl, '', 1).replace(body, exported, 1)
        # Exact PC float values. The head uses 1 - 0.85f, not 0.15f.
        return text.replace('extern const float DAT_01019de0;',
                            'extern const float DAT_01019de0 = 0.85f;').replace(
            'extern const float DAT_010c69c4;', 'extern const float DAT_010c69c4 = 1.0f - 0.85f;')
    if body.count('handler->Draw(') != 1:
        raise ValueError('Recheck shortened contact arrow')
    return text.replace(body, '', 1)


def reviewed(text, path, spec, remove):
    signatures, digest = spec
    bodies = [definition(text, sig) for sig in signatures]
    if hashlib.sha256('\n'.join(bodies).encode()).hexdigest() != digest:
        raise ValueError('Review staging/viewer method ownership: ' + path)
    if remove:
        for body in bodies:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    return text


def staging_owners(text, path):
    spec = OWNERS.get(path) or COPIES.get(path)
    if not spec:
        return text
    text = reviewed(text, path, spec, path in COPIES)
    if path.startswith(SOLVER):
        # The base owns CEC3D0. Keep the unrelated Integrals159 mesh
        # overload in the RTM unit even though it has a similar name.
        text = reviewed(text, path, PROJECTION_GROUP, True)
    if path.startswith(VIEW):
        text = contact_arrow(text, path in COPIES)
    return text
