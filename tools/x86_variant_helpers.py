"""Exclude repeated helpers from narrow Win32 variant builds."""
from x86_curve_owners import definition
from x86_box_shape import box_shape
from x86_land_buffers import land_buffers
from x86_spline_copies import spline_copies
from x86_transform_owners import transform_owners
from x86_position_entries import position_entries
from x86_pair_owners import pair_owners
from x86_branch_storage import branch_storage
from x86_spline_tree import spline_tree
from x86_tree_entries import tree_entries
from x86_say_command import say_command
from x86_inventory_display import inventory_display
from x86_statistics_process import statistics_process
from x86_model_deletion import model_deletion
from x86_pair_map import pair_map
from x86_constraint_filter import constraint_filter
from x86_havok_helpers import havok_helpers
from x86_placeable_water import placeable_water
from x86_base_calls import base_calls
from x86_reference_name import reference_name
from x86_release_entries import release_entries
from x86_shape_entries import shape_entries
from x86_grid_owners import grid_owners
from x86_inline_string import inline_string
from x86_all_contacts import all_contacts
from x86_menu_strings import menu_strings
from x86_ragdoll import ragdoll
from x86_debug_display import debug_display
from x86_nav_indices import nav_indices
from x86_render_lists import render_lists
from x86_actor_construction import actor_construction
from x86_string_owners import string_owners
from x86_filter_entries import filter_entries
from x86_callback_entries import callback_entries
from x86_npc_entries import npc_entries
from x86_media_entries import media_entries
from x86_blur_entries import blur_entries
from x86_mesh_secondary import mesh_secondary
from x86_phantom_world import phantom_world
from x86_aabb_removal import aabb_removal
from x86_contact_deletion import contact_deletion
from x86_reader_com import reader_com
from x86_auto_calc import auto_calc
from x86_armor_record import armor_record
from x86_model_cleanup import model_cleanup
from x86_trap_delete import trap_delete
from x86_shape_display import display as shape_display
from x86_viewer_motion import viewer_motion
from x86_shape_builder import shape_builder
from x86_display_convex import display_convex
from x86_display_sphere import display_sphere
from x86_builder_arrays import builder_arrays
from x86_shape_registry import shape_registry
from x86_display_box import display_box
from x86_display_cylinder import display_cylinder
from x86_atomic_exchange import atomic_exchange
from x86_compare_swap import compare_swap
from x86_scene_lock import scene_lock
from x86_scene_state import scene_state
from x86_scene_defaults import scene_defaults
from x86_display_capsule import display_capsule
from x86_avoid_array import avoid_array
from x86_actor_queue import actor_queue
from x86_listener_delete import listener_delete
from x86_contact_refs import contact_refs
from x86_hit_caster import hit_caster
from x86_linear_cast import linear_cast
from x86_tree_vectors import tree_vectors
from x86_game_variants import game_variants
from x86_havok_listeners import havok_listeners
from x86_fixed_string import fixed_string
from x86_pointer_lifetime import pointer_lifetime
from x86_bound_owners import bound_owners
from x86_sequence_calls import sequence_calls
from x86_mapped_copies import mapped_copies
from x86_reference_guards import reference_guards
from x86_collector_owners import collector_owners
from x86_cast_delete import cast_delete
from x86_filter_delete import filter_delete
from x86_viewer_deletion import viewer_deletion
from x86_listbox_base import listbox_base
from x86_point_storage import point_storage
from x86_face_control import face_control
from x86_island_viewer import island_viewer, viewer_bases
from x86_form_secondary import form_secondary
from x86_av_flags import av_flags
from x86_shader_maps import shader_maps
from x86_scene_calls import scene_calls
from x86_bone_subset import bone_subset
from x86_matrix_products import matrix_products
from x86_hk_variant_owners import hk_variant_owners
from x86_hk_handler import handler_deletion
from x86_capsule_tables import capsule_tables
from x86_trivial_arrays import trivial_arrays


TRACK = 'src/havok/animation/animation/animation/util/hkatrackanalysis'
SIMULATION = 'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation'
SOLVER = (
    '__declspec(noinline) __declspec(nothrow) void PartitionMotionPairs(',
    '__declspec(noinline) __declspec(nothrow) void hkLs_toiActivateConstraintsLinkingActivatedEntities(',
    '__declspec(noinline) __declspec(nothrow) BoolFlag hkLs_toiCheckFinalValidityOfCriticalConstraints(',
)
COUNTERS = (
    '__declspec(noinline) void __cdecl Analyze(',
    '__declspec(noinline) void __cdecl CountTail(',
)
EXTRA = 'src/fallout_shared/extradataobjects_rtti_variant'
ANIMATION = 'src/havok/animation/animation/animation/'
SPLINE = ANIMATION + 'splinecompressed/hkasplinecompressedanimation'
WAVELET = ANIMATION + 'waveletcompressed/hkawaveletcompressedanimation'
KNOT_SPAN = '__declspec(noinline) int __cdecl FindKeyInterval('
BLOCK_INFO = '__declspec(noinline) void HostE2FB::hkaWaveletCompressedAnimation_getBlockDataAndSize('
PRELOAD = 'void __stdcall sse_preload_quad('
RIGID = 'src/unmapped/bhkrigidbody'
SCALE = '__declspec(noinline) void ScaledBody::Scale('
DYNAMIC = 'bool __cdecl bhkRigidBody_IsMotionTypeDynamic('
HULL = 'src/staging/blk_00e20000_od_o2_nood_variant'
FACE_PLANE = ('Vertex* Face::ComputePlane()',)
WELD = 'src/havok/physics/collide/util/welding/hkpmeshweldingutility'
ORDER = '__declspec(noinline) ComparisonResult Object_CompareField08_00ddcda0('
DIFFER = '__declspec(noinline) ComparisonResult __cdecl AreZDiffering('
POSE = 'src/staging/blk_00cc0000_od_o2_nood_variant'
POSE_HELPERS = ('__declspec(noinline) void IndexArray::Resize(',
                '__declspec(noinline) void PoseQuaternion::setMul(')
STREAM = 'src/staging/blk_00ce0000_o2'
STREAM_HELPERS = ('unsigned int FUN_00ce5360_This::ComputeValue_00ce5360(',
                  'extern "C" unsigned int __cdecl SaveUIntArray(')
