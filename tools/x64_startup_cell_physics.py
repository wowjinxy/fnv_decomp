"""Bind PC cell collision data to owning native pointers in both Windows builds."""

from x64_startup_tasks import replace_region
from x64_startup_contacts import port_contacts


def collision_keys(source, path):
    if not path.startswith('src/'):
        return source
    # Some units still have local RTTI stand-ins. These calls only compare
    # addresses. Preserve the parameter type, not a duplicate descriptor.
    original = source
    source = source.replace('reinterpret_cast<const char*>(DAT_01267b70)',
                            'FnvCollision::BaseType()->m_pcName')
    source = source.replace('pkHk->hkpWorldObject_removeProperty(DAT_01267b70)',
                            'pkHk->hkpWorldObject_removeProperty(FnvCollision::BaseType())').replace(
        'pkHk->AddEntry(DAT_01267b70,', 'pkHk->AddEntry(FnvCollision::BaseType(),')
    for name, key in (('DAT_01267b70', 'BaseType'), ('g_012043f8', 'ObjectType'), ('DAT_012043f8', 'ObjectType')):
        source = source.replace('&' + name, f'FnvCollision::LegacyKey<decltype(&{name})>(FnvCollision::{key}())')
    if source != original:
        return '#include "fnv_collision_keys.h"\n' + source
    return source


