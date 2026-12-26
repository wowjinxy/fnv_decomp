// 00d921e0..00d92434. The Agent3 stream carries an Agent2 pointer
// in one 16-byte record, not four 32-bit words.
#include "hkpCollisionAgent.h"
#include "hkpCollisionDispatcher.h"
#include "hkpCollisionInput.h"
#include "hkpCdBody.h"
#include "hkStatisticsCollector.h"
#include "fnv_collision_factory.h"
#include <cstring>
#include <stdexcept>

void hkpCollisionAgent::operator delete(void* ptr) { hkReferencedObject::operator delete(ptr); }

// Both 00d10790 and 00d107a0 return the same static null agent.
// The PC constructor (00d107b0) sets the contact manager to null.
inline hkpCollisionAgent::hkpCollisionAgent(hkpContactMgr* manager) : m_contactMgr(manager) {}
inline hkpCollisionAgent::~hkpCollisionAgent() throw() {}
class hkpNullAgent final : public hkpCollisionAgent
{
public:
    hkpNullAgent() : hkpCollisionAgent(nullptr) { m_memSizeAndFlags = 0; }
    // The PC null-agent vtable at 010cd54c returns immediately for these slots.
    void getPenetrations(const hkpCdBody&, const hkpCdBody&, const CollisionAgentContext&, hkpCdBodyPairCollector&) override {}
    void getClosestPoints(const hkpCdBody&, const hkpCdBody&, const CollisionAgentContext&, hkpCdPointCollector&) override {}
    void linearCast(const hkpCdBody&, const hkpCdBody&, const ShapeSweepParameters&, hkpCdPointCollector&, hkpCdPointCollector*) override {}
    void ProcessAgent(const hkpCdBody&, const hkpCdBody&, const GskAgentInput&, WorldOperationEntry&) override {}
    void cleanup(hkpConstraintOwner&) override {}
    void ProcessContactPoints(const hkpCdBody&, const hkpCdBody&, const CollisionAgentContext&, hkpConstraintOwner&) override {}
    void RemovePoint(const CollisionAgentContext&) override {}
    void WarpTime(float, float, const CollisionAgentContext&) override {}
    void removePoint(unsigned short) override {}
    void CommitPotentialContactPoint(unsigned short) override {}
    void MarkContactPointAsZombie(unsigned short) override {}
};

hkpCollisionAgent* hkpNullAgent_getNullAgent()
{
    static hkpNullAgent agent;
    return &agent;
}


namespace FnvAgentBridge {
// Only the common prefix of hkpAgent3Input is required; the NN and
// 1N machines have different types for the state trailing these fields.
struct Input
{
    const hkpCdBody* a;
    const hkpCdBody* b;
    const hkpCdBody* overrideA;
    const hkpCollisionInput* collision;
    hkpContactMgr* manager;
};
static_assert(sizeof(Input) == 5 * sizeof(void*));
constexpr int RecordBytes = 16;
static_assert(sizeof(hkpCollisionAgent*) <= RecordBytes);

static hkpCollisionAgent* Child(const hkpAgentData* data)
{
    hkpCollisionAgent* child;
    std::memcpy(&child, data, sizeof(child));
    return child;
}

static hkpAgentData* Next(hkpAgentData* data)
{
    return reinterpret_cast<hkpAgentData*>(reinterpret_cast<unsigned char*>(data) + RecordBytes);
}

static hkpAgentData* Create(const AgentProcessingInput& source, FourByteState* entry, hkpAgentData* data)
{
    Input input;
    std::memcpy(&input, &source, sizeof(input));
    auto* state = reinterpret_cast<unsigned char*>(entry);
    state[0] = (state[0] & 8) | 6;
    const auto& in = *input.collision;
    const auto& d = *in.m_dispatcher.val();
    const unsigned a = static_cast<hkpShapeType>(input.a->m_shape->m_type);
    const unsigned b = static_cast<hkpShapeType>(input.b->m_shape->m_type);
    if (a >= d.HK_MAX_SHAPE_TYPE || b >= d.HK_MAX_SHAPE_TYPE)
        throw std::out_of_range("invalid bridged collision pair");
    const auto id = in.m_createPredictiveAgents ? d.m_agent3TypeMap[a][b] : d.m_agent2TypeMap[a][b];
    auto create = d.m_agent2Funcs[id].m_pCreateFunc;
    if (!create) throw std::logic_error("missing Agent2 creation callback");
    auto* child = create(*input.a, *input.b, reinterpret_cast<const CollisionAgentContext&>(in), input.manager);
    std::memcpy(data, &child, sizeof(child));
    state[2] = 0xff;
    return Next(data);
}

static hkpAgentData* Process(const AgentSubtypeMarker& source, FourByteState*, hkpAgentData* data,
                             hkVector4*, WorldOperationEntry& result)
{
    Input input;
    std::memcpy(&input, &source, sizeof(input));
    Child(data)->ProcessAgent(*input.a, *input.b, *reinterpret_cast<const GskAgentInput*>(input.collision), result);
    return Next(data);
}
}

void hkAgent3Bridge_registerAgent3(hkpCollisionDispatcher* dispatcher)
{
    using namespace FnvAgentBridge;
    hkpCollisionDispatcher::Agent3FunctionTable f;
    f.m_pCreateFunc = Create;
    f.m_pAgentFunction8 = Process;
    f.m_pAgent3DestroyFuncs = [](FourByteState*, hkpAgentData* data, hkpContactMgr*,
                                hkpConstraintOwner& owner, hkpCollisionDispatcher*) {
        Child(data)->cleanup(owner);
    };
    f.m_pUpdateFilterFunc = [](FourByteState*, hkpAgentData* data, const hkpCdBody& a, const hkpCdBody& b,
                              const CollisionAgentContext& in, hkpContactMgr*, hkpConstraintOwner& owner) {
        Child(data)->ProcessContactPoints(a, b, in, owner);
    };
    f.m_pCalcStats = [](FourByteState*, hkpAgentData* data, const CollisionAgentContext&, hkStatisticsCollector* stats) {
#if defined(_M_IX86)
        stats->addReferencedObject("ChildAgent2", Child(data), 0);
#else
        stats->addChildObject("ChildAgent2", Child(data), nullptr);
#endif
    };
    f.m_pAgentFunction10 = [](FourByteState*, hkpAgentData* data, const CollisionAgentContext& in) {
        Child(data)->RemovePoint(in);
    };
    f.m_pAgentFunction11 = [](FourByteState*, hkpAgentData* data, float from, float to, const CollisionAgentContext& in) {
        Child(data)->WarpTime(from, to, in);
    };
    f.m_pAgentFunction4 = [](FourByteState*, hkpAgentData* data, hkContactPointId id) { Child(data)->removePoint(id); };
    f.m_pAgentFunction5 = [](FourByteState*, hkpAgentData* data, hkContactPointId id) { Child(data)->CommitPotentialContactPoint(id); };
    f.m_pCreateZombieFunc = [](FourByteState*, hkpAgentData* data, hkContactPointId id) { Child(data)->MarkContactPointAsZombie(id); };
    f.m_bIsPredictive = true;
    dispatcher->registerAgent3(&f, HK_SHAPE_ALL, HK_SHAPE_ALL);
}