PIXEL = 'src/staging/blk_00e80000_o2'
TRANSFORM = ('bool FUN_00e9e840_Class::ProcessAndTransformResult_00e9e840(',)
ITERATORS = 'src/staging/blk_00660000_od'
DISPATCH = 'extern "C" void __cdecl Object_DispatchIteratorRange_006603a0(void* a, void* b, void* c, void* d)\n'
THROWING_DISPATCH = DISPATCH.rstrip() + ' noexcept(false)\n'
COPY_RANGE = 'Elem6605* __cdecl CopyConstructRange('
WORLD = 'src/staging/blk_00c80000_o2'
WORLD_HELPERS = ('unsigned Apply(unsigned bits, char on)',
                 'void C::bhkWorldObject_EnableCollision(',
                 'void ControllerList::RemoveNode(')
LAYER = '__declspec(noinline) bool C00624070::CFilter_QBipLayer()'
SUB_DTOR = 'SubObject_c9ad60::~SubObject_c9ad60()'
EXTRA_METHODS = (
    'template <> TESObjectREFR*& NiTArray<TESObjectREFR*, NiTNewInterface<TESObjectREFR*> >::GetAt(',
    'template <> bool BSStringT<char>::Set(const BSStringT<char>&',
)
QUAT_MUL = ('__declspec(noinline) void hkQuaternion::setMul(',)

VIEWER = 'src/havok/physics/utilities/visualdebugger/viewer/'
PAIR_SORT = 'src/staging/blk_00d20000_od_o2_nood_variant'
PAIR_SORT_BODY = 'extern "C" void Object_ProcessEntries_00d36520('
FOUR_WORDS = 'src/staging/blk_00d60000_o2'
ZERO_BODY = '__declspec(noinline) void Z0::UpdateFields_00d73400()'
# The ordinary, non-allocating placement overload belongs to <new>.
# Pin these definitions, not the tagged placement or class allocators.
PLACEMENT_NEW = {
    'src/gamebryo2.2/corelibs/nianimation/nicontrollersequence.cpp': 'void* __cdecl operator new(size_t, void* p)',
    'src/gamebryo2.2/corelibs/nimain/nifogproperty.cpp': 'void* __cdecl operator new(size_t, void* p)',
    'src/staging/blk_00c20000_o2.cpp': 'void* operator new(size_t, void* memory)',
    **{'src/staging/blk_00e40000_o2_' + suffix + '.cpp': 'void* operator new(size_t, void* p)'
       for suffix in ('gs_nogs_variant', 'gs_nogs_variant_rtm_variant', 'rtm_variant')},
}
WELD_VIEWER = VIEWER + 'collide/hkpweldingviewer_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
# Rotation begins at the transform address, translation at row 3 (+30h).
TRANSFORM_VIEWS = ('const hkVector4&hkTransform::getTranslation()const',
                   'const hkRotation&hkTransform::getRotation()const')
KD_BLOCK = 'src/staging/blk_00d80000_o2'
PIVOT = 'BoolResult hkpConstraintPivotsUtil_constraintSupportsPivotGetSet('
SET_TRANSFORM = 'void Object_ProcessEntries_00d85040('
FILL = '__declspec(noinline) extern "C" void* __cdecl FUN_00ec61c0('
KD_SHARED = (PIVOT, SET_TRANSFORM, FILL)
RAY_CAST = ('extern "C" FNV_00d99f50_Result __cdecl hkKdTreeUtils_castRayIterative('
            'const TreeData* tree, const RayVector& start, const RayVector& end, RayCollector* collector)')
COLLIDE = 'src/havok/physics/collide/'
BV_AGENT = COLLIDE + 'agent/compoundagent/bvtree/hkpbvtreeagent'
BOX_AGENT = COLLIDE + 'agent/convexagent/boxbox/hkpboxboxagent'
BV_CLOSEST = ('extern "C" void __stdcall hkpBvTreeAgent_getClosestPoints(',)
BOX_CLOSEST = ('extern "C" void __stdcall hkpBoxBoxAgent_getClosestPoints(',)
QUERY = COLLIDE + 'query/'
PROXY = 'src/staging/blk_00ca0000_o2'
PROXY_INIT = ('SubObject04::SubObject04()',)
PROXY_HELPERS = PROXY_INIT + ('AryType::AryType()', 'void* CAC980_Twin_class::TwinGet()')
FORMAT_BLOCK = 'src/staging/blk_00e60000_o2'
FORMAT_HELPERS = (
    '__declspec(noinline) int __cdecl NiDX9SystemDesc_GetBPPFromFormat(int key)',
    'int Owner::SelectFormatTileValue_Thunk(int iArg)',
    'extern float __declspec(noinline) helper()',
)


# Base files own these helpers. Each variant still provides all its
# mapped functions. No overload with a different signature moves.
FILE_RELEASE = ('void __thiscall S_00ae9290_Class::UpdateState_00ae9290()',)
MATRIX4 = 'src/havok/common/base/math/matrix/hkmatrix4_gs_ehsc_nogs_noehsc_variant'
DC_BLOCK = 'src/staging/blk_00dc0000_o2'
FLOAT_UNITS = tuple(DC_BLOCK + suffix + '.cpp' for suffix in (
    '', '_decl_variant', '_gs_ehsc_nogs_noehsc_variant',
    '_gs_ehsc_nogs_noehsc_variant_rtm_variant', '_rtm_variant',
))

