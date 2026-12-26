#include <cstdint>
#include "hkpSimulation.h"
#include "hkpRigidBody.h"
#include "fnv_world_maintenance.h"
#include "fnv_rigid_body_config.h"

// PC 011b37a0, 00d182a0. These are real engine dependencies: leave an
// unfinished backend visible to the linker, never substitute an empty world.
#if defined(_M_IX86)
#include "fnv_win32_hk_sweep.h"
#else
hkpBroadPhase* hk3AxisSweep16CreateBroadPhase(const hkVector4&, const hkVector4&, int);
#endif
hkpBroadPhase::createBroadPhaseFunc hkpBroadPhase::ms_pDefaultCreationFunction = hk3AxisSweep16CreateBroadPhase;
void UpdateSkyEntries(float, float);
hkpSimulation* CreateContinuousSimulation(hkpWorld*);
hkpSimulation* CreateMultithreadedSimulation(hkpWorld*);
void hkpCollisionCallbackUtil_addCollisionCallbackUtil(hkpWorld*);
hkReferencedObject* CreateKdTreeWorldManager(hkpWorld*, int);
hkReferencedObject* CreateMultipleTreeWorldManager(hkpWorld*, int, float);
void hkpWorldCallbackUtil_fireWorldDeleted(hkpWorld*);
void hkpWorldCallbackUtil_fireWorldRemoveAll(hkpWorld*);
unsigned char DAT_012681dc = 0;

namespace {
struct ViolatedConstraints
{
    unsigned count = 0;
    hkpConstraintInstance* entries[128]{};
};

// 00cf75c0. Three distinct arrays; each queue record has a tag and up to
// four arguments. The owner follows the first array, not the last.
struct WorldOperations
{
    struct Entry { unsigned tag; std::uintptr_t args[4]; };
    hkArray<Entry> pending;
    hkpWorld* owner;
    hkArray<void*> merging, body;
    explicit WorldOperations(hkpWorld* w) : owner(w) {}
};
static_assert(sizeof(WorldOperations) == (sizeof(void*) == 4 ? 40 : 56));

// 00c93e50 releases the two owned 0x200 blocks. Keep the opaque job bytes
// separate from the pointer fields until the worker code is ported.
struct alignas(16) WorldJobs
{
    unsigned char prefix[0x94]{};
    void* scratchA = nullptr;
    unsigned char middle[0x5c]{};
    void* scratchB = nullptr;
    unsigned char suffix[0x28]{};
    ~WorldJobs()
    {
        if (scratchB) hkMemoryRouter::getInstance().heap().blockFree(scratchB, 0x200);
        if (scratchA) hkMemoryRouter::getInstance().heap().blockFree(scratchA, 0x200);
    }
};
static_assert(sizeof(WorldJobs) == (sizeof(void*) == 4 ? 0x120 : 0x130));

struct WorldInput : FnvWorld::ProcessInput
{
    FnvWorld::CastConfig settings;
};

template<class T>
T* RetainWorldObject(T* p)
{
    if (p) p->hkReferencedObject::addReference();
    return p;
}
void ReleaseReference(void*& slot)
{
    auto* object = static_cast<hkReferencedObject*>(slot);
    slot = nullptr;
    if (object) object->removeReference();
}
}

