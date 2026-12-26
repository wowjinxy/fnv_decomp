"""Native CELL physics initialization and collision mesh lifetime."""

import re

from x64_startup_tasks import replace_region


def port_simulation_step(source):
    source = replace_region(source, 'class hkRefObjCF87 {', 'extern "C" const char str_010cc568[];', '''
// 00cf87c0
hkpSimulation::hkpSimulation(hkpWorld* world)
    : m_determinismCheckFrameCounter(0), m_world(world), m_lastProcessingStep(COLLIDE),
      m_currentTime(0.f), m_currentPsiTime(0.f), m_physicsDeltaTime(0.f),
      m_simulateUntilTime(-1.f), m_frameMarkerPsiSnap(.0001f), m_previousStepResult(0) {}

''')
    source = source.replace('extern "C" LocalM128 _mm_shuffle_ps(LocalM128, LocalM128, int);', '')
    source = source.replace('namespace fnv_00cfa470 {', '''#include "fnv_world_input.h"
#include "hkpCollisionDispatcher.h"
namespace fnv_00cfa470 {''')
    source = replace_region(source, '// Process-input view: the inline step', 'void __cdecl hkSweptTransformUtil_backStepMotionState',
                            'using CollisionStepContext = FnvWorld::ProcessInput;\n')
    source = replace_region(source, 'struct SimCollisionInput {', 'static inline hkMonitorStream& GetMonStream()',
                            'using SimCollisionInput = FnvWorld::ProcessInput;\n')
    source = '#include "fnv_world_maintenance.h"\n' + source.replace('SimMaintenanceMgr*', 'hkpDefaultWorldMaintenanceMgr*')
    source = replace_region(source, '// Dispatcher table record: 0x40-byte stride', '// Contact-manager dispatch',
                            'using ContactProcessingContext = FnvWorld::ProcessInput;\n')
    source = replace_region(source, '    CollisionDispatchRegistry* dispatcher = processInput->',
                            '    hkAgentNnMachine_ProcessAgent(entry,', '''    auto* dispatcher = processInput->m_dispatcher.val();
    processInput->quality = &dispatcher->m_pCollisionQualityInfo[hkpCollisionDispatcher::COLLISION_QUALITY_PSI];
    processInput->m_createPredictiveAgents = dispatcher->m_pCollisionQualityInfo[entry->m_iType].m_useContinuousPhysics.val();
''')
    source = replace_region(source, ' O* o = (O*)m_pOwningWorld->m_collisionInput;', ' hkpWorld* physics = m_pOwningWorld;',
                            ' auto* input = static_cast<FnvWorld::ProcessInput*>(m_pOwningWorld->m_collisionInput);\n input->m_pStepInfo = step;\n')
    source = source.replace('   obj->unk060 = obj->unk000 + 0x1c60;', '   input->quality = &input->m_dispatcher->m_pCollisionQualityInfo[hkpCollisionDispatcher::COLLISION_QUALITY_PSI];')
    source = source.replace('   obj->unk014 = 0;', '   input->m_createPredictiveAgents = 0;')
    source = replace_region(source, 'struct S00cfa6e0_Src {', 'struct FUN_00cfa7d0',
                            '#include "fnv_constraint_query.h"\n\n')
    source = replace_region(source, 'struct __declspec(align(16)) IntegrationContext {',
                            'extern "C" int __cdecl hkRigidMotionUtilApplyForcesAndStep',
                            'using IntegrationContext = S88_QueryIn;\n')
    source = source.replace('    IntegrationContext context;', '    IntegrationContext context{};')
    # The two reconstructed SolverInfo views overlap a numeric deactivation
    # tier with a pointer. That moves the entire tail on Windows x64.
    source = replace_region(source, 'struct TimeInterval { float startTime,', 'struct MemoryRequirements;',
                            'using TimeInterval = hkStepInfo;\nusing SolverInfo = FnvWorld::Solver;\n')
    source = source.replace('*(hkStepInfo*)(m_world->pad1C8 + 0x8)', 'm_world->step')
    source = replace_region(source, '    (*(TimeInterval*)(m_pOwningWorld->pad1C8', '    hkSolveUpload();', '''    m_pOwningWorld->step = *stepInfoIn;
    auto* allocator = &m_pOwningWorld->solver;
    allocator->Integrate(stepInfoIn->m_deltaTime, stepInfoIn->m_invDeltaTime, m_pOwningWorld->m_gravity.elements);
''')
    source = replace_region(source, '    allocator = &(*(SolverInfo*)', '    IntegrationContext context{};',
                            '    allocator->AdvanceDeactivation();\n')
    source = source.replace('&(*(SolverInfo*)(m_pOwningWorld->pad1C8 + 0x18))', 'allocator')
    source = source.replace('context.hkpConstraintQueryIn_set(allocator, stepInfoIn,',
                            'context.Set(*allocator, *stepInfoIn,')
    source = source.replace('&(*(TimeInterval*)(m_pOwningWorld->pad1C8 + 0x8))', '&m_pOwningWorld->step')
    source = source.replace('(SolverInfo*)(info + 1)', 'allocator')
    source = replace_region(source, 'struct S00cfa080_Info {', 'struct O;')
    source = source.replace(' memcpy(m_pOwningWorld->pad1C8 + 0x8, stepInfoIn, sizeof(hkVector4));',
                            ''' auto& step = m_pOwningWorld->step;
 step.m_startTime = stepInfoIn->x;
 step.m_endTime = stepInfoIn->y;
 step.m_deltaTime = stepInfoIn->z;
 step.m_invDeltaTime = stepInfoIn->w;''')
    source = source.replace('((S00cfa080_Info*)(physics->pad1C8 + 0x18))->setStep(stepInfoIn);',
                            'physics->solver.SetStep(step.m_deltaTime, step.m_invDeltaTime);')
    return source.replace('m_pOwningWorld->pad1C8 + 0x8', '&m_pOwningWorld->step')