COPIES = {
    # 00A53C30 and the inlined paths in 00A54440, 00A2F420 and
    # 00D53A80 call IsKeysEqual(query, stored). Keep NiControllerManager's
    # specialization, not NiTimeController's reversed argument order.
    'src/gamebryo2.2/corelibs/nianimation/nibonelodcontroller.cpp': (
        'template <>\n__declspec(noinline) bool NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::GetAt(',
    ),
    'src/gamebryo2.2/corelibs/nimain/nitimecontroller.cpp': (
        'template <class TPARENT, class TKEY, class TVAL> bool NiTMapBase<TPARENT, TKEY, TVAL>::GetAt(',
    ),
    'src/staging/blk_00d40000_o2.cpp': (
        'template <class A, class K, class V>\ninline bool NiTMapBase<A, K, V>::GetAt(',
    ),
    # NiBoneLODController owns the NiNode* -> unsigned destructor.
    # The char* list operations belong to nitpointerlistbase_h_unit.
    # Preserve all other map specializations and the shader consumers.
    'src/staging/blk_00a40000_o2.cpp': ('template <> NodePointerMap::~NiTPointerMap()',),
    'src/staging/blk_00b60000_o2.cpp': (
        'template <class Allocator, class T> inline T NiTPointerListBase<Allocator, T>::RemoveHead()',
        'template <class Allocator, class T> inline T NiTPointerListBase<Allocator, T>::RemovePos(void*& kPos)',
    ),
    # Both Pair(int,int) copies store the low and high words in order.
    # Keep the mapped 00D873B0 owner in hkdataobjectnative.
    'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp': (
        'inline Pair::Pair(int aa, int bb)',),
    # The primary STAT constructor emits the identical -30 deleting
    # adjustment at 0051B6D0 as well as both vtables. Keep that owner.
    'src/fallout_shared/tesobjectstat_o2_variant.cpp': ('TESObjectSTAT::TESObjectSTAT()',),
    # Identical Win32 code and relocations; owners are BSCore bsstring,
    # NiTransformInterpolator, bvtreestreamagent and BSMenu tilemenu.
    'src/fallout_shared/tesobjectacti.cpp': ('template <> BSStringT<char>::~BSStringT()',),
    'src/gamebryo2.2/corelibs/nimain/nioldscreenspace.cpp': (
        'inline bool NiPoint3::operator!=(const NiPoint3& point)',),
    'src/havok/physics/collide/agent/convexagent/gjk/'
    'hkppredgskfagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': (
        'const hkSweptTransform&hkMotionState::getSweptTransform()const',),
    'src/staging/blk_00700000_od.cpp': ('bool Tile::IsSpecial()',),
    # D315D0 and D406A0 both pop 16 bytes but forward to different
    # cdecl targets (D31110 and D40470). Each .cpp owns its own wrapper.
    BV_AGENT + '_ehsc_noehsc_variant.cpp': BV_CLOSEST,
    BV_AGENT + '_gs_ehsc_nogs_noehsc_variant.cpp': BV_CLOSEST,
    BV_AGENT + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': BV_CLOSEST,
    BOX_AGENT + '_gs_ehsc_nogs_noehsc_variant.cpp': BOX_CLOSEST,
    BOX_AGENT + '_gs_nogs_variant.cpp': BOX_CLOSEST,
    # Keep the inverse with its scale helper in the RTM owner. At 00DE8A47
    # the PC computes the reciprocal before comparing abs(det) to epsilon.
    MATRIX4 + '.cpp': (
        '__declspec(noinline) void hkMatrix4::ProcessAndReturnValue_00de88a0(',
        'int hkMatrix4::UpdateState_00de8910(',
    ),
    # The plain AE, C0 and DC units own these shared bodies. Leave the
    # declarations and the variant-specific entry points in each variant.
    'src/staging/blk_00ae0000_od_ob1_rtm_variant.cpp': FILE_RELEASE,
    'src/staging/blk_00ae0000_od_ob1_variant.cpp': FILE_RELEASE + ('BSFileDelete::~BSFileDelete()',),
    'src/staging/blk_00c00000_o2_rtm_variant.cpp': (
        'void EffectBaseX::vBase()',
        'void ShadowLightShader_PresetWaterFogPasses_2x()',
    ),
    DC_BLOCK + '_rtm_variant.cpp': (
        'DD470Derived::DD470Derived()',
        'void Owner::StructArrayImplementation_Object_asObject(',
    ),
    # Keep the secondary-base adjustors and deleting destructors in
    # the mapped units. The flag variants own the jobs, not these helpers.
    QUERY + 'collector/kdtreecollector/hkpkdtreecollidableraycaster_gs_ehsc_nogs_noehsc_variant.cpp': (
        'void* D979A0Make(void* pvMem)', 'FUN_00d98360::FUN_00d98360()',
    ),
    VIEWER + 'collide/hkpbroadphaseviewer_ehsc_noehsc_variant.cpp': (
        'D6AD80Object::D6AD80Object()', 'D6AD90Object::D6AD90Object()',
    ),
    PROXY + '_gs_ehsc_nogs_noehsc_variant.cpp': PROXY_INIT,
    PROXY + '_iso_variant.cpp': PROXY_HELPERS,
    PROXY + '_rtm_variant.cpp': PROXY_HELPERS,
    'src/staging/blk_00d40000_o2_rtm_variant.cpp': (
        'void Owner::hkpConstraintConstructionKit_constrainToAngularDof(int axis)',
        'int D46E50Helper::SumListValues()',
    ),
    'src/staging/blk_00d20000_o2_rtm_variant.cpp': (
        'int Object_Dispatch_Thunk(Target* pkTarget, int iArg0, int iArg1)',
        '__declspec(noinline) void Object_InitializeAgentFunctionTable_00d3dbe0(void* storage)',
        '__declspec(noinline) void __cdecl hkpListAgent_initAgentFuncInverse(CollisionAgentFunctionTable* f)',
    ),
    KD_BLOCK + '_gs_nogs_rtm_variant.cpp': KD_SHARED,
    KD_BLOCK + '_rtm_00d86300_variant.cpp': KD_SHARED + (RAY_CAST,),
    KD_BLOCK + '_rtm_variant.cpp': KD_SHARED,
    # 00D33F40 stays in the variant. The two wrappers in the base
    # dispatch to 00D339D0 and 00D33B90 with the PC collector setup.
    COLLIDE + 'agent/deprecated/convexlist/hkpconvexlistagent_rtm_variant.cpp': (
        'extern "C" void __cdecl hkpConvexListAgent_ForwardCall_00d36930()',
        'extern "C" void __cdecl hkpConvexListAgent_staticGetPenetrations(void* bodyA,',
        'extern "C" void __cdecl hkpConvexListAgent_QueryClosestPointsAfterHullTest(int a1,',
    ),
    COLLIDE + 'query/multithreaded/raycastquery/cpu/hkpcpuworldraycastjob_gs_ehsc_nogs_noehsc_variant.cpp': (
        'DF8930Object::DF8930Object()', 'NiObjectBase::NiObjectBase()',
        'NiExtraDataBase::NiExtraDataBase()', 'Derived::Derived()',
    ),
    # The base owns the format lookup, tile thunk and helper's caller.
    FORMAT_BLOCK + '_gs_ehsc_nogs_noehsc_variant.cpp': FORMAT_HELPERS,
    FORMAT_BLOCK + '_gs_nogs_rtm_variant.cpp': FORMAT_HELPERS,
    # 00C80894 calls the list removal using MemoryManager at 011F6238.
    # 00C85D20 always calls slot 49, even without an attached object.
    WORLD + '_gs_nogs_rtm_variant.cpp': WORLD_HELPERS,
    WORLD + '_rtm_variant.cpp': WORLD_HELPERS + (LAYER, SUB_DTOR),
    ITERATORS + '_decl_variant.cpp': (
        'ActorPackageData::ActorPackageData()',
        'BSSimpleList<int>* BSSimpleList_GetNext_Thunk(',
        COPY_RANGE, DISPATCH),
    POSE + '_gs_nogs_rtm_variant.cpp': POSE_HELPERS,
    POSE + '_rtm_variant.cpp': POSE_HELPERS + QUAT_MUL,
    STREAM + '_gs_nogs_variant.cpp': STREAM_HELPERS,
    STREAM + '_gs_nogs_variant_rtm_variant.cpp': STREAM_HELPERS + (
        '__forceinline void hkVector4::broadcast(',),
    STREAM + '_rtm_variant.cpp': STREAM_HELPERS,
    PIXEL + '_ehsc_noehsc_variant.cpp': TRANSFORM,
    PIXEL + '_noehsc_variant.cpp': TRANSFORM,
    PIXEL + '_rtm_variant.cpp': TRANSFORM + (
        '__declspec(noinline) char PixelComponentReader093::GetEntryData(',),
    WELD + '_ehsc_noehsc_variant.cpp': (ORDER, DIFFER),
    WELD + '_rtm_variant.cpp': (ORDER, DIFFER),
    # Keep both 00E2D440 calls and the 00E2CFE0 helper together.
    HULL + '_gs_nogs_rtm_variant.cpp': FACE_PLANE,
    HULL + '_rtm_variant.cpp': FACE_PLANE,
    RIGID + '_rtm_variant.cpp': (SCALE, DYNAMIC),
    # readKnots (00E32F10) and getMaxSizeOfCombinedDataChunks
    # (00E2FB30) use their base units' span and DMA helpers.
    SPLINE + '_gs_ehsc_nogs_noehsc_variant.cpp': (KNOT_SPAN,),
    WAVELET + '_rtm_variant.cpp': (BLOCK_INFO, PRELOAD),
    EXTRA + '.cpp': EXTRA_METHODS,
    EXTRA + '_decl_variant.cpp': EXTRA_METHODS,
    EXTRA + '_decl_variant2.cpp': EXTRA_METHODS + ('int LockExtraData::EnumToNumericValue(',),
    # The interleaved animation provider uses the 00C66320 shuffle and
    # arithmetic order, reading both arguments before storing the result.
    'src/staging/blk_00cc0000_o2.cpp': QUAT_MUL,
    'src/staging/blk_00cc0000_o2_rtm_variant.cpp': QUAT_MUL,
    'src/staging/blk_00d60000_od_o2_nood_variant_rtm_variant.cpp': QUAT_MUL,
    # 00630ED0 in teswaterlistener handles lanes 0..3 and leaves invalid
    # indices alone. Several of these copies implement only lane zero.
    'src/havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe_gs_ehsc_nogs_noehsc_variant.cpp':
        ('inline void hkVector4::broadcast(',),
    'src/havok/animation/ragdoll/utils/hkaragdollutils.cpp':
        ('inline void hkVector4::broadcast(',),
    'src/havok/common/geometryutilities/misc/hkgeometryutils_gs_nogs_variant_rtm_variant.cpp':
        ('__forceinline void hkVector4::broadcast(',),
    VIEWER + 'vehicle/hkpvehicleviewer_ehsc_noehsc_variant_rtm_variant.cpp':
        ('inline void hkVector4::broadcast(',),
    # Keep the direct column-zero view in hkpboxboxcollisiondetection.
    # The translation at +0x30 must also be reachable as column 3.
    'src/havok/physics/collide/agent/convexagent/spherebox/hkpsphereboxagent_rtm_variant.cpp':
        ('const hkVector4&hkTransform::getColumn(',) + TRANSFORM_VIEWS,
    WELD_VIEWER: TRANSFORM_VIEWS + (
        'hkpShapeType hkpShape::getType()const',
        'const hkTransform&hkMotionState::getTransform()const',
        'const hkTransform&hkpMotion::getTransform()const',
        # The two helper hops (+E0h and +10h) reach the same transform
        # as the direct rigid-body view at +F0h (PC 00D6286A).
        'inline const hkTransform&hkpRigidBody::getTransform()const',
    ),
    'src/havok/physics/constraintsolver/constraint/contact/hkpsimplecontactconstraintinfo_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp':
        ('__forceinline const hkVector4& hkTransform::getColumn(',),
    'src/havok/physics/dynamics/motion/util/hkprigidmotionutil_rtm_variant.cpp':
        ('__forceinline const hkVector4& hkTransform::getColumn(',),
    FORMAT_BLOCK + '_rtm_variant.cpp':
        ('__forceinline const hkVector4& hkTransform::getColumn(',) + FORMAT_HELPERS,
    # Keep the PC virtual +0x214 dispatch and controller +0x410 field
    # in middlehighprocess.cpp. The variant owns acquisition at 0091B700.
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': (
        'bool PackageProcessView::MiddleHighProcess_CheckforNewPackage(',
        'void MiddleHighProcessExt::MiddleHighProcess_LoadSitSleepIdle(',
        'bool ActProcess::MiddleHighProcess_ProcessActivate(',
        'bool UseProcess::MiddleHighProcess_ProcessEscortOneHour(',
    ),
    # All six references are in the base solver. Keep its memory-router
    # and step views together, distinct from the mapped raw-pointer APIs.
    SIMULATION + '_ehsc_noehsc_variant.cpp': SOLVER,
    SIMULATION + '_rtm_variant.cpp': SOLVER + (
        '__declspec(noinline) int __cdecl hkLs_localizedSolveToi(const EventQuery&',
    ),
    TRACK + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': COUNTERS,
    TRACK + '_rtm_variant.cpp': COUNTERS + (
        '__declspec(noinline) void hkaTrackAnalysis_calcDynamicStatsQsTransform(',
    ),
    'src/havok/common/serialize/data/hkdataobject_rtm_variant.cpp': (
        'void __thiscall ValueHolder::SetValue(',
        'ObjectValue::ObjectValue(void* value) : object(value)',
        '__declspec(noinline) DataClassResult* DataClassResult::SetField00(',
    ),
    # These RTM copies match the stack and shape accessors emitted by
    # actor, hkostream and hkpbvtreestreamagent, including relocations.
    'src/havok/physics/collide/agent3/collectioncollection3/'
    'hkpcollectioncollectionagent3_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': (
        'void hkStackMemory::deallocateStack(void*p)',
        'hkpShapeType hkpShape::getType()const',
        'void hkpShape::getAabb(const hkTransform&localToWorld,hkReal tolerance,hkAabb&out)const',
    ),
    # PathBuilder and PathSmootherPOV own 006ABFC0 and 006B35F0.
    # Placement delete already comes from <new>; keep the declarations.
    'src/staging/blk_006a0000_od.cpp': (
        'template <> BSSimpleArray<PathingLocation, 1024>::~BSSimpleArray()',
        'template <> BSSimpleArray<PathSmootherPOVAvoidanceNode>::~BSSimpleArray()',
        'void operator delete(void*, void*)\n{',
    ),
    # 00C7E3B0 belongs to the non-RTM unit (typed array growth and
    # a 37-bucket bone map). Both TempArray destructors are identical.
    'src/fallout/ai/actor_o2_nood_variant_rtm_variant.cpp': (
        'TempArray::~TempArray()',
        'void AnimationOwner::bhkRagdollController_CreateSGSkeleton()',
    ),
    'src/staging/blk_005e0000_od_ctx_variant.cpp': (
        'FUN_005eee10::~FUN_005eee10()',
        'void BGSEntryPointFunction_MultiplyValueFunction(',
        'Derived* Derived::UpdateState_005e63f0()',
        'Holder* Holder::BGSEntryPointFunctionData_BGSEntryPointFunctionData()',
    ),
}