// 00c95a80. Both the cell constructor and the serialized-world loader
// reach this path. The matching compiler's fixed SDK argument was 0x111d4.
hkpWorld::hkpWorld(const hkpWorldCinfo* info)
    : m_simulation(nullptr), m_fixedIsland(nullptr), m_fixedRigidBody(nullptr),
      m_maintenanceMgr(nullptr), m_memoryWatchDog(nullptr), m_assertOnRunningOutOfSolverMemory(true),
      m_broadPhase(nullptr), m_kdTreeManager(nullptr), m_autoUpdateTree(false),
      m_broadPhaseDispatcher(nullptr), m_phantomBroadPhaseListener(nullptr),
      m_entityEntityBroadPhaseListener(nullptr), m_broadPhaseBorderListener(nullptr),
      m_multithreadedSimulationJobData(nullptr), m_collisionInput(nullptr), m_collisionFilter(nullptr),
      m_collisionDispatcher(nullptr), m_convexListFilter(nullptr), m_pendingOperations(nullptr),
      m_pendingOperationsCount(0), m_pendingBodyOperationsCount(0), m_criticalOperationsLockCount(0),
      m_criticalOperationsLockCountForPhantoms(0), m_blockExecutingPendingOperations(false),
      m_criticalOperationsAllowed(true), m_pendingOperationQueues(nullptr), m_pendingOperationQueueCount(1),
      m_allowIntegrationOfIslandsWithoutConstraintsInASeparateJob(false), m_minDesiredIslandSize(0),
      m_modifyConstraintCriticalSection(nullptr), m_isLocked(0), m_islandDirtyListCriticalSection(nullptr),
      m_propertyMasterLock(nullptr), m_lastEntityUid(~0u), m_lastIslandUid(0), m_lastConstraintUid(~0u),
      m_violatedConstraintArray(nullptr), m_broadPhaseBorder(nullptr),
      m_collisionCallbackUtil(nullptr), m_destructionWorld(nullptr)
{
    if (!info) throw std::invalid_argument("missing Havok world configuration");
    const auto& c = *info;
    const float gravity = FnvWorld::ConfigureSolver(solver, c);
    m_multiThreadCheck.m_markBitStack = 0;
    m_simulationType = DAT_012681dc ? hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED : c.m_simulationType;
    if (m_simulationType < 1 || m_simulationType > 3)
        throw std::invalid_argument("invalid Havok simulation mode");
    m_broadPhaseExtents[0] = c.m_broadPhaseWorldAabb.m_kMinimumCorner;
    m_broadPhaseExtents[1] = c.m_broadPhaseWorldAabb.m_kMaximumCorner;
    m_broadPhaseNumMarkers = c.m_broadPhaseNumMarkers;
    m_broadPhaseQuerySize = c.m_broadPhaseQuerySize;
    m_broadPhaseUpdateSize = m_broadPhaseQuerySize / 2;
    m_sizeOfToiEventQueue = c.m_sizeOfToiEventQueue;
    m_gravity = c.m_gravity;
    // 00c95d95/da1 copy the convex threshold twice; welding uses both.
    m_snapCollisionToConvexEdgeThreshold = m_snapCollisionToConcaveEdgeThreshold = c.m_snapCollisionToConvexEdgeThreshold;
    m_enableToiWeldRejection = c.m_enableToiWeldRejection;
    m_shouldActivateOnRigidBodyTransformChange = c.m_shouldActivateOnRigidBodyTransformChange;
    m_toiCollisionResponseRotateNormal = c.m_toiCollisionResponseRotateNormal;
    m_maxSectorsPerCollideTask = c.m_maxSectorsPerCollideTask;
    m_processToisMultithreaded = c.m_processToisMultithreaded;
    m_maxEntriesPerToiCollideTask = c.m_maxEntriesPerToiCollideTask;
    m_maxNumToiCollisionPairsSinglethreaded = c.m_maxNumToiCollisionPairsSinglethreaded;
    m_deactivationReferenceDistance = c.m_deactivationReferenceDistance;
    m_wantSimulationIslands = c.m_enableSimulationIslands;
    m_wantDeactivation = m_wantSimulationIslands && c.m_enableDeactivation;
    m_processActionsInSingleThread = c.m_processActionsInSingleThread;
    m_contactPointGeneration = c.m_contactPointGeneration;
    m_numToisTillAllowedPenetrationSimplifiedToi = c.m_numToisTillAllowedPenetrationSimplifiedToi;
    m_numToisTillAllowedPenetrationToi = c.m_numToisTillAllowedPenetrationToi;
    m_numToisTillAllowedPenetrationToiHigher = c.m_numToisTillAllowedPenetrationToiHigher;
    m_numToisTillAllowedPenetrationToiForced = c.m_numToisTillAllowedPenetrationToiForced;

    try {
        m_violatedConstraintArray = new ViolatedConstraints;
        m_pendingOperations = new WorldOperations(this);
        auto* phase = hkpBroadPhase::ms_pDefaultCreationFunction(
            m_broadPhaseExtents[0], m_broadPhaseExtents[1], m_broadPhaseNumMarkers);
        if (!phase) throw std::bad_alloc{};
        m_broadPhase = phase;
        UpdateSkyEntries(c.m_snapCollisionToConvexEdgeThreshold, c.m_snapCollisionToConcaveEdgeThreshold);
        m_memoryWatchDog = RetainWorldObject(reinterpret_cast<hkReferencedObject*>(c.m_memoryWatchDog));

        auto* pairs = new PairTable;
        m_broadPhaseDispatcher = pairs;
        auto* phantom = FnvHavok::Own(new WorldOverlapPair<2>);
        m_phantomBroadPhaseListener = phantom;
        auto* entities = FnvHavok::Own(new EntityPair(*this));
        m_entityEntityBroadPhaseListener = entities;
        auto* border = FnvHavok::Own(new WorldOverlapPair<3>);
        m_broadPhaseBorderListener = border;
        pairs->Install(*entities, *phantom, *border);

        {
            ScopedReference<SimpleContactFactory> factory{FnvHavok::Own(new SimpleContactFactory(*this))};
            m_collisionDispatcher = FnvHavok::Own(new hkpCollisionDispatcher(DefaultWorldAgent, factory.object));
        }
        auto* dispatcher = static_cast<hkpCollisionDispatcher*>(m_collisionDispatcher);
        auto* filter = c.m_collisionFilter ? RetainWorldObject(c.m_collisionFilter) :
            FnvHavok::Own(new hkpNullCollisionFilter);
        m_collisionFilter = filter;
        auto* convex = c.m_convexListFilter ? RetainWorldObject(c.m_convexListFilter) :
            FnvHavok::Own(new hkpConvexListFilter);
        m_convexListFilter = convex;
        auto* input = new WorldInput{};
        m_collisionInput = input;
        input->Init(c, dispatcher, filter, convex, &dispatcher->m_pCollisionQualityInfo[1], input->settings, step);
        hkVector4 low, high, scale;
        low.m_vComponents = input->m_aabb32Info.m_kAabbMin.m_vComponents;
        high.m_vComponents = input->m_aabb32Info.m_kAabbMaximum.m_vComponents;
        scale.m_vComponents = input->m_aabb32Info.m_kAabbScale.m_vComponents;
        phase->Set32BitOffsetAndScale(low, high, scale);
        SetupContactMgrFactories(*dispatcher, *this);

        switch (m_simulationType) {
        case hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED:
            m_modifyConstraintCriticalSection = FnvHavok::CreateWorldLock(4000);
            m_propertyMasterLock = FnvHavok::CreateWorldLock(4000);
            m_simulation = CreateMultithreadedSimulation(this);
            m_minDesiredIslandSize = c.m_minDesiredIslandSize;
            break;
        case hkpWorldCinfo::SIMULATION_TYPE_CONTINUOUS:
            m_simulation = CreateContinuousSimulation(this);
            break;
        case hkpWorldCinfo::SIMULATION_TYPE_DISCRETE:
            m_simulation = FnvHavok::Own(new hkpSimulation(this));
            break;
        }
        if (!m_simulation) throw std::bad_alloc{};
        m_islandDirtyListCriticalSection = FnvHavok::CreateWorldLock(4000);
        m_simulation->m_frameMarkerPsiSnap = c.m_frameMarkerPsiSnap;
        dispatcher->m_fExpectedMaxLinearVelocity = c.m_expectedMaxLinearVelocity;
        dispatcher->m_fExpectedMinPsiDeltaTime = c.m_expectedMinPsiDeltaTime;
        FnvWorld::SetCollisionQuality(dispatcher->m_pCollisionQualityInfo, dispatcher->m_aucByteGrid,
                                      c, gravity, m_simulationType);

        auto* fixed = FnvHavok::Own(new hkpSimulationIsland(this));
        m_fixedIsland = fixed;
        fixed->flags26 &= 0xf0;
        if (!m_wantSimulationIslands) AppendIsland(*this, true);
        {
            hkpRigidBodyCinfo config;
            config.m_mass = 0.f;
            config.m_motionType = 5;
            ScopedReference<hkpRigidBody> body{FnvHavok::Own(new hkpRigidBody(config))};
            m_fixedRigidBody = body.object;
            addEntity(body.object, 1);
        }
        step.set(0.f, .016666668f);
        if (c.m_broadPhaseBorderBehaviour != hkpWorldCinfo::BROADPHASE_BORDER_DO_NOTHING)
            m_broadPhaseBorder = new bpb::hkpBroadPhaseBorder(
                this, c.m_broadPhaseBorderBehaviour, c.m_mtPostponeAndSortBroadPhaseBorderCallbacks);
        auto* maintenance = FnvHavok::Own(new hkpDefaultWorldMaintenanceMgr);
        m_maintenanceMgr = maintenance;
        maintenance->Initialize(this);
        if (c.m_fireCollisionCallbacks) hkpCollisionCallbackUtil_addCollisionCallbackUtil(this);
        if (c.m_useKdTree) m_kdTreeManager = CreateKdTreeWorldManager(this, 0);
        else if (c.m_useMultipleTree) m_kdTreeManager = CreateMultipleTreeWorldManager(this, c.m_treeUpdateType, 0.f);
        if (m_kdTreeManager) m_autoUpdateTree = c.m_autoUpdateKdTree;
        if (m_simulationType != hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED)
            m_multiThreadCheck.m_markCount |= 0x8000;
        m_multithreadedSimulationJobData = new WorldJobs;
    } catch (...) {
        ReleaseWorld(false);
        throw;
    }
}