def port_water_listener(source):
    source = source.replace('extern int g_TES;', 'extern TES* g_TES;')
    source = replace_region(source, 'struct FUN_00631230_shell\n{', 'bool __cdecl Actor_AreReferencedValuesEqual')
    source = replace_region(source, 'class B631230Base\n{', 'struct PhysBody\n{')
    source = source.replace('((TESWaterAccess*)g_TES)->DetailedActorPathHandler_GetCurrentNodeIndex()', 'g_TES->pWaterSystem')
    source = replace_region(source, 'struct WaterSplash_62e970\n{', '// @fnv 0x0062e970')
    source = source.replace('WaterSplash_62e970::SpawnWaterSplash', 'TESWaterListener::SpawnWaterSplash')
    source = replace_region(source, 'struct WaterRecord\n{', '// Resolves the event', '#include "fnv_native_water_removal.inl"\n')
    source = source.replace('WaterManager::TESWaterListener_contactPointRemovedCallback', 'TESWaterListener::ContactPointRemoved')
    source = replace_region(source, '    Group* p = groups ?', '    if (!s &&', '''    auto* q = static_cast<WaterZone*>(pZones);
    while (q && q->collidable != CPoint->water)
        q = q->next;
''')
    source = replace_region(source, '    {\n        void* p;\n        int h;\n        bool found8;',
                            '    return true;\n}\n\nTESObjectREFR* __cdecl TESHavokUtilities_FindCollidableRef', '''
    WaterRecord record{s, reinterpret_cast<Body_62e970*>(a), eb, q, CPoint->reference};
    if (a)
        FnvCellPhysics::QueueWaterRemoval(pending, record);
    else
        RemoveReferenceFromZone(&record);
''')
    # Both contacts are the same native root pair (0x20 and 0x48 on PC).
    source = replace_region(source, 'struct WaterRequest\n{', 'struct WaterUpdates\n{')
    source = source.replace('EventWater*', 'RootContactPoint*').replace('WaterRequest*', 'RootContactPoint*')
    for field, side in (('reference', 'B'), ('water', 'A'), ('source', 'A'), ('destination', 'B')):
        source = source.replace('CPoint->' + field, 'const_cast<hkpCollidable*>(CPoint->m_pRootCollidable' + side + ')')
    return '''#include "TESWaterListener.h"
#include "RootContactPoint.h"
#include "bhkWorldObject.h"
#include "fnv_cell_physics.h"
#include "TES.h"
class WaterZone;
''' + source[:source.index('struct ParamStruct\n{')] + '\n#include "fnv_native_water_cleanup.inl"\n'