def connect_float_reader(text, path):
    from x86_doors import edit
    # 00DCC5C0 passes the stream at +8 to 00DCC3B0. The int overload
    # and its dummy caller are compiler-matching scaffolding only.
    start = text.index('struct stub_cls\n')
    end = text.index('class FUN_00dcc5c0_cls\n', start)
    fixture = text[start:end]
    if any(fixture.count(s) != 1 for s in ('float stub_caller(', 'float readFloat(int reader)',
                                          'extern "C" int stub_val(void);')):
        raise ValueError('Recheck float reader support in ' + path)
    decl = 'struct TokenReader;\n'
    if path == FLOAT_UNITS[0]:
        decl += 'static float readFloat(TokenReader* reader);\n'
        # 00ECDF2D forwards text, end pointer and null locale to _strtod_l.
        text = edit(text, 'double FUN_00ecdf2d(const char* s, char** end);', '#include <stdlib.h>')
        text = edit(text, 'FUN_00ecdf2d((char*)buf.w, 0)', '::strtod((char*)buf.w, nullptr)')
    text = edit(text, fixture, decl)
    layout = definition(text, 'class FUN_00dcc5c0_cls\n') + ';'
    typed = edit(layout, 'int m_08;', 'TokenReader* m_08;')
    return edit(text, layout, typed + '\nstatic_assert(offsetof(FUN_00dcc5c0_cls, m_08) == 8);')