def port_cell_physics(source, path):
    source = port_contacts(source, path)
    if path == 'include/bhkCollisionObject.h':
        # MSVC encodes class vs. struct in the symbol. Match hkpRigidBody.h
        # even in units that see this forward declaration first.
        return source.replace('struct hkpRigidBody;', 'class hkpRigidBody;')
    if path == 'include/bhkNiCollisionObject.h':
        return source.replace('  public:', '''  public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;''', 1)
    if path == 'src/bshavok/bhkcollisionobject_h_unit.cpp':
        return '#include "fnv_native_collision_lookup.inl"\n'
    if path == 'src/bshavok/bhkcollisionobject_h_unit_o2_variant.cpp':
        return replace_region(source, '// @fnv 0x0056d5b0', 'void* __fastcall NiRTTI_UpdateState_00c6b910')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        for address in ('011f4ad4', '01267b70', '012043f8', '01268168'):
            source = source.replace(f'GlobalObjectO2_00a7b610 g_{address}(g_{address}_arg0, g_{address}_arg1);', '')
        return source
    if path == 'src/gamebryo2.2/corelibs/nimain/nishader.h':
        # 004b5a50 is a collision property lookup, not a shader type cast.
        return replace_region(source, '// @fnv 0x004b5a50', '#pragma optimize("", on)')
    if '012043f8' in source or '01267b70' in source:
        source = collision_keys(source, path)
    if path == 'src/fallout_shared/havok/decalcaster.cpp':
        return '#include "fnv_native_decal_collision.inl"\n'
    if path == 'src/fallout_shared/tes.cpp':
        source = replace_region(source, 'namespace fnv_00457620 {', 'namespace fnv_00457be0 {', '''
// 00457620 / 004511e0: use the live grid, not a second worldspace
// lookup. State 2 through 6 accepts the non-strict check used here.
static TESObjectCELL* ContactLandCell(const NiPoint3& pos)
{
    if (!g_TES || !g_TES->pGridCellA)
        return nullptr;
    return g_TES->pGridCellA->cells.LandCell(pos.x, pos.y, g_TES->iCurrentGridX, g_TES->iCurrentGridY);
}

// 00457720 / 00457880. Query live terrain; a cached texture must not
// survive a grid unload or a switch to another world at the same XY.
unsigned int FnvCollision::LandMaterial(const NiPoint3& pos)
{
    auto* cell = ContactLandCell(pos);
    auto* land = cell ? cell->GetLandscape() : nullptr;
    return land ? land->GetContactMaterial(pos) : 2u;
}

NiAVObject* FnvCollision::LandParent(const NiPoint3& pos)
{
    auto* cell = ContactLandCell(pos);
    if (!cell || cell->cCellState < 2 || cell->cCellState > 6)
        return nullptr;
    auto* land = cell->GetLandscape();
    auto* geometry = land ? land->GetGeometry_0053f0e0(pos) : nullptr;
    return geometry ? geometry->m_pkParent : nullptr;
}

''')
        return '#include "fnv_collision_keys.h"\n#include "NiGeometry.h"\n#include "NiNode.h"\n' + source
    if path == 'src/fallout/interface/fovatseffectmanager_od_variant.cpp':
        source = replace_region(source, 'struct NiAVObject;\n\nstruct RefLike', 'struct VQueryObj', '''void* hkpGetRigidBody(const void*);
void* hkpGetPhantom(const void*);
float HK2NI(float);

// 004b5820: group 1 terrain fallback applies only if no collision
// wrapper was found, not if a wrapper has a null scene node.
void* __cdecl GetAVObjectForCollidable(void* collidable)
{
    auto* body = static_cast<hkpRigidBody*>(hkpGetRigidBody(collidable));
    if (!body)
        return FnvCollision::PhantomScene(static_cast<hkpWorldObject*>(hkpGetPhantom(collidable)));
    if (auto* attachment = FnvCollision::RigidCollision(body))
        return attachment->m_pkSceneObject;
    const auto& handle = static_cast<hkpCollidable*>(collidable)->m_broadPhaseHandle;
    if ((handle.m_collisionFilterInfo >> 16) != 1)
        return nullptr;
    const auto& xyz = body->m_motion.m_kMotionState.m_transform.m_vTranslation;
    NiPoint3 pos;
    pos.x = HK2NI(xyz.m128_f32[0]);
    pos.y = HK2NI(xyz.m128_f32[1]);
    pos.z = HK2NI(xyz.m128_f32[2]);
    return FnvCollision::LandParent(pos);
}

''')
        return '''#include "fnv_collision_keys.h"
#include "NiCollisionObject.h"
#include "NiAVObject.h"
#include "hkpRigidBody.h"
''' + source
    if path == 'src/staging/blk_00620000_od.cpp':
        source = replace_region(source, 'namespace fnv_006232f0 {', 'float __fastcall TESObjectREFR_GetByteIndexedTableValue')
        return replace_region(source, 'struct Obj\n{\n    int __thiscall FUN_006815c0();', 'struct S_006265c0_Q')
    if path == 'src/fallout_shared/bgsdecalmanager.cpp':
        source = replace_region(source, '    DecalNode* GetCollisionFlags(int aiIndex);', '};')
        source = source.replace('DecalNode* pHitTmp = DAT_011c57e0->GetCollisionFlags(i);', '''FnvCollision::DecalHit hit;
                auto* pHitTmp = reinterpret_cast<DecalNode*>(FnvCollision::DecalObject(
                    reinterpret_cast<const hkpAllCdPointCollector*>(DAT_011c57e0), i, hit));''')
        source = source.replace('DAT_011c57e0->SetTileSetValues(i, &kHitPos, &kHitNormal);', '''kHitPos.x = hit.position[0]; kHitPos.y = hit.position[1]; kHitPos.z = hit.position[2];
                    kHitNormal.x = hit.normal[0]; kHitNormal.y = hit.normal[1]; kHitNormal.z = hit.normal[2];''')
        return '#include "fnv_collision_keys.h"\n' + source
    if path == 'src/fallout_shared/globalfunc.cpp':
        source = replace_region(source, 'int __fastcall hkpCollidable_getType(const void* collidable);',
                                '// @fnv 0x004b5fa0', '''// 004b5950 and 004b59f0: only resolve the expected broad-phase type.
static void* CollidableOwner(const void* object, int type)
{
    auto* item = static_cast<const hkpCollidable*>(object);
    return item && item->m_broadPhaseHandle.m_type == type
        ? const_cast<void*>(FnvCollision::Owner(item)) : nullptr;
}

void* __cdecl hkpGetPhantom(const void* object) { return CollidableOwner(object, 2); }
void* __cdecl hkpGetRigidBody(const void* object) { return CollidableOwner(object, 1); }

''')
        source = replace_region(source, '// @fnv 0x004b59a0', '// @fnv 0x004b5f60')
        source = replace_region(source, 'int __fastcall GetCharAtOffset4(int);', 'namespace fnv_004b4d10 {')
        return '#include "fnv_collision_lookup.h"\n#include "hkpCollidable.h"\n' + source
    if path == 'include/bhkWorld.h':
        source = source.replace('#include "bhkSerializable.h"', '''#include "bhkSerializable.h"
#include "fnv_physics_batch.h"
class hkpEntity;
class hkpPhantom;
class hkpConstraintInstance;
class hkpAction;''')
        source = source.replace('void bhkWorld_AddEntities(void* p,', '''void ProcessPendingItems();
    void AddConstraint(hkpConstraintInstance*);
    void AddBatchedPhantoms();
    void DrainEntities(bool partial);
    void bhkWorld_AddEntities(hkpEntity** p,''')
        source = source.replace('unsigned int iBatchAdd;', 'unsigned int iBatchAdd = 0;').replace(
            'unsigned int iBatchRemove;', 'unsigned int iBatchRemove = 0;')
        return replace_region(source, '    void* pEntityBatch;', '    char _pdbpad_54', '''    FnvPhysics::Queue<hkpEntity, FnvPhysics::Entities> adds;
    FnvPhysics::Queue<hkpPhantom, FnvPhysics::Phantoms> phantoms;
    FnvPhysics::Queue<hkpAction, FnvPhysics::Actions> actions;
    FnvPhysics::Queue<hkpConstraintInstance, FnvPhysics::Constraints> constraints;
    FnvPhysics::Queue<hkpEntity, FnvPhysics::Entities> removals;
''')
    if path == 'src/fallout/ai/processlists.cpp':
        return source.replace('else if (iEntityRemoveBatchCount > 0u && !arg)', 'else if (removals.count && !arg)')
    if path == 'include/bhkPhantom.h':
        return source.replace('    virtual ~bhkPhantom();', '''    virtual ~bhkPhantom();
    unsigned char batchFlags = 0; // PC 00c676e0, 00c67bc0: separate from iFlags''')
    if path == 'include/hkpWorld.h':
        return source.replace('class hkpWorldCinfo;', '''class hkpWorldCinfo;
class hkpAction;
class hkpConstraintInstance;''').replace('    void lockCriticalOperations();', '''    void addEntityBatch(hkpEntity**, int count, int activation);
    void removeEntityBatch(hkpEntity**, int count);
    hkBool removeEntity(hkpEntity*);
    void findInitialContactPoints(hkpEntity**, int count);
    void addPhantomBatch(hkpPhantom**, int count);
    void removePhantomBatch(hkpPhantom**, int count);
    void removePhantom(hkpPhantom*);
    hkpAction* addAction(hkpAction*);
    void removeAction(hkpAction*);
    void* addConstraint(hkpConstraintInstance*);
    hkBool removeConstraint(hkpConstraintInstance*);
    void lockCriticalOperations();''')
    if path == 'src/havok/physics/dynamics/world/hkpworldobject.cpp':
        source = replace_region(source, '// m_kProperties has 16-byte records:', 'template <class T>',
                                'using WorldObjectProperty = hkpProperty;\n\n')
        return source.replace('reinterpret_cast<WorldObjectProperty*>(m_properties.m_data)', 'm_properties.m_data').replace(
            'reinterpret_cast<hkArray<WorldObjectProperty>&>(m_properties)', 'm_properties')
    if path == 'include/hkpWorldObject.h':
        return source.replace(
            'class hkpProperty;', '''// Native property key, followed by the original 64-bit value.
class hkpProperty
{
public:
    void* m_key;
    struct alignas(8) Value { unsigned int m_kPointA, m_kPointB; };
    Value m_uiFilterValue;
};
static_assert(sizeof(hkpProperty) == 16);''')
    if path == 'src/fallout_shared/globalfunc_o2_variant.cpp':
        return source.replace('extern bool DAT_012677a2;', 'extern unsigned char DAT_012677a2;')
    if path == 'src/staging/blk_00440000_od.cpp':
        return source.replace('extern int DAT_012677b8;', 'extern unsigned int DAT_012677b8;').replace(
            'extern int DAT_011afe7c;', 'extern unsigned int DAT_011afe7c;')
    if path == 'src/fallout_shared/tes_o2_variant.cpp':
        # Render cleanup already trimmed the tail after this physics variant.
        return source[:source.index('// Release one update lock;')]
    if path.endswith('/world/util/hkpworldoperationqueue.cpp'):
        return source[:source.index('extern __declspec(thread) int g_threadMode;')]
    if path.endswith('/world/util/hkpworldcallbackutil.cpp'):
        return replace_region(source, 'struct AudioTlsState\n{', 'static __forceinline void D00370Array_removeAtAndCopy')
    if path.endswith('/world/util/hkpworldoperationutil.cpp'):
        return source.replace('PropagateStateToChildren(hkpWorld*, int*);',
                              'PropagateStateToChildren(hkpWorld*, hkpSimulationIsland*);').replace(
            'int* item = static_cast<int*>(object->m_activeSimulationIslands.m_data[index]);',
            'auto* item = static_cast<hkpSimulationIsland*>(object->m_activeSimulationIslands.m_data[index]);').replace(
            'if ((*(unsigned char*)((char*)item + 0x25) & 3) != 0)', 'if (item->flags25 & 3)').replace(
            'PropagateStateToChildren(hkpWorld* object, int* currentIsland)',
            'PropagateStateToChildren(hkpWorld* object, hkpSimulationIsland* currentIsland)')
    if path == 'src/staging/blk_00c60000_o2.cpp':
        source = replace_region(source, 'struct AddReferenceHelper\n{', 'extern int DAT_010c4314;')
        source = replace_region(source, 'struct BodyView : hkReferencedObject', 'class C67F20RefObject')
        source = replace_region(source, 'extern __declspec(thread) unsigned int g_havokThreadState', 'extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement')
        source = replace_region(source, '__declspec(thread) int g_tlsMemContext_00c67850', 'extern __declspec(thread) int g_C687B0AllocTag;')
        source = replace_region(source, 'struct OwnerFlags\n{', 'void* __cdecl GetExtraDataChecked(NiAVObject* apObject);')
        source = replace_region(source, '// 0x00c66300  inc dword', 'extern "C" unsigned int DAT_011afec4;')
        source = replace_region(source, 'namespace fnv_00c6aac0 {', 'extern float DAT_011b05a8;')
        for slot, capacity in (('2c', 'Entities'), ('34', 'Phantoms'), ('3c', 'Actions'),
                               ('44', 'Constraints'), ('4c', 'Entities')):
            size = f'FnvPhysics::{capacity} * sizeof(void*)'
            source = replace_region(source, f'    buffer{slot} = _g_memoryManager.Allocate(',
                                    f'    _fnv_zlib_memset(buffer{slot}', f'    buffer{slot} = _g_memoryManager.Allocate({size});\n')
            source = replace_region(source, f'    _fnv_zlib_memset(buffer{slot}', ');',
                                    f'    _fnv_zlib_memset(buffer{slot}, 0, {size}')
        return '#include "fnv_physics_batch.h"\n' + source
    if path == 'src/havok/physics/dynamics/world/hkpworld.cpp':
        source = replace_region(source, 'extern __declspec(thread) int g_tlsMemContext;', 'struct WorldExt : public hkpWorld', 'extern unsigned int DAT_011afe7c;\n')
        source = replace_region(source, '// Reconstructed ClearIndexedValues', 'struct BoolC68BF0')
        source = replace_region(source, '    typedef WorldExt* (__thiscall* GetWorld)', '// Operations not yet declared',
                                '    return static_cast<WorldExt*>(v37());\n}\n\n')
        source = replace_region(source, '        if (!DAT_012677a2) {', '    if (this->bEnabled', '''        FnvPhysics::Flush(adds, true, DAT_011afe80, DAT_012677a2,
            [this](hkpEntity** entries, unsigned count) { bhkWorld_AddEntities(entries, count); });
        AddBatchedConstraints();
        bhkWorld_AddBatchedActions();
    }

''')
        source = source.replace('this->iEntityBatchCount', 'adds.count').replace(
            'this->iEntityRemoveBatchCount', 'removals.count')
        # This unit includes Windows headers inside a namespace later on.
        return '#include <cstring>\n' + source + '\n#include "fnv_native_physics_batch.inl"\n'
    if path == 'include/ExtraHavok.h':
        return '''#pragma once
#include "BSExtraData.h"
#include "fnv_cell_physics.h"

class bhkWorld;
class CellMopp;
class ExtraHavok : public BSExtraData, public FnvCellPhysics::References<bhkWorld, CellMopp>
{
public:
    explicit ExtraHavok(bhkWorld*);
    ~ExtraHavok() override;
};
static_assert(sizeof(ExtraHavok) == sizeof(BSExtraData) + 2 * sizeof(void*));
'''
    if path == 'include/ExtraDataList.h':
        return source.replace('class bhkWorld;', 'class bhkWorld;\nclass CellMopp;').replace(
            '    bhkWorld* GetRoomId();', '''    bhkWorld* GetRoomId();
    bhkWorld* GetHavokWorld() const;
    void SetHavokWorld(bhkWorld*);
    CellMopp* GetCellMopp() const;
    void SetCellMopp(CellMopp*);''')
    if path == 'src/fallout_shared/extradatacell.cpp':
        source = replace_region(source, '// @fnv 0x0040ee40', 'struct BGSMusicType;')
        # Keep the owning methods together with the list setters. This unit
        # also uses the separate, incomplete NiCell3DNode specialization.
        return replace_region(source, '// Constructs the Havok extra data', 'class B0F210Data')
    if path == 'src/fallout_shared/extradatalist.cpp':
        source = replace_region(source, 'namespace fnv_0041b8d0 {', 'class FormRecordHeader;')
        source = replace_region(source, 'void* Fallback_00451010();', '#include "../../include/BGSChangeFlags.h"')
        source = replace_region(source, 'class B9A0Handle\n{', 'struct RegionList\n{')
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + source
    if path == 'src/fallout_shared/tesland.cpp':
        return replace_region(source, 'CellMopp* __fastcall ExtraDataList_GetCellMopp(', 'extern int DAT_0102e388;')
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        return source + '''
#include "fnv_cell_physics.h"
bhkWorld* __cdecl TESObjectCELL_ExteriorWorld();

// 004543c0: only interior cells look up the world in their own extra list.
bhkWorld* __fastcall TESObjectCELL_GetbhkWorld(TESObjectCELL* cell)
{
    return cell ? FnvCellPhysics::ResolveWorld<bhkWorld>(
        cell->IsCellInterior(), cell->extraData, TESObjectCELL_ExteriorWorld) : nullptr;
}

// 00537b30: the same list, not an object at a hard-coded byte offset.
CellMopp* __fastcall GetCellMopp(TESObjectCELL* cell)
{
    return cell ? cell->extraData.GetCellMopp() : nullptr;
}
'''
    return source
