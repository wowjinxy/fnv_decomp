// PC 00cfc030/00cfc140. Shared by both native Windows builds.
#include "hkpCollisionDispatcher.h"
#include "fnv_collision_factory.h"
#include "hkMemoryRouter.h"
#include "hkStatisticsCollector.h"
#include <cstring>
#include <cstdio>
#include <initializer_list>
#include <new>
#include <stdexcept>

void hkAgent3Bridge_registerAgent3(hkpCollisionDispatcher*);

using Dispatcher = hkpCollisionDispatcher;
static_assert(sizeof(Dispatcher::DebugTable) == 0xc00);
static_assert(sizeof(Dispatcher::IntegerPair) == 8);
static_assert(sizeof(Dispatcher::CollisionAgentFunctionTable) == (sizeof(void*) == 4 ? 20 : 40));
static_assert(sizeof(Dispatcher::SymmetricAgent3FunctionTable) == (sizeof(void*) == 4 ? 80 : 128));

Dispatcher::CollisionAgentFunctionTable::CollisionAgentFunctionTable()
    : m_pCreateFunc(nullptr), m_pQueryPenetrationsFunc(nullptr), m_pGetPenetrationsFunc(nullptr),
      m_pLinearCastFunc(nullptr), m_bIsFlipped(false), m_bIsPredictive(false) {}

Dispatcher::Agent3FunctionTable::Agent3FunctionTable()
    : m_pCreateFunc(nullptr), m_pAgent3DestroyFuncs(nullptr), m_pAgentFunction3(nullptr),
      m_pAgentFunction4(nullptr), m_pAgentFunction5(nullptr), m_pCreateZombieFunc(nullptr),
      m_pUpdateFilterFunc(nullptr), m_pCalcStats(nullptr), m_pAgentFunction10(nullptr),
      m_pAgentFunction11(nullptr), m_pAgentFunction7(nullptr), m_pAgentFunction8(nullptr),
      m_bIsPredictive(false), m_bAgentFlag1(false), m_bAgentFlag2(false) {}

// 00cfb240. Each occupied cell owns a reference, including the diagonal.
void hkpCollisionDispatcher::SetContactMgrFactory(hkpContactMgrFactory* factory, int response)
{
    if (!factory || unsigned(response) >= HK_MAX_RESPONSE_TYPE)
        throw std::invalid_argument("invalid collision response");
    auto replace = [factory](hkpContactMgrFactory*& slot) {
        factory->addReference();
        auto* previous = slot;
        slot = factory;
        if (previous) previous->removeReference();
    };
    for (int i = 0; i < HK_MAX_RESPONSE_TYPE; ++i) {
        replace(m_apContactMgrFactoriesByResponsePair[i][response]);
        if (i != response) replace(m_apContactMgrFactoriesByResponsePair[response][i]);
    }
}

void Dispatcher::Set(bool enabled) { m_debugWarnings = enabled; }

Dispatcher::hkpCollisionDispatcher(CreateFunc creation, hkpContactMgrFactory* factory)
    : defaultCreation(creation), m_apContactMgrFactoriesByResponsePair{}, m_aucByteGrid{},
      m_pCollisionQualityInfo{}, dispatchFlags(0), m_pShapeInheritance(nullptr),
      m_numShapeInheritance(0), m_shapeInheritanceCapacity(int(0x80000000u)),
      m_tableDiscrete(nullptr), m_tableContinuous(nullptr), m_tableDiscrete3(nullptr),
      m_tableContinuous3(nullptr), m_fExpectedMaxLinearVelocity(0.f), m_fExpectedMinPsiDeltaTime(0.f)
{
    m_debugWarnings = true;
    for (unsigned i = 0; i < HK_MAX_SHAPE_TYPE; ++i)
        m_auiAlternateTypeFlags[i] = 1u << i;
    hkpCollisionDispatcher_resetCreationFunctions();
    unk1e21 = 0;
    for (auto& row : m_apContactMgrFactoriesByResponsePair)
        for (auto& slot : row) {
            if (factory) factory->addReference();
            slot = factory;
        }
}