def variant_helpers(text, path):
    if path == 'src/staging/blk_00ec0000_o2.cpp':
        from x86_doors import edit
        # ECCF00 calls the old CRT's private doexit(0, quick=1, return=1).
        # /MT already provides the matching public entry in libucrt(exit.obj).
        return edit(text, '''extern "C" void __cdecl doexit(int code, int quick, int retcaller);

// @fnv 0x00eccf00
// src: COMMUNITY 0x00eccf00
extern "C" void __cdecl _c_exit(void)
{
    doexit(0, 1, 1);
}''', '''// PC 00ECCF00: _c_exit is owned by the selected static runtime.
#include <process.h>''')
    if path == 'src/bsshader/mtrenderingsystem_o2_variant.cpp':
        from x86_doors import edit
        # 00BA3587: [esp+D8h] is the +C0h slot of the culler at esp+18h.
        # Only Main::DrawWorld_DrawScene needs the 00874460 member here.
        text = edit(text, '''inline void BSCullingProcess::SetCompoundFrustum(TaskArg1* frustum)
{
    unkC0 = reinterpret_cast<int>(frustum);
}''', '''static_assert(offsetof(BSCullingProcess, unkC0) == 0xc0);
static_assert(offsetof(BSCullingProcess, m_acRendererDataA) == 0xc4);''')
        text = edit(text, 'culling.SetCompoundFrustum(reinterpret_cast<::TaskArg1*>(a2));',
                    'culling.unkC0 = reinterpret_cast<int>(a2);')
    text = ragdoll(text, path)
    text = debug_display(text, path)
    text = nav_indices(text, path)
    text = render_lists(text, path)
    text = actor_construction(text, path)
    text = string_owners(text, path)
    text = filter_entries(text, path)
    text = callback_entries(text, path)
    text = menu_strings(text, path)
    text = all_contacts(text, path)
    text = contact_refs(text, path)
    text = hit_caster(text, path)
    text = inline_string(text, path)
    text = grid_owners(text, path)
    text = shape_entries(text, path)
    text = release_entries(text, path)
    text = media_entries(text, path)
    text = blur_entries(text, path)
    text = mesh_secondary(text, path)
    text = phantom_world(text, path)
    text = aabb_removal(text, path)
    text = reference_name(text, path)
    text = base_calls(text, path)
    text = placeable_water(text, path)
    text = pair_map(text, path)
    text = model_deletion(text, path)
    text = npc_entries(text, path)
    text = statistics_process(text, path)
    text = inventory_display(text, path)
    text = say_command(text, path)
    text = tree_entries(text, path)
    text = spline_tree(text, path)
    text = branch_storage(text, path)
    text = pair_owners(text, path)
    text = position_entries(text, path)
    text = transform_owners(text, path)
    text = spline_copies(text, path)
    text = land_buffers(text, path)
    text = box_shape(text, path)
    if path == 'src/bsshader/imagespaceshaderhdr_h_unit.cpp':
        from x86_doors import edit
        # HDRDownSample4: 010B4114[0] adjusts this by -6C and jumps
        # to 010B4138[0]. The VC9 driver instead targets a void method
        # on a separate type, losing both the deleting flags and result.
        text = edit(text, '''struct FUN_00b90ca0_BaseB
{
    virtual void unk00();
};''', '''struct FUN_00b90ca0_BaseB
{
    virtual ~FUN_00b90ca0_BaseB();
};''')
        start = text.index('// Adjustor thunk:', text.index('FUN_00b90ca0::~FUN_00b90ca0()'))
        end = text.index('namespace fnv_00b90e60 {', start)
        driver = text[start:end]
        if driver.count('// @fnv ') != 1 or '// @fnv 0x00b90cd0' not in driver:
            raise ValueError('Recheck HDR downsample secondary destructor')
        text = edit(text, driver, '''// 00B90CD0 is emitted by the secondary virtual destructor.
static_assert(sizeof(FUN_00b90ca0_BaseA) == 0x6c);
static_assert(sizeof(FUN_00b90ca0) == 0xd0);

''')
    if path == 'src/staging/blk_00ca0000_o2.cpp':
        from x86_doors import edit
        text = edit(text, '''struct SStringPtr
{
    unsigned tagged;
    void* UpdateState_00cb0c10(const char* s);
};''', '#include "fnv_win32_tagged_slot.h"')
    if path.startswith('src/staging/blk_00e40000_o2') and path.endswith('.cpp'):
        from x86_doors import edit
        # 00E4AF50 adds 14h to this and jumps to 00CB0C10 (ret 4).
        # The second field is a tagged string slot, not a second vtable.
        first = text.index('// add ecx,0x14; jmp FUN_00cb0c10')
        last = text.index('extern int DAT_010ec1fc;', first)
        slot = '''#include "fnv_win32_tagged_slot.h"
struct S_00e4af60_class {
    void* unk00;
    short unk04;
    short unk06;
    void* unk08;
    int unk0c;
    int unk10;
    SStringPtr name;
    S_00e4af60_class* InitializeFields_00e4af60();
    void* ForwardCall_00e4af50(const char* text);
};
static_assert(offsetof(S_00e4af60_class, name) == 0x14);
'''
        if path == 'src/staging/blk_00e40000_o2.cpp':
            slot += '''// @fnv 0x00e4af50
void* S_00e4af60_class::ForwardCall_00e4af50(const char* text)
{
    return name.UpdateState_00cb0c10(text);
}
'''
            text = edit(text, 'this->unk14.FUN_00cb0a60();', 'FnvHkTagged::construct(&name.tagged);')
        text = text[:first] + slot + text[last:]
    if path in ('src/havok/common/base/types/hkrefvariant.cpp', 'src/staging/blk_00da0000_o2.cpp'):
        from x86_doors import edit
        # These unrelated VC9 register-allocation drivers aren't game entry points.
        # The real 00D48620 caller still needs the private 00D48560 implementation.
        text = edit(text, definition(text, 'int stub_caller(void)'), '')
        if path.endswith('/hkrefvariant.cpp'):
            start = text.index('extern "C" int stub_a(void);')
            end = text.index('// If enable is set,', start)
            text = text[:start] + 'static_assert(sizeof(SetBlk) == 8 && offsetof(SetBlk, f06) == 6);\n' + text[end:]
        else:
            # 00DB0DB0 has no other local caller. Emit the table lookup itself.
            # S00db0aa0_Entry still needs its own stub_val declaration.
            sig = '__declspec(noinline) int* Runtime_GetMaskedValue_00db0db0('
            text = edit(text, 'static ' + sig, sig)
    if path == 'src/staging/blk_00d40000_o2.cpp':
        # Use the shared hkVector4.h four-lane assignment like the actor
        # and projectile callers. A second out-of-line body conflicts with it.
        from x86_doors import edit
        text = edit(text, '''// This unit supplies the original out-of-line vector assignment at 0x00d54e40.
#define FNV64_HKVECTOR4_OWN_ASSIGN
''', '')
        text = edit(text, '''// @fnv 0x00d54e40
void hkVector4::operator=(const hkVector4& vector)
{
    m_vComponents = vector.m_vComponents;
}''', '// 00D54E40: shared hkVector4.h assignment.')
    if path == 'src/havok/physics/constraintsolver/solve/hkpsolver_gs_nogs_ctx_variant.cpp':
        # Keep the scalar constructor in the 005DBF20 unit. The solver
        # still owns the HkQuad overload, broadcast and scalar conversion.
        from x86_doors import edit
        text = edit(text, 'FUN_005dbf20(hkReal x){m_vValue=_mm_load_ss(&x);}',
                    'FUN_005dbf20(hkReal x);')
    text = point_storage(text, path)
    text = trivial_arrays(text, path)
    text = island_viewer(text, path)
    text = contact_deletion(text, path)
    text = reader_com(text, path)
    text = form_secondary(text, path)
    text = auto_calc(text, path)
    text = armor_record(text, path)
    text = model_cleanup(text, path)
    text = trap_delete(text, path)
    text = avoid_array(text, path)
    text = actor_queue(text, path)
    text = listener_delete(text, path)
    text = av_flags(text, path)
    text = shader_maps(text, path)
    text = scene_calls(text, path)
    text = bone_subset(text, path)
    text = matrix_products(text, path)
    text = hk_variant_owners(text, path)
    text = handler_deletion(text, path)
    text = capsule_tables(text, path)
    text = face_control(text, path)
    text = listbox_base(text, path)
    text = viewer_deletion(text, path)
    text = collector_owners(text, path)
    text = cast_delete(text, path)
    text = filter_delete(text, path)
    text = reference_guards(text, path)
    text = mapped_copies(text, path)
    text = sequence_calls(text, path)
    text = bound_owners(text, path)
    text = pointer_lifetime(text, path)
    text = fixed_string(text, path)
    text = havok_listeners(text, path)
    text = constraint_filter(text, path)
    text = havok_helpers(text, path)
    text = viewer_bases(text, path)
    text = shape_display(text, path)
    text = viewer_motion(text, path)
    text = shape_builder(text, path)
    text = display_convex(text, path)
    text = display_sphere(text, path)
    text = builder_arrays(text, path)
    text = shape_registry(text, path)
    text = display_box(text, path)
    text = display_cylinder(text, path)
    text = atomic_exchange(text, path)
    text = compare_swap(text, path)
    text = scene_lock(text, path)
    text = scene_state(text, path)
    text = scene_defaults(text, path)
    text = display_capsule(text, path)
    if path in (PAIR_SORT + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
                PAIR_SORT + '_iso_variant.cpp', PAIR_SORT + '_rtm_variant.cpp'):
        text = text.replace(definition(text, PAIR_SORT_BODY), '', 1)
    if path in (FOUR_WORDS + suffix for suffix in (
            '.cpp', '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
            '_gs_nogs_variant.cpp', '_gs_nogs_variant_rtm_variant.cpp', '_rtm_variant.cpp')):
        text = connect_zero_words(text, path)
    if path in PLACEMENT_NEW:
        signature = PLACEMENT_NEW[path]
        body = definition(text, signature)
        param = signature.split()[-1].rstrip(')')
        if body[len(signature):].split() != ['{', 'return', param + ';', '}']:
            raise ValueError('Unexpected placement new body in ' + path)
        text = '#include <new>\n' + text.replace(body, '', 1)
    text = game_variants(text, path)
    text = tree_vectors(text, path)
    if path == WELD_VIEWER:
        from x86_doors import edit
        text = edit(text, '};const hkTransform&hkMotionState::getTransform()const',
                    '};\nconst hkTransform&hkMotionState::getTransform()const')
    if path == 'src/fallout/ai/actor_o2_nood_variant.cpp':
        from x86_doors import edit
        # Map storage is Gamebryo-owned. Skeleton arrays grow via the
        # router heap at 00C908C0, not the other local reserve overloads.
        text = edit(text, 'void* __cdecl NiMalloc(unsigned int size);', '')
        text = edit(text, 'void __cdecl NiFree(void* p);', '')
        text = edit(text, 'NiMalloc(uiSize)', '_NiMalloc_00aa1070(uiSize)')
        text = edit(text, 'NiFree(m_ppkHashTable)', '_NiFree_00aa10f0(m_ppkHashTable)')
        text = edit(text, 'int __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);', '')
        text = edit(text, 'hkArrayUtil__reserve(alloc, this,', '::hkArrayUtil::_reserve(*alloc, this,', 2)
        text = '#include "fnv_native_allocator.h"\n' + text
    if path in FLOAT_UNITS:
        text = '#include <stddef.h>\n' + connect_float_reader(text, path)
    text = linear_cast(text, path)
    if path == 'src/staging/blk_00d40000_o2.cpp':
        text = connect_enum_list(text)
    if path == KD_BLOCK + '.cpp' or PIVOT in COPIES.get(path, ()):
        text = connect_kd_tree(text, path)
    if path == FORMAT_BLOCK + '.cpp' or FORMAT_HELPERS[0] in COPIES.get(path, ()):
        text = connect_format_lookup(text, path)
    if path == WORLD + '.cpp':
        text += CONTROLLER_LIFETIME
    if path == ITERATORS + '.cpp':
        text = connect_iterators(text)
    if path == POSE + '.cpp' or POSE_HELPERS[0] in COPIES.get(path, ()):
        # 00A5B790 and the final 00CCC980 array cleanup use the same heap.
        from x86_doors import edit
        text = edit(text, 'void __cdecl FreeStorage(void*);', '')
        text = edit(text, 'void* __cdecl NiMalloc(unsigned);', '')
        text = edit(text, 'FreeStorage(', '_NiFree_00aa10f0(', 2)
        text = edit(text, 'NiMalloc(', '_NiMalloc_00aa1070(')
        text = '#include "fnv_native_allocator.h"\n' + text
    if path == WELD + '.cpp':
        # 00DDCDA0 loads left then right; FCOMPP tests ST(0) (right)
        # against ST(1) (left). Equality and unordered both return false.
        old = definition(text, ORDER)
        if old.count('left.key > right.key') != 1:
            raise ValueError('Unexpected histogram comparator')
        text = text.replace(old, old.replace('left.key > right.key', 'left.key < right.key'), 1)
    if path == RIGID + '.cpp':
        # 00C8CDF0: two x87 multiplies before the float spill, so
        # the 3x3 matrix uses scale cubed, not the squared intermediate.
        old = definition(text, SCALE)
        square = 'float s2 = afScale * afScale;'
        if old.count(square) != 1 or old.count('*= s2;') != 3:
            raise ValueError('Unexpected rigid body scale implementation')
        new = old.replace(square, 'float cube = static_cast<float>(double(afScale) * afScale * afScale);')
        text = text.replace(old, new.replace('*= s2;', '*= cube;'), 1)
    for signature in COPIES.get(path, ()):
        text = text.replace(definition(text, signature), '', 1)
    return text


