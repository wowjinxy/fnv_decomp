#include "fnv_win32_hk_world_jobs.h"

// The two query registrars still have their own unresolved declarations.
// Carry their receiver as opaque until the query handler tables are typed.
struct TargetObj;
void __cdecl hkpCollisionQueryJobQueueUtils_registerWithJobQueue(TargetObj*);
void __cdecl hkpRayCastQueryJobQueueUtils_registerWithJobQueue(TargetObj*);

// @fnv 0x00d2cca0
void __cdecl registerWorldJobs(FnvJobQueueStorage* queue)
{
    using namespace FnvHkJobs;
    static FnvJobRun dynamics[17]; // 01268A90, shared between types 0 and 1
    for (auto& run : dynamics)
        run = runDynamics;
    if (queue->setup.processorCount < 2)
        queue->setup.processorCount = 2;
    queue->registerJobWithCpuThread(0, 12, 1);
    queue->setHandler(0, {dynamics, 17, popIntegrate, finishIntegrate});
    queue->setHandler(1, {dynamics, 17, popCollision, finishCollision});
    hkpCollisionQueryJobQueueUtils_registerWithJobQueue(reinterpret_cast<TargetObj*>(queue));
    hkpRayCastQueryJobQueueUtils_registerWithJobQueue(reinterpret_cast<TargetObj*>(queue));
}