// 00c93580. The fixed body must survive removal from the world.
void hkpWorld::removeAll()
{
    while (m_phantoms.getSize()) removePhantom(m_phantoms[0]);
    auto clear = [this](hkArray<void*>& islands) {
        while (islands.getSize()) {
            auto* island = static_cast<hkpSimulationIsland*>(islands[0]);
            if (!island->entities.count) break;
            removeEntity(island->entities.data[0]);
        }
    };
    clear(m_activeSimulationIslands);
    clear(m_inactiveSimulationIslands);
    auto* fixed = static_cast<hkpSimulationIsland*>(m_fixedIsland);
    {
        ScopedReference<hkpEntity> anchor{RetainWorldObject(static_cast<hkpEntity*>(m_fixedRigidBody))};
        removeEntity(anchor.object);
        while (fixed->entities.count) removeEntity(fixed->entities.data[0]);
        addEntity(anchor.object, 1);
    }
    if (!m_wantSimulationIslands && m_activeSimulationIslands.getSize()) {
        auto* island = static_cast<hkpSimulationIsland*>(m_activeSimulationIslands.back());
        ClearSlotReference(this, island);
        delete island;
        --m_activeSimulationIslands.m_iElementCount;
    }
    hkpWorldCallbackUtil_fireWorldRemoveAll(this);
}