def connect_zero_words(text, path):
    from x86_doors import edit
    text = edit(text, definition(text, ZERO_BODY), '')
    text = edit(text, definition(text, 'struct Z0\n') + ';', '')
    if path == FOUR_WORDS + '.cpp':
        # D73410 writes four zero words then calls D73400 on the
        # same storage. Both steps matter; do not cast to a local Z0.
        old = definition(text, 'class FUN_00d73410\n') + ';'
        text = edit(text, old, '''class FUN_00d73410 {
  public:
    FUN_00d73400_cls fields;
    FUN_00d73410();
};
static_assert(sizeof(FUN_00d73410) == 16);''')
        old = definition(text, 'FUN_00d73410::FUN_00d73410()')
        text = edit(text, old, '''FUN_00d73410::FUN_00d73410() : fields{}
{
    fields.UpdateFields_00d73400();
}''')
    return text


def connect_enum_list(text):
    from x86_doors import edit
    # 00D46E50 and 00D46E90 both call 00D46E30, which never adds
    # the field at +0. Preserve the mapped names with a single layout.
    node = definition(text, 'struct D46E50Node\n{') + ';'
    helper = definition(text, 'struct D46E50Helper\n{') + ';'
    count = definition(text, 'int D46E50Helper::SumListValues()')
    for block in (node, helper, count):
        text = edit(text, block, '')
    text = edit(text, 'class hkEntryListD46E\n{\n  public:\n    int SumListValues() const;\n'
                '    hkNamedEntryD46E* hkClass_getEnum(int enumIndex);',
                '''struct D46E50Node : hkListNodeD46E {
    int hkClass_getEnum(int enumIndex);
};
class hkEntryListD46E : public D46E50Node
{
  public:''')
    text = edit(text, 'hkNamedEntryD46E* pkEntry = hkClass_getEnum(i);',
                'auto* pkEntry = reinterpret_cast<hkNamedEntryD46E*>(hkClass_getEnum(i));')
    old = definition(text, 'int D46E50Node::hkClass_getEnum(int enumIndex)')
    return edit(text, old, '''static_assert(sizeof(hkListNodeD46E)==24 &&
              offsetof(hkListNodeD46E, m_next)==4 && offsetof(hkListNodeD46E, m_10)==16 &&
              offsetof(hkListNodeD46E, m_iElementCount)==20, "enum chain");
int D46E50Node::hkClass_getEnum(int enumIndex)
{
    int d = enumIndex - SumListValues();
    for (const hkListNodeD46E* node = this; node; node = node->m_next) {
        d += node->m_iElementCount;
        if (d >= 0)
            return node->m_10 + d * 20;
    }
    return m_10;
}''')