void Dispatcher::FreeBuffers()
{
    for (auto** ptr : {&m_tableDiscrete, &m_tableContinuous, &m_tableDiscrete3, &m_tableContinuous3})
        if (*ptr) {
            hkMemoryRouter::getInstance().heap().blockFree(*ptr, sizeof(DebugTable));
            *ptr = nullptr;
        }
}

Dispatcher::~hkpCollisionDispatcher() throw()
{
    FreeBuffers();
    for (auto& row : m_apContactMgrFactoriesByResponsePair)
        for (auto* slot : row)
            if (slot) slot->removeReference();
    if (m_shapeInheritanceCapacity >= 0 && m_pShapeInheritance)
        hkMemoryRouter::getInstance().heap().bufFree(m_pShapeInheritance,
            (m_shapeInheritanceCapacity & 0x3fffffff) * int(sizeof(IntegerPair)));
}

void Dispatcher::calcContentStatistics(hkStatisticsCollector* collector, const hkClass*) const
{
    if (m_shapeInheritanceCapacity >= 0 || collector->m_includeUnmanagedArrayMemory) {
        const int bytes = (m_shapeInheritanceCapacity & 0x3fffffff) * int(sizeof(IntegerPair));
        const int allocated = m_pShapeInheritance ?
            hkMemoryRouter::getInstance().heap().getAllocatedSize(m_pShapeInheritance, bytes) : 0;
        collector->AddMemoryChunk(3, "shapeInheritanceArray", m_pShapeInheritance,
                                  m_numShapeInheritance * int(sizeof(IntegerPair)), allocated);
    }
    for (const auto& row : m_apContactMgrFactoriesByResponsePair)
        for (auto* slot : row)
#if defined(_M_IX86)
            collector->addReferencedObject("contactMgrFactory", slot, 0);
#else
            collector->addChildObject("contactMgrFactory", slot, nullptr);
#endif
}

// 00cfb510 / 00cfbf60. Descendants inherit each new ancestor too.
void Dispatcher::updateShapeInheritance(int child, int parent, bool)
{
    auto& flags = m_auiAlternateTypeFlags[child];
    const auto inherited = m_auiAlternateTypeFlags[parent];
    if ((flags & inherited) == inherited) return;
    flags |= inherited;
    for (int i = 0; i < m_numShapeInheritance; ++i) {
        const auto& edge = m_pShapeInheritance[i];
        if (edge.parent == child)
            updateShapeInheritance(edge.child, child, true);
    }
}

void Dispatcher::registerAlternateShapeType(int child, int parent)
{
    if (unsigned(child) >= HK_MAX_SHAPE_TYPE || unsigned(parent) >= HK_MAX_SHAPE_TYPE ||
        (m_auiAlternateTypeFlags[parent] & (1u << child)))
        throw std::invalid_argument("invalid or cyclic shape inheritance");
    for (int i = 0; i < m_numShapeInheritance; ++i) {
        const auto& edge = m_pShapeInheritance[i];
        if (edge.child == child && edge.parent == parent) {
            --m_numShapeInheritance;
            std::memmove(m_pShapeInheritance + i, m_pShapeInheritance + i + 1,
                         (m_numShapeInheritance - i) * sizeof(IntegerPair));
            break;
        }
    }
    const int capacity = m_shapeInheritanceCapacity & 0x3fffffff;
    if (m_numShapeInheritance == capacity) {
        auto& heap = hkMemoryRouter::getInstance().heap();
        int bytes = (capacity ? capacity * 2 : 1) * int(sizeof(IntegerPair));
        auto* fresh = static_cast<IntegerPair*>(heap.bufAlloc(bytes));
        if (!fresh) throw std::bad_alloc();
        if (m_numShapeInheritance)
            std::memcpy(fresh, m_pShapeInheritance, m_numShapeInheritance * sizeof(IntegerPair));
        if (m_shapeInheritanceCapacity >= 0 && m_pShapeInheritance)
            heap.bufFree(m_pShapeInheritance, capacity * int(sizeof(IntegerPair)));
        m_pShapeInheritance = fresh;
        m_shapeInheritanceCapacity = bytes / int(sizeof(IntegerPair));
    }
    updateShapeInheritance(child, parent, false);
    m_pShapeInheritance[m_numShapeInheritance++] = {
        static_cast<hkpShapeType>(child), static_cast<hkpShapeType>(parent)
    };
}