def port_cell_world(source, path):
    if path.endswith('/statemachine/hkpcharactercontext.cpp'):
        source = '#include "fnv_native_character_state_manager.h"\n' + source
        # 00CA9610 reads the manager twice: leaveState may change it.
        source = replace_region(source, '// Lookup-call view:', '// Leaves the current state', '''
static CharacterTransitionDispatch* transitionState(hkpCharacterContext* context, int id)
{
    auto* manager = static_cast<hkpCharacterStateManager*>(context->unk0C);
    return reinterpret_cast<CharacterTransitionDispatch*>(manager->getState(id));
}

''')
        return source.replace('static_cast<const CharacterStateLookup*>(context->unk0C)\n'
                              '        ->GetIndexedValue_00cbc510(', 'transitionState(context, ')
    if path.endswith('/statemachine/hkpcharacterstatemanager.cpp'):
        # Keep the matched 00CBC4E0 body. Use the compiler's own virtual
        # destructor and the thread heap rather than a retail vtable address.
        registration = source[source.index('// @fnv 0x00cbc4e0'):source.index('extern int DAT_010c9194;')]
        return '''#include "fnv_native_character_state_manager.h"
#include "hkMemoryRouter.h"
#include <cstring>

hkpCharacterStateManager::hkpCharacterStateManager() : m_states{} {}

// 00CBC4A0
hkpCharacterStateManager::~hkpCharacterStateManager()
{
    for (auto& state : m_states) {
        if (state) {
            state->removeReference();
            state = nullptr;
        }
    }
}

// 00CBC520: use the allocation header, not a guessed constant size.
void hkpCharacterStateManager::operator delete(void* block) noexcept
{
    unsigned short size;
    std::memcpy(&size, static_cast<unsigned char*>(block) + sizeof(hkBaseObject), sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(block, size);
}

// 00CBC510
hkReferencedObject* hkpCharacterStateManager::getState(int stateType) const
{
    return m_states[stateType];
}

''' + registration
    if path == 'src/staging/blk_00ca0000_o2.cpp':
        source = replace_region(source, 'extern int DAT_010c9194;', 'void __cdecl ClearLists();')
        # PC cbfc10, cbfc60, cbfcb0 all receive the same dispatcher.
        source = replace_region(source, 'class CBFC60Dispatcher\n{', 'void __cdecl hkpListAgent_registerAgent(')
        source = replace_region(source, 'class CBFC10Bool\n{', 'void __cdecl CBFC10RegisterA(')
        source = source.replace('CBFC60Dispatcher*', 'hkpCollisionDispatcher*')
        source = source.replace('CBFC10Registry*', 'hkpCollisionDispatcher*')
        source = source.replace('dis->SetEnableChecks(', 'dis->Set(')
        source = source.replace('hkpAgentRegisterUtil__registerTerminalAgents(void* dis)',
                                'hkpAgentRegisterUtil__registerTerminalAgents(hkpCollisionDispatcher* dis)')
        for method in ('hkBoxBoxAgent3_registerAgent3', 'hkCapsuleTriangleAgent3_registerAgent3'):
            source = source.replace(method + '(void*);', method + '(hkpCollisionDispatcher*);')
        for suffix, name in zip('ABCDE', ('hkpBvTreeAgent_registerAgent', 'hkpMoppAgent_registerAgent',
                                          'hkpBvTreeStreamAgent_registerAgent', 'hkpMoppBvTreeStreamAgent_registerAgent',
                                          'hkBvTreeAgent3_registerAgent3')):
            source = source.replace('CBFC10Register' + suffix + '(', name + '(')
        source = '#include "hkpCollisionDispatcher.h"\n' + source
    if path.endswith('/collide/dispatch/hkpagentregisterutil.cpp'):
        source = replace_region(source, 'struct FlagCBFD', 'void __cdecl hkpCollisionDispatcher_ProcessState_00d46410',
                                '#include "hkpCollisionDispatcher.h"\n')
        source = source.replace('WorldCBFD*', 'hkpCollisionDispatcher*')
        return re.sub(r'pkWorld->FUN_00cfb1e0\(FlagCBFD\((true|false)\)\);', r'pkWorld->Set(\1);', source)
    if path == 'include/hkpBvTreeStreamAgent.h':
        source = source.replace('virtual void vf06(const hkpCdBody&', 'void ProcessAgent(const hkpCdBody&')
        return source.replace('const GskAgentInput& kInput, WorldOperationEntry& kResult);',
                              'const GskAgentInput& kInput, WorldOperationEntry& kResult) override;')
    source = source.replace('hkpBvTreeStreamAgent::vf06(', 'hkpBvTreeStreamAgent::ProcessAgent(')
    if path == 'include/hkpCollisionAgent.h':
        # The 11 Agent2 virtuals in the PC table at 010cd54c follow
        # hkReferencedObject. Use the signatures shared with the GSK agents.
        return source.replace('class hkpContactMgr;', '''class hkpContactMgr;
class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpConstraintOwner;
class CollisionAgentContext;
class ShapeSweepParameters;
class WorldOperationEntry;
struct GskAgentInput;''').replace('    hkpContactMgr* getContactMgr();',
                                  '''    hkpContactMgr* getContactMgr();
#include "fnv_collision_agent_slots.inl"''')
    # One definition per native constructor, with every slot initialized.
    if 'hkpCollisionDispatcher::' in source:
        source = re.sub(r'(?m)^inline hkpCollisionDispatcher::(Agent3FunctionTable|CollisionAgentFunctionTable)::\1\(\)\s*\{[^{}]*\}', '', source)
    if path.endswith('/dynamics/entity/hkpentity.cpp'):
        source = source.replace('int collisionInput, int* entityBatch, int numEntities);',
                                'void* collisionInput, hkpEntity** entityBatch, int numEntities);')
        source = source.replace('reinterpret_cast<int*>(self->m_world)[0x78 / 4], (int*)&entity, 1',
                                'static_cast<hkpWorld*>(self->m_world)->m_collisionInput, &entity, 1')
        source = source.replace('(((unsigned char*)m_simulationIsland)[0x26] >> 2)', '(m_simulationIsland->flags26 >> 2)')
        source = replace_region(source, 'class hkBoundingVolumeC9C0', 'void hkpEntity::RemoveEntityListener(void* value)',
                                '#include "fnv_native_entity_bounds.inl"\n')
        for offset, flag in [('305', 'inactive0'), ('306', 'inactive1'), ('307', 'integrateCounter')]:
            source = source.replace('reinterpret_cast<const hkUint8*>(m_world)[0x' + offset + ']',
                                    'static_cast<hkpWorld*>(m_world)->solver.' + flag)
        return source
    if path.endswith('/collide/agent/util/null/hkpnullagent.cpp'):
        # 00d10790/00d107a0 share one object, now owned by the world unit.
        return source[:source.index('struct D107A0RTTI')] + '#include "hkpCollisionAgent.h"\nhkpCollisionAgent* hkpNullAgent_getNullAgent();\n'
    if path == 'src/staging/blk_00d00000_o2.cpp':
        source = replace_region(source, 'struct D107A0RTTI;', 'extern int DAT_010cd54c;', '''
class hkpCollisionAgent;
hkpCollisionAgent* hkpNullAgent_getNullAgent();
hkpCollisionAgent* Runtime_GetD107A0RTTIAddress() { return hkpNullAgent_getNullAgent(); }
''')
    if path == 'include/hkpSimulation.h':
        return source.replace('    enum FindContacts', '''    explicit hkpSimulation(hkpWorld*);
    enum FindContacts''')
    if path == 'include/hkpConstraintOwner.h':
        # The four counts form one contiguous hkpConstraintInfo; putting
        # the last three in the derived class adds x64 base tail padding.
        return source.replace('    int m_iMaxSchemaSize;', '''    int m_iMaxSchemaSize;
    int m_iSchemaByteSize;
    int m_iSolverResultCount;
    int m_iSolverElementTemporaryCount;''')
    if path.endswith('/world/hkpsimulationisland.cpp'):
        return replace_region(source, '    int m_iSchemaByteSize;\n    int m_iSolverResultCount;\n    int m_iSolverElementTemporaryCount;\n    hkpWorld* m_pOwningWorld;', '    int m_iConstraintCount;', '    hkpWorld* m_pOwningWorld;\n')
    if path == 'include/hkpSimulationIsland.h':
        # 00d07830: the constraint statistics precede the world pointer.
        source = replace_region(source, '    hkpWorld* m_pOwningWorld;', '    unsigned short storageIndex;', '''    hkpWorld* m_pOwningWorld;
    int unk1C;
''')
        source = replace_region(source, '    int unk28;', '    hkArrayNative<hkpAction*> actions;', '''    mutable hkMultiThreadCheck m_kMultiThreadCheck;
    hkReal m_fIslandValueBeforeActions1, m_fIslandValueBeforeActions2;
''').replace('    int unk44;', '    float m_fIslandValueBeforeEntities;')
        return replace_region(source, '    int unk54;', '    bool CheckIslandConnectivity', '''    hkpEntity* inlineEntity;
    unsigned int bytesUsedInLastSector;
    hkArrayNative<class hkpAgentNnSector*> sectors;
    hkpAgentNnSector* inlineSector;

''')
    if path == 'include/hkpRigidBody.h':
        return source.replace('    hkpRigidBody(FinishingFlag flag);', '''    hkpRigidBody(FinishingFlag flag);
    void hkpRigidBody_setMotionType(int, int, int);
    explicit hkpRigidBody(const struct hkpRigidBodyCinfo& info);
    void hkpRigidBody_updateCachedShapeInfo(const hkpShape*, hkVector4*) throw();
    void hkpRigidBody_enableDeactivation(bool) throw();''')
    if path == 'include/hkpEntity.h':
        # D2B210 and D2B260 retain via C90510; the corresponding entity
        # releases use C905B0. Both are inherited from hkReferencedObject.
        source = replace_region(source, '    void RetainReference();\n    void removeReference();',
                                '    void activate();')
        return source.replace('    hkpEntity(FinishingFlag flag);',
                              '    hkpEntity(FinishingFlag flag);\n    explicit hkpEntity(const hkpShape*);')
    if path == 'src/havok/physics/dynamics/action/hkpunaryaction.cpp':
        return source.replace('->RetainReference();', '->addReference();')
    if path.endswith('/entity/hkprigidbody_gs_ehsc_nogs_noehsc_variant.cpp'):
        source = replace_region(source, 'struct hkpRigidBodyCinfo;', 'void RigidBodyConstruction::hkpRigidBody_updateCachedShapeInfo',
                                '#include "fnv_rigid_body_config.h"\n')
        source = replace_region(source, 'struct hkpRigidBodyCinfo\n{', 'unsigned char __cdecl GetSubtreeDepth')
        source = source.replace('RigidBodyConstruction::', 'hkpRigidBody::')
        source = replace_region(source, 'RigidBodyConstruction* hkpRigidBody::hkpRigidBody_ctor',
                                '    *reinterpret_cast<unsigned char*>(&m_material',
                                'hkpRigidBody::hkpRigidBody(const hkpRigidBodyCinfo& info) : hkpEntity(info.m_shape)\n{\n')
        source = source.replace('    m_motion.m_gravityFactor.m_value = info.solverDeactivation;', '''    unsigned gravityBits;
    memcpy(&gravityBits, &info.m_gravityFactor, sizeof(gravityBits));
    m_motion.m_gravityFactor.m_value = static_cast<unsigned short>(gravityBits >> 16);''')
        source = source.replace('    return this;\n}', '}').replace('extern void* DAT_010c7888;', '')
    if path == 'include/hkpCollisionInput.h':
        return source.replace('    hkpCollisionInput(const hkpCollisionInput& other);',
                              '    hkpCollisionInput() = default;\n    hkpCollisionInput(const hkpCollisionInput& other);')
    if path == 'include/hkpCollisionDispatcher.h':
        source = source.replace('int m_iEntryCount;', 'int agent2Count;')
        source = source.replace('int m_iAgent2FunctionCount;', 'int agent3Count;')
        # PC pairs are stored child first, parent second (00cfc01e).
        source = source.replace('    ::IntegerPair* m_pShapeInheritance;', '    IntegerPair* m_pShapeInheritance;')
        source = source.replace('hkpShapeType m_iSecond;', 'hkpShapeType child;')
        source = source.replace('hkpShapeType m_iFirst;', 'hkpShapeType parent;')
        source = source.replace('    CollisionAgentEntry* m_table', '    DebugTable* m_table')
        # 00cfc030: the default creation function precedes the 8x8 factory
        # array. 00cfb570 writes records 1..7; the zero index is invalid.
        source = source.replace('    hkpContactMgrFactory* m_apContactMgrFactoriesByResponsePair',
                                '    CreateFunc defaultCreation;\n    hkpContactMgrFactory* m_apContactMgrFactoriesByResponsePair')
        source = source.replace('        hkReal m_fExpectedMaxLinearVelocity;', '        unsigned int dispatchFlags;')
        return source.replace('    DebugTable* m_tableContinuous3;', '''    DebugTable* m_tableContinuous3;
    hkReal m_fExpectedMaxLinearVelocity;
    hkReal m_fExpectedMinPsiDeltaTime;''')
    # All PC inline definitions leave the two vectors for the caller to fill.
    # Keep the definition visible to every native caller, including saved worlds.
    if path == 'include/hkAabb.h':
        return source.replace('    hkAabb();', '    hkAabb() = default;')
    if 'hkAabb::hkAabb()' in source:
        source = re.sub(r'(?m)^(?:__forceinline|inline) hkAabb::hkAabb\(\)\s*\{\s*\}', '', source)
    if path == 'include/bhkEntityListener.h':
        return source.replace('public:\n};', '''public:
    void* owner = nullptr;
    bool enabled = true;
    int state = 0;
    int index = 0;
};''')
    if path == 'include/BGSAcousticSpaceListener.h':
        return replace_region(source, '    unsigned int unk04;', '    unsigned char unk15',
                              '    unsigned char bBufferRemovalOperations = 1;\n')
    if path == 'include/BGSZoneTargetListener.h':
        return source.replace('int pZones;', 'void* pZones = nullptr;')
    if path == 'include/TESTrapListener.h':
        return source.replace('    void DestroyContents();', '''    unsigned count = 0;
    void EntityRemovedCallback(hkpEntity*) override;
    void PhantomAddedCallback(hkpPhantom*) override;
    void PhantomRemovedCallback(hkpPhantom*) override;
    void DestroyContents();''')
    if path == 'include/TESWaterListener.h':
        source = source.replace('#include "NiPoint3.h"', '''#include "NiPoint3.h"
#include "NiTPointerList.h"
#include "NiTListItem.h"
struct Body_62e970;
class RootContactPoint;
struct WaterRecord;''')
        source = source.replace('    virtual void vf08();', '    virtual bool ContactPointRemoved(RootContactPoint*);')
        return source.replace('    virtual ~TESWaterListener();', '''    explicit TESWaterListener(float);
    TESWaterListener();
    virtual ~TESWaterListener();
    void RemoveReferenceFromZone(WaterRecord*);
    void SpawnWaterSplash(Body_62e970*, float);
    float fCooldown = 1.f;
    float* levels;
    unsigned capacity = 0;
    unsigned dimension;
    void* first = nullptr;
    void* last = nullptr;
    NiTPointerList<WaterRecord*> pending{};''') + '''
static_assert(sizeof(TESWaterListener) == (sizeof(void*) == 4 ? 64 : 112));
'''
    if path == 'src/fallout_shared/havok/teswaterlistener.cpp':
        return port_water_listener(source)
    if path == 'include/bhkWorld.h':
        source = source.replace('class WorldExt;', '''struct WorldExt;
class hkpWorldCinfo;
class NiPoint3;
#include "hkArray.h"''')
        source = source.replace('    virtual ~bhkWorld();', '''    explicit bhkWorld(const hkpWorldCinfo&);
    virtual ~bhkWorld();
    void SetOrigin(const NiPoint3& center);''')
        source = replace_region(source, '    char _pdbpad_54', '    float fOriginalTau;', '''    alignas(16) float Origin[4]{};
    hkArray<void*> pEntityListenerA;
    hkArray<unsigned> DebugColorA;
''')
        source = source.replace('    unsigned int unk0C;', '')
        source = source.replace('    char _pdbpad_98[8];', '')
        return source.replace('char ActionList[8];', '''struct ActionEntry {
        NiRefObject* owner = nullptr;
        ActionEntry* next = nullptr;
    } ActionList;''')
    if path == 'include/hkpWorld.h':
        source = '#include "fnv_world_solver.h"\n#include "hkStepInfo.h"\n' + source
        source = source.replace('    char pad1C8[0x148];', '''    hkStepInfo step;
    FnvWorld::Solver solver;''')
        source = replace_region(source, '    hkpWorld(const hkpWorldCinfo* info) throw();',
                                '    hkpCollisionDispatcher* getCollisionDispatcher()',
                                '''    explicit hkpWorld(const hkpWorldCinfo* info);
    ~hkpWorld() override;
    hkpEntity* addEntity(hkpEntity*, int activation);
    void removeAll();
private:
    void ReleaseWorld(bool initialized);
public:
''')
        source = source.replace('    hkpWorld* hkpWorld_hkpWorld(const hkpWorldCinfo* info, unsigned int sdkversion = 0x111d4) throw();', '')
        return source.replace('    void lockCriticalOperations();', '''    void shiftBroadPhase(const hkVector4&, hkVector4&, int);
    void lockCriticalOperations();''')
    if path == 'include/bhkSerializable.h':
        return source.replace('class WorldHolder;', 'class WorldHolder;\nclass hkSerializableCinfo;').replace(
            '    bhkSerializable();', '    hkSerializableCinfo* pInfo;\n    bhkSerializable();')
    if path == 'include/bhkWorldObject.h':
        return source.replace('    hkSerializableCinfo* pInfo;', '')
    if path == 'src/fallout_shared/globalfunc.cpp':
        return replace_region(source, 'bhkSerializable::bhkSerializable()\n{', 'struct FUN_004b51a0_shell', '''
// 00c87c30, 004b5120. The second field follows a pointer, not a fixed offset.
bhkRefObject::bhkRefObject() : phkObject(nullptr) {}
bhkSerializable::bhkSerializable() : pInfo(nullptr) {}

''')
    if path in ('src/fallout/misc/saveload/bgssaveloadmanager.cpp', 'src/staging/blk_00640000_od.cpp'):
        source = replace_region(source, 'struct FUN_00404eb0\n{', '    ~FUN_00404eb0();\n};')
        source = source.replace('    ~FUN_00404eb0();\n};', '', 1)
        return '#include "AutoMemContext.h"\n' + source.replace('FUN_00404eb0 scope(', 'AutoMemContext scope(')
    if path == 'src/staging/blk_00c60000_o2.cpp':
        # The native reference service owns the locking and last release.
        source = replace_region(source, 'inline void hkReferencedObject::removeReference() const\n',
                                'namespace fnv_00c705c0 {\nstruct HavokPointer')
        # 00C6DA50 initializes this zero-filled state manager on demand.
        # 00C6D340 releases it without clearing the slot.
        source = replace_region(source, 'struct CallbackTarget\n{', 'struct ScopedThreadMode\n',
                                'hkpCharacterStateManager* DAT_01267bb8 = nullptr;\n')
        source = '#include "fnv_native_character_state_manager.h"\n' + source
        source = replace_region(source, 'struct FUN_00cbc460 : EntryBase', 'struct FUN_00cd47e0 : EntryBase')
        source = replace_region(source, 'struct AddRefT\n{', 'extern int DAT_010c4944;')
        source = source.replace('DAT_01267bb8->FUN_00c905b0();', 'DAT_01267bb8->removeReference();')
        start = source.index('struct RefPtr\n{\n    CallbackTarget* p;')
        end = source.index('struct __declspec(align(16)) C6E180Vec4', start)
        state = source[start:end].replace('CallbackTarget*', 'hkReferencedObject*')
        state = state.replace('FUN_00cbc460* sm = new FUN_00cbc460();\n            DAT_01267bb8 = (hkReferencedObject*)sm;',
                              'DAT_01267bb8 = new hkpCharacterStateManager();')
        state = state.replace('((FUN_00cbc460*)DAT_01267bb8)->', 'DAT_01267bb8->')
        state = state.replace('((AddRefT*)mgr)->FUN_00c90510();', 'mgr->addReference();')
        state = state.replace('((hkReferencedObject*)p)->FUN_00c905b0();', 'p->removeReference();')
        state = state.replace('->FUN_00c905b0();', '->removeReference();')
        source = source[:start] + state + source[end:]
        source = replace_region(source, 'struct FUN_005533f0_cls\n{', 'struct FUN_00c6c870_class')
        return replace_region(source, 'namespace fnv_00c69010 {', '#include <math.h>')
    if path == 'src/staging/blk_00c80000_od_o2_nood_variant.cpp':
        return replace_region(source, 'struct FUN_00c99ff0_base', 'struct Obj00c9ec00')
    if path == 'src/fallout_shared/tesobjectrefr_o2_variant.cpp':
        return source.replace('inline bhkSerializable::bhkSerializable()\n{}', '')
    if path == 'include/TESObjectCELL.h':
        return source.replace('CalcRefCenterPoint(RotationPoint&', 'CalcRefCenterPoint(NiPoint3&')
    if path == 'src/staging/blk_00440000_od.cpp':
        return source.replace('extern unsigned char DAT_011c3c0d;', 'unsigned char DAT_011c3c0d = 0;').replace(
            'return runtimeInitializationFloat654 * afValue;', 'return (69.99125671386719f / 10.f) * afValue;')
    if path == 'src/staging/blk_004a0000_od.cpp':
        return source.replace('return runtimeInitializationFloat2123 * value;',
                              'return (1.f / (69.99125671386719f / 10.f)) * value;')
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        source = replace_region(source, 'NiNode* __cdecl TESObjectCELL_CreateWorld(CellPoint3*);',
                                '// @fnv 0x00544390', '''bhkWorld* TESObjectCELL_CreateWorld(const NiPoint3&);
void TESObjectCELL_InitStatics();

// 00451010: the exterior world is not a child of any individual cell.
bhkWorld* TESObjectCELL::GetExteriorbhkWorld() { return g_011ca0d8.m_pObject; }

''')
        source = replace_region(source, 'class LockedRef;\nclass LockHolder', 'struct SaveFile\n{')
        source = replace_region(source, 'namespace fnv_0054c030 {', 'struct MoveWorld;')
        source = replace_region(source, 'namespace fnv_00552dc0 {', '}  // namespace fnv_00552dc0')
        source = source.replace('}  // namespace fnv_00552dc0', '')
        source = replace_region(source, 'struct FUN_00c93820_stub', 'struct CellOpaqueTransform')
        source = replace_region(source, 'struct G7d1\n{', 'struct FUN_005422b0Class')
        return source + '\n#include "fnv_native_cell_world.inl"\n'
    if path == 'src/staging/blk_00540000_o2_od_noo2_variant.cpp':
        # This matching unit contributed only TESObjectCELL::CreateWorld.
        return '#include "fnv_native_world_factory.inl"\n'
    if path == 'src/fallout_shared/extradatalist.cpp':
        return source.replace('float __cdecl cos(float);', '').replace(
            'return cos(fRadians);', 'return std::cos(fRadians);')
    if path == 'include/CellMopp.h':
        return source.replace('    virtual ~CellMopp();', '    CellMopp();\n    virtual ~CellMopp();').replace(
            'int LookupFirstFormID();', 'bhkWorld* AttachedWorld();')
    if path == 'src/staging/blk_00540000_od.cpp':
        return replace_region(source, 'extern int DAT_011cc54c;', 'bool __cdecl FloatEQ(')
    if path == 'src/staging/blk_00620000_od.cpp':
        source = replace_region(source, 'struct FUN_0062e780_Class\n{', 'void __cdecl operator delete(void* p);')
        return replace_region(source, 'class PathingSolutionBase\n{', 'struct TagA626\n{')
    if path == 'src/havok/unplaced/cellmopp.cpp':
        source = replace_region(source, 'class C621EF0Object\n{', 'struct FUN_00622290_cls',
                                '#include "fnv_native_cell_mesh.inl"\n\n')
        source = replace_region(source, '// @fnv 0x00622470', 'struct Base537\n{')
        source = replace_region(source, 'struct This5380d0\n{', 'void __cdecl operator delete(void* p,')
        source = replace_region(source, 'int __cdecl C621EF0Lookup(', 'struct B006815c0\n{')
        source = source.replace('LookupFirstFormID()', 'AttachedWorld()').replace(
            'NiTArray_char_NiTMallocInterface_char_GetEffectiveSize(&spRigidBodyA)', 'spRigidBodyA.GetSize()')
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n#define FNV64_NITARRAY_INLINE_BODIES\n' + source
    if path.endswith('/world/broadphaseborder/hkpbroadphaseborder_ehsc_noehsc_variant.cpp'):
        start = source.index('    __forceinline void createPhantom(')
        body = source[start:source.index('    hkpWorld* m_pOwningWorld;', start)]
        body = body.replace('__forceinline void createPhantom', 'void bpb::hkpBroadPhaseBorder::createPhantom')
        body = body.replace('operator new(0xe0)', 'operator new(sizeof(hkpAabbPhantom))')
        return replace_region(source, 'namespace bpb {', '// @fnv 0x00d0b710',
                              '#include "fnv_world_border.h"\n' + body + '\n')
    if path.endswith('/constraint/setup/hkpconstraintsolversetup.cpp'):
        return replace_region(source, 'struct S88_QueryIn\n{', 'struct S88_Schema;',
                              '#include "fnv_constraint_query.h"\n\n')
    if path.endswith('/world/simulation/hkpsimulation.cpp'):
        return port_simulation_step(source)
    if path.endswith('/world/maintenance/default/hkpdefaultworldmaintenancemgr.cpp'):
        return source[:source.index('struct S_00d0b250_RefObj')] + '#include "fnv_native_world_maintenance.inl"\n'
    if path.endswith('/world/util/hkpworldoperationutil_rtm_variant.cpp'):
        source = replace_region(source, 'struct SplitIsland_StreamLink', 'template <class T> class SplitIsland_CursorValue',
                                'void SplitIslandAgents(hkpSimulationIsland&, bool);\n')
        source = replace_region(source, '                if (((originalCount - kIter) * 8) < originalCount)',
                                '                // cb6dee:', '''                SplitIslandAgents(*currentIsland, (originalCount - kIter) * 8 < originalCount);
                a1->ProcessState_00c91230(currentIsland);
''')
        return replace_region(source, '                int* firstElem = SplitIsland_cursor();\n                SplitIsland_AllocB* alL',
                              '                ((SplitIsland_Flags26&)no->flags26).type26',
                              '                auto* no = new hkpSimulationIsland(reinterpret_cast<hkpWorld*>(a1));\n')
    if path.endswith('/world/util/hkpworldcallbackutil.cpp'):
        source = replace_region(source, 'namespace fnv_00d00500 {', 'namespace fnv_00d006e0 {')
        source = replace_region(source, 'extern DWORD g_D00E80TlsIndex;', 'namespace fnv_00d01380 {',
                                '#include "fnv_native_world_callbacks.inl"\n')
        return replace_region(source, 'extern DWORD g_D005A0TlsIndex;', 'extern DWORD g_D00640TlsIndex;')
    if path.endswith('/world/util/hkpworldoperationutil.cpp'):
        for offset, name in [('30', 'm_fIslandValueBeforeActions1'), ('34', 'm_fIslandValueBeforeActions2'),
                             ('44', 'm_fIslandValueBeforeEntities')]:
            source = source.replace('reinterpret_cast<float&>(island->unk' + offset + ')', 'island->' + name)
        source = source.replace('->unk58', '->bytesUsedInLastSector')
        source = source.replace('float newTime, int collisionInput);', 'float newTime, FnvWorld::ProcessInput* collisionInput);')
        source = source.replace('reinterpret_cast<int>(apWorld->m_collisionInput));',
                                'static_cast<FnvWorld::ProcessInput*>(apWorld->m_collisionInput));')
        source = 'namespace FnvWorld { struct ProcessInput; }\n' + source
        source = re.sub(r'reinterpret_cast<float&>\((\w+)->pad1C8\[8\]\)', r'\1->step.m_startTime.m_storage', source)
        for suffix, field in [('d', 'inactive0'), ('e', 'inactive1'), ('f', 'integrateCounter')]:
            access = r'(\w+)->pad1C8\[0x13' + suffix + r'\]'
            source = re.sub(r'reinterpret_cast<unsigned char&>\(' + access + r'\)', r'\1->solver.' + field, source)
            source = re.sub(r'\(unsigned char\)' + access, r'\1->solver.' + field, source)
        return replace_region(source, 'struct FUN_00c6aca0 : S_00c6aca0_Base',
                              '// Returns false if b is null, true if a is null, otherwise compares')
    if path == 'src/havok/physics/utilities/serialize/hkpphysicsdata.cpp':
        # 00553540: native worlds allocate by class size. A missing serialized
        # configuration uses the Havok defaults, not the game's CELL overrides.
        source = replace_region(source, 'class __declspec(align(16)) FUN_00553540',
                                '__forceinline void* hkThreadMemory::allocateChunk')
        source = replace_region(source, '__forceinline void* hkpWorld::operator new(', 'struct ContactOptions')
        source = source.replace('void __cdecl InitializeWorld(void*) throw();', '''#include "fnv_world_config.h"
#include "fnv_native_havok_ref.h"
class hkpCollisionDispatcher;
void InitializeWorld(hkpCollisionDispatcher*);''')
        source = source.replace('CreateWorld(char bRegisterWithMemoryManager) throw()', 'CreateWorld(char bRegisterWithMemoryManager)')
        source = replace_region(source, '    FUN_00553540 defaultCinfo;', '    if (bRegisterWithMemoryManager)', '''    hkpWorldCinfo defaults;
    if (!m_worldCinfo)
        FnvWorld::Defaults(defaults);
    auto* world = FnvHavok::Own(new hkpWorld(m_worldCinfo ? m_worldCinfo : &defaults));

''')
        source = source.replace('InitializeWorld(world->m_collisionDispatcher);',
                                'InitializeWorld(static_cast<hkpCollisionDispatcher*>(world->m_collisionDispatcher));')
        return source.replace('((FUN_00553540*)this->m_worldCinfo)->m_pCollisionFilter.m_pRetainedObject',
                              'm_worldCinfo->m_collisionFilter')
    if path == 'src/unmapped/sincos.cpp':
        return source.replace('extern SkyEntry DAT_01269210[31];', 'SkyEntry DAT_01269210[31]{};')
    if path == 'src/havok/physics/dynamics/world/hkpworld_rtm_variant.cpp':
        return replace_region(source, 'struct TierQuotientCtor {', 'namespace ArrowHeadRatios {')
    if path == 'src/havok/physics/dynamics/world/hkpworld.cpp':
        source = replace_region(source, 'template <typename T> struct hkRefPtrC93 {', 'struct hkSmallArrayUtilC97 {')
        source = replace_region(source, 'class hkpWorldC914;', 'struct PointerArray {')
        source = replace_region(source, 'struct FUN_00c91620_Target;', 'class hkWorldXc91700 {')
        source = replace_region(source, 'namespace c912 { inline hkMemoryRouter* router()', 'struct Shape64 {};')
        source = re.sub(r'(?m)^extern "C" (?:LocalM128|void) __cdecl _mm_\w+\(.*\);$', '', source)
        source = replace_region(source, '#define _INCLUDED_MM2', '#include "../../../../../include/hkSimdReal.h"',
                                '#include <emmintrin.h>\nusing LocalM128 = __m128;\n')
        # Include the CRT outside the matching namespaces, and use the
        # compiler's placement new/delete rather than defining a second pair.
        source = replace_region(source, 'inline void* __cdecl operator new(', 'inline void __cdecl operator delete(void*, void*) { }')
        source = '#include <new>\n#include <stdexcept>\n#include <cmath>\n#include <algorithm>\n' + source.replace(
            'inline void __cdecl operator delete(void*, void*) { }', '')
        source = replace_region(source, 'struct Sbp_TimerEntry {', 'namespace fnv_00c977c0 {')
        source += '\n#include "fnv_native_world_shift.inl"\n'
        return source.replace('struct WorldExt : public hkpWorld {', '''struct WorldExt : public hkpWorld {
    explicit WorldExt(const hkpWorldCinfo* config) : hkpWorld(config) {}
    bhkWorld* owner = nullptr; // 006214b0, first member after hkpWorld''') + '''
#include "fnv_native_world_backend.inl"
#include "fnv_native_world_islands.inl"
#include "fnv_native_world_bounds.inl"
#include "fnv_native_world_tracks.inl"
#include "fnv_native_world_filters.inl"
#include "fnv_native_world_contacts.inl"
#include "fnv_native_world_create.inl"
#include "fnv_native_world_entities.inl"
#include "fnv_native_world_border.inl"
bhkWorld* GetBhkWorldOwner(void* world)
{
    return world ? static_cast<WorldExt*>(world)->owner : nullptr;
}
'''
    return source