// 00c93e50. A failed constructor has no externally published world to notify.
hkpWorld::~hkpWorld() { ReleaseWorld(true); }

void hkpWorld::ReleaseWorld(bool initialized)
{
    delete static_cast<WorldJobs*>(m_multithreadedSimulationJobData);
    m_multithreadedSimulationJobData = nullptr;
    ReleaseReference(m_maintenanceMgr);
    FnvHavok::DestroyWorldLock(m_modifyConstraintCriticalSection);
    FnvHavok::DestroyWorldLock(m_propertyMasterLock);
    FnvHavok::DestroyWorldLock(m_islandDirtyListCriticalSection);
    m_modifyConstraintCriticalSection = m_propertyMasterLock = m_islandDirtyListCriticalSection = nullptr;
    ReleaseReference(m_memoryWatchDog);
    if (initialized) {
        removeAll();
        removeEntity(static_cast<hkpEntity*>(m_fixedRigidBody));
    } else {
        while (m_phantoms.getSize()) removePhantom(m_phantoms[0]);
        if (auto* island = static_cast<hkpSimulationIsland*>(m_fixedIsland))
            while (island->entities.count) removeEntity(island->entities.data[0]);
        for (int i = 0; i != m_activeSimulationIslands.getSize(); ++i)
            delete static_cast<hkpSimulationIsland*>(m_activeSimulationIslands[i]);
        m_activeSimulationIslands.m_iElementCount = 0;
    }
    m_fixedRigidBody = nullptr;
    if (auto* fixed = static_cast<hkpSimulationIsland*>(m_fixedIsland)) {
        ClearSlotReference(this, fixed);
        delete fixed;
        m_fixedIsland = nullptr;
    }
    if (initialized) hkpWorldCallbackUtil_fireWorldDeleted(this);
    else if (m_broadPhaseBorder)
        static_cast<bpb::hkpBroadPhaseBorder*>(m_broadPhaseBorder)->WorldDeletedCallback(this);
    ReleaseReference(m_broadPhase);
    ReleaseReference(m_collisionDispatcher);
    delete static_cast<PairTable*>(m_broadPhaseDispatcher);
    ReleaseReference(m_broadPhaseBorder);
    delete static_cast<WorldOverlapPair<2>*>(m_phantomBroadPhaseListener);
    delete static_cast<EntityPair*>(m_entityEntityBroadPhaseListener);
    delete static_cast<WorldOverlapPair<3>*>(m_broadPhaseBorderListener);
    ReleaseReference(m_collisionFilter);
    ReleaseReference(m_convexListFilter);
    delete static_cast<WorldInput*>(m_collisionInput);
    if (m_simulation) m_simulation->removeReference();
    delete static_cast<WorldOperations*>(m_pendingOperations);
    ReleaseReference(m_kdTreeManager);
    delete static_cast<ViolatedConstraints*>(m_violatedConstraintArray);
}