namespace {
void CheckShapePair(int a, int b)
{
    if (a < -1 || b < -1 || a >= Dispatcher::HK_MAX_SHAPE_TYPE || b >= Dispatcher::HK_MAX_SHAPE_TYPE)
        throw std::out_of_range("invalid collision shape pair");
}
}

// 00cfb2a0. A wildcard covers valid shape IDs 1..31, never slot zero.
void Dispatcher::internalRegisterCollisionAgent(hkUchar table[][HK_MAX_SHAPE_TYPE], int index,
    hkpShapeType a, hkpShapeType b, hkpShapeType origA, hkpShapeType origB, DebugTable* debug, int depth)
{
    CheckShapePair(a, b);
    m_bEnableDeprecatedFeature = true;
    for (int i = 0; i < m_numShapeInheritance; ++i) {
        const auto& edge = m_pShapeInheritance[i];
        if (edge.parent == a)
            internalRegisterCollisionAgent(table, index, edge.child, b, origA, origB, debug, depth + 1);
        if (edge.parent == b)
            internalRegisterCollisionAgent(table, index, a, edge.child, origA, origB, debug, depth + 1);
    }
    const int endA = a == HK_SHAPE_ALL ? HK_MAX_SHAPE_TYPE : a + 1;
    const int endB = b == HK_SHAPE_ALL ? HK_MAX_SHAPE_TYPE : b + 1;
    const int priority = depth + (a == HK_SHAPE_ALL) + (b == HK_SHAPE_ALL);
    for (int x = a == HK_SHAPE_ALL ? 1 : int(a); x < endA; ++x)
        for (int y = b == HK_SHAPE_ALL ? 1 : int(b); y < endB; ++y) {
            table[x][y] = static_cast<hkUchar>(index);
            if (debug) {
                auto& e = (*debug)[x][y];
                if (m_debugWarnings && priority > e.m_priority)
                    std::fprintf(stderr, "Collision handler (%d,%d) overrides more specific (%d,%d)\n",
                                 int(origA), int(origB), int(e.m_iAgentTypeA), int(e.m_iAgentTypeB));
                e = {char(origA), char(origB), char(priority)};
            }
        }
}

namespace {
void RegisterPair(Dispatcher& d, int typeA, int typeB, int id, bool predictive, bool agent3)
{
    const auto a = static_cast<hkpShapeType>(typeA), b = static_cast<hkpShapeType>(typeB);
    // Despite the historical field names, the first two maps select
    // Agent2 (discrete/predictive), and the second two select Agent3.
    d.internalRegisterCollisionAgent(agent3 ? d.m_ucAgent2TypeTable : d.m_agent2TypeMap, id,
                                    a, b, a, b, agent3 ? d.m_tableDiscrete3 : d.m_tableDiscrete, 0);
    if (predictive)
        d.internalRegisterCollisionAgent(agent3 ? d.m_ucAgent3TypeTable : d.m_agent3TypeMap, id,
                                        a, b, a, b, agent3 ? d.m_tableContinuous3 : d.m_tableContinuous, 0);
}
}

// 00cfbcc0 installs just Agent2. 00cfbbe0 also routes Agent3 through the bridge.
void Dispatcher::AddSpawnEntry(CollisionAgentFunctionTable* f, int a, int b)
{
    CheckShapePair(a, b);
    if (!f || agent2Count >= HK_MAX_AGENT2_TYPES)
        throw std::invalid_argument("invalid or full Agent2 registry");
    m_agent2Funcs[agent2Count] = *f;
    RegisterPair(*this, a, b, agent2Count++, f->m_bIsPredictive, false);
}

void Dispatcher::AppendRecordAndRegisterAgents(CollisionAgentFunctionTable* f, int a, int b)
{
    AddSpawnEntry(f, a, b);
    RegisterPair(*this, a, b, 1, f->m_bIsPredictive, true);
}