def connect_kd_tree(text, path):
    from x86_doors import edit
    # The fifth push at 00D99F50 is the hidden destination for a
    # non-trivial one-byte result, not a separate scratch parameter.
    old = ('extern "C" void __cdecl hkKdTreeUtils_castRayIterative(unsigned char* scratch, '
           'const FNV_00d99f50_Entry* entry, void* context, void* left, void* right);')
    if path != KD_BLOCK + '.cpp':
        return edit(text, old, '')
    if text.count(RAY_CAST + ' {') != 1:
        raise ValueError('Unexpected KD traversal definition')
    text = edit(text, old, 'struct TreeData; struct RayVector; struct RayCollector;\n'
                'namespace RayTraversal { ' + RAY_CAST + '; }\n'
                'static_assert(sizeof(FNV_00d99f50_Result) == 1, "KD ray result");')
    return edit(text, '''unsigned char temporary;
            hkKdTreeUtils_castRayIterative(&temporary, entry, start, end, collector);''',
                '''unsigned char temporary = RayTraversal::hkKdTreeUtils_castRayIterative(
                reinterpret_cast<const TreeData*>(entry), *static_cast<const RayVector*>(start),
                *static_cast<const RayVector*>(end), static_cast<RayCollector*>(collector)).flag;''')


def connect_format_lookup(text, path):
    from x86_doors import edit
    # 00E7AF05 / 00E7AF49 and 00E7BA0E all call the mapped 00E7ACB0.
    # The staging switch disagrees even for DXT1 and format 21.
    name = 'NiDX9SystemDesc_GetBPPFromFormat'
    qualified = '::fnv_00e7acb0::texture_format_entry::' + name
    if path == FORMAT_BLOCK + '.cpp':
        text = edit(text, definition(text, FORMAT_HELPERS[0]), '')
        text = edit(text, name + '(item->m_key)', qualified + '(item->m_key)', 2)
    if path != FORMAT_BLOCK + '_gs_ehsc_nogs_noehsc_variant.cpp':
        text = edit(text, 'int __cdecl ' + name + '(int name) throw();', '')
        text = edit(text, name + '(d.format)', qualified + '(d.format)')
    return ('namespace fnv_00e7acb0 { namespace texture_format_entry { int __cdecl '
            + name + '(int); } }\n' + text)


