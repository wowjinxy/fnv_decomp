#include "processor.inl"
#include <cmath>
#include <initializer_list>

namespace {
int processCount, previousCount, cleanupCount, failure;
hkpCdBody bodyA, bodyB;
int managerTag, ownerTag;
auto manager = reinterpret_cast<hkpContactMgr*>(&managerTag);

void __cdecl previousPose(const hkpAgent3Input& prev, hkpAgentNnEntry* e, void* data, hkVector4& normal)
{
    ++previousCount;
    if (prev.m_bodyA->m_shape != bodyA.m_shape || prev.m_bodyB->m_shape != bodyB.m_shape ||
        prev.m_bodyA->m_shapeKey != 37 || prev.m_bodyB->m_shapeKey != 59) failure = 21;
    if (prev.m_bodyA->m_parent != &bodyA || prev.m_bodyB->m_parent != &bodyB ||
        prev.m_contactMgr != manager || data != (char*)e + 0x30) failure = 22;
    if (fabsf(prev.m_aTb.position.x - 5) > .001f) failure = 23;
    normal.setZero4();
    normal.w = 2;
}

void* __cdecl processPose(const hkpAgent3ProcessInput& input, hkpAgentNnEntry* e, void* data,
                          hkVector4* plane, hkpProcessCollisionOutput&)
{
    ++processCount;
    if (input.m_contactMgr != manager || data != (char*)e + (plane ? 0x30 : 0x20)) failure = 24;
    bool child = input.m_bodyA->m_parent == &bodyA;
    if (input.m_linearTimInfo.x != 1 || input.m_aTb.position.x != (child ? 4 : 6)) failure = 25;
    if (e->m_ucAgentType == 10 && (!child || input.m_bodyA->m_shapeKey != 0 ||
        input.m_bodyA->m_shape != bodyB.m_shape || input.m_bodyB != &bodyB)) failure = 28;
    if (plane && (input.m_distAtT1 != -3.40282e38f || plane->w != -3.40282e38f)) failure = 26;
    return data;
}

void* __cdecl cleanup(hkpAgentNnEntry* e, void* data, hkpContactMgr* m, hkpConstraintOwner& owner)
{
    ++cleanupCount;
    if (m != manager || (void*)&owner != &ownerTag || data != (char*)e + 0x30) failure = 27;
    return data;
}
}

int exercise_processor()
{
    // Caller-owned aligned scratch; only the fields read by CFEDD0 are populated.
    alignas(16) unsigned char dispatch[sizeof(hkpCollisionDispatcher)]{};
    alignas(16) unsigned char in[sizeof(hkpProcessCollisionInput)]{};
    alignas(16) unsigned char out[sizeof(hkpProcessCollisionOutput)]{};
    alignas(16) unsigned char quality[sizeof(hkpCollisionQualityInfo)]{};
    auto d = reinterpret_cast<hkpCollisionDispatcher*>(dispatch);
    auto q = reinterpret_cast<hkpCollisionQualityInfo*>(quality);
    auto& input = *reinterpret_cast<hkpProcessCollisionInput*>(in);
    auto& output = *reinterpret_cast<hkpProcessCollisionOutput*>(out);
    input.m_pCollisionDispatcher = d;
    input.m_pCollisionQualityInfo = q;
    input.m_fScalar = 2.f;
    input.m_pStepInfo.set(0,1);
    output.m_pConstraintOwner = reinterpret_cast<hkpConstraintOwner*>(&ownerTag);
    // Install independent observers at the three retail offsets for type 1.
    *reinterpret_cast<hkAgent3ProcessFunc*>(dispatch + 0x16dc + 80) = processPose;
    *reinterpret_cast<hkAgent3SepNormalFunc*>(dispatch + 0x16d8 + 80) = previousPose;
    *reinterpret_cast<hkAgent3CleanupFunc*>(dispatch + 0x16b8 + 80) = cleanup;
    alignas(16) float a[44]{}, b[44]{};
    for (float* p : {a,b}) {
        p[0] = p[5] = p[10] = 1;
        p[23] = p[27] = p[31] = 1;
    }
    a[12] = a[20] = 1;
    b[12] = b[20] = 7;
    b[16] = 5;
    alignas(16) int shapes[2][32]{};
    bodyA = hkpCdBody(shapes[0], a);
    bodyB = hkpCdBody(shapes[1], b);
    bodyA.m_shapeKey = 37;
    bodyB.m_shapeKey = 59;

    hkpAgentNnMachineTimEntry entry{};
    entry.m_collidable[0] = reinterpret_cast<hkpLinkedCollidable*>(&bodyA);
    entry.m_collidable[1] = reinterpret_cast<hkpLinkedCollidable*>(&bodyB);
    entry.m_contactMgr = manager;
    entry.m_ucNnTrackType = 1;
    auto run = [&](unsigned char command) {
        entry.m_ucAgentType = command;
        ProcessAgentCFEDD0::hkAgentNnMachine_ProcessAgent(&entry, input, output, nullptr);
    };
    run(0);
    if (processCount || previousCount || cleanupCount) return 11;
    run(2);
    shapes[0][3] = 15;
    shapes[0][5] = reinterpret_cast<int>(shapes[1]);
    float* shape = reinterpret_cast<float*>(shapes[0]);
    shape[11] = shape[12] = shape[17] = shape[22] = 1;
    shape[24] = 2;
    run(10);
    shapes[0][3] = 0;
    if (failure) return failure;
    if (processCount != 2 || entry.m_ucAgentType != 10) return 12;
    entry.m_timeOfSeparatingNormal = -1;
    run(4);
    if (failure) return failure;
    if (processCount != 3 || previousCount || entry.m_timeOfSeparatingNormal != 1) return 13;
    q->m_useContinuousPhysics = 1;
    entry.m_usNumContactPoints = 1;
    run(4);
    if (failure) return failure;
    if (previousCount != 1 || cleanupCount != 1 || processCount != 3) return 14;
    entry.m_timeOfSeparatingNormal = 0;
    entry.m_usNumContactPoints = 0;
    run(12);
    if (previousCount != 1 || cleanupCount != 1 || processCount != 3) return 15;
    return failure;
}