int Dispatcher::registerAgent3(Agent3FunctionTable* f, int a, int b)
{
    CheckShapePair(a, b);
    if (!f) throw std::invalid_argument("missing Agent3 table");
    const bool flipped = a != b && !f->m_bAgentFlag1;
    const bool reuse = f->m_bAgentFlag2;
    if (agent3Count + int(flipped) + int(!reuse) > HK_MAX_AGENT3_TYPES)
        throw std::length_error("full Agent3 registry");
    unk1e21 = 1;
    auto append = [&](hkAgent3::Symmetric symmetry) {
        auto& record = m_kAgent3FunctionTable[agent3Count];
        static_cast<Agent3FunctionTable&>(record) = *f;
        record.m_eSymmetric = symmetry;
        return agent3Count++;
    };
    if (flipped)
        RegisterPair(*this, b, a, append(hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED), f->m_bIsPredictive, true);
    const int index = reuse ? agent3Count - 1 :
        append(flipped ? hkAgent3::IS_NOT_SYMMETRIC : hkAgent3::IS_SYMMETRIC);
    RegisterPair(*this, a, b, index, f->m_bIsPredictive, true);
    return index;
}

// 00cfb080. Slot zero is deliberately inert in the PC executable:
// 00d10760/70/80 and 00cfb060 return immediately. 00cfb050 clears
// the stream command and both stream callbacks consume zero bytes.
void Dispatcher::hkpCollisionDispatcher_resetCreationFunctions()
{
    agent2Count = agent3Count = 1;
    std::memset(m_agent2TypeMap, 0, sizeof(m_agent2TypeMap));
    std::memset(m_agent3TypeMap, 0, sizeof(m_agent3TypeMap));
    std::memset(m_ucAgent2TypeTable, 0, sizeof(m_ucAgent2TypeTable));
    std::memset(m_ucAgent3TypeTable, 0, sizeof(m_ucAgent3TypeTable));
    auto reset = [](DebugTable* table) {
        if (table)
            for (auto& row : *table)
                for (auto& entry : row) entry.m_priority = 100;
    };
    reset(m_tableDiscrete);
    reset(m_tableContinuous);
    reset(m_tableDiscrete3);
    reset(m_tableContinuous3);

    auto& empty = m_agent2Funcs[0];
    empty.m_pCreateFunc = [](const hkpCdBody&, const hkpCdBody&, const CollisionAgentContext&, hkpContactMgr*) {
        return hkpNullAgent_getNullAgent();
    };
    empty.m_pQueryPenetrationsFunc = [](const hkpCdBody&, const hkpCdBody&, const CollisionAgentContext&, hkpCdBodyPairCollector&) {};
    empty.m_pGetPenetrationsFunc = [](const hkpCdBody&, const hkpCdBody&, const CollisionAgentContext&, hkpCdPointCollector&) {};
    empty.m_pLinearCastFunc = [](const hkpCdBody&, const hkpCdBody&, const ShapeSweepParameters&, hkpCdPointCollector&, hkpCdPointCollector*) {};
    empty.m_bIsFlipped = false;
    empty.m_bIsPredictive = true;
    auto& end = m_kAgent3FunctionTable[0];
    end = SymmetricAgent3FunctionTable{};
    end.m_pCreateFunc = [](const AgentProcessingInput&, FourByteState* entry, hkpAgentData* cursor) {
        *reinterpret_cast<unsigned char*>(entry) = 0;
        return cursor;
    };
    end.m_pAgent3DestroyFuncs = [](FourByteState*, hkpAgentData*, hkpContactMgr*, hkpConstraintOwner&, Dispatcher*) {};
    end.m_pAgentFunction8 = [](const AgentSubtypeMarker&, FourByteState*, hkpAgentData* cursor,
                              hkVector4*, WorldOperationEntry&) { return cursor; };
    end.m_eSymmetric = hkAgent3::IS_SYMMETRIC;

    hkAgent3Bridge_registerAgent3(this);
    m_bEnableDeprecatedFeature = false;
    reset(m_tableDiscrete3);
    reset(m_tableContinuous3);
}
