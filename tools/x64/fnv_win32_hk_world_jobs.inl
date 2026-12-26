#include "fnv_win32_hk_world_jobs.h"

#include "fnv_win32_hk_queries.h"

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
    hkpCollisionQueryJobQueueUtils_registerWithJobQueue(queue);
    hkpRayCastQueryJobQueueUtils_registerWithJobQueue(queue);
}