def connect_iterators(text):
    from x86_doors import edit
    # The two dispatchers use different strides. Only 006603A0 calls
    # 006605D0 (+0x58); leave the 0x1C path through 00660510 alone.
    text = edit(text, 'extern "C" void __cdecl CopyConstructRange(void* a1, void* a2, void* a3, void* a4, bool a5, bool a6);', '')
    old = definition(text, DISPATCH)
    text = edit(text, old, '')
    text = edit(text, 'struct NonscalarTag6605\n{\n};', 'struct NonscalarTag6605 { bool value; };')
    text = edit(text, 'struct CheckedTag6605\n{\n};', 'struct CheckedTag6605 { bool value; };')
    # /EHsc treats ordinary extern "C" calls as nonthrowing. The range
    # routine explicitly destroys its constructed prefix and rethrows.
    text = edit(text, DISPATCH.rstrip() + ';', THROWING_DISPATCH.rstrip() + ';')
    return text + '\n' + THROWING_DISPATCH + '''{
    static_assert(sizeof(Elem6605)==0x58);
    NonscalarTag6605 tag{std_Move_cat_unsigned_char(&a, &c)};
    auto last = static_cast<Elem6605*>(CallWithFlag(&b));
    auto first = static_cast<Elem6605*>(CallWithFlag(&a));
    std6605::CopyConstructRange(first, last, static_cast<Elem6605*>(c),
                               *static_cast<Alloc6605*>(d), tag, CheckedTag6605{false});
}
'''


# 006E5CC0 releases the old value before retaining a different controller.
# 004EE840 -> 004EE920 detaches the tail before destroying each element;
# 004EE360 -> 00401030 frees it through the same 011F6238 manager.
CONTROLLER_LIFETIME = '''
static_assert(sizeof(ControllerPtr)==4 && sizeof(ControllerList)==8);
ControllerPtr& ControllerPtr::operator=(const ControllerPtr& other)
{
    if (m_pObject != other.m_pObject) {
        if (m_pObject)
            m_pObject->DecRefCount();
        m_pObject = other.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    return *this;
}

ControllerList::~ControllerList()
{
    while (next) {
        ControllerList* following = next->next;
        next->next = nullptr;
        next->~ControllerList();
        _g_memoryManager.Deallocate(next);
        next = following;
    }
    item = ControllerPtr(nullptr);
}
'''
