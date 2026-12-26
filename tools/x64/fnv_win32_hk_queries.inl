#include "fnv_win32_hk_queries.h"

// @fnv 0x00da3400
void __cdecl hkpCollisionQueryJobQueueUtils_registerWithJobQueue(FnvJobQueueStorage* queue)
{
    static FnvJobRun runs[7]; // 01269AF0
    runs[3] = hkCpuPairLinearCastJob;
    runs[4] = hkCpuWorldLinearCastJob;
    runs[0] = hkCpuMoppAabbQueryJob;
    runs[1] = hkCpuPairGetClosestPointsJob;
    runs[2] = hkCpuWorldGetClosestPointsJob;
    runs[5] = hkCpuKdTreeAabbJob;
    runs[6] = hkCpuAabbTreeAabbJob;
    queue->setHandler(2, {runs, 7, FnvHkQueries::popQuery, FnvHkQueries::finishQuery});
}

// @fnv 0x00da3480
void __cdecl hkpRayCastQueryJobQueueUtils_registerWithJobQueue(FnvJobQueueStorage* queue)
{
    static FnvJobRun runs[8]; // 01269AD0
    runs[0] = hkCpuShapeRayCastJob;
    runs[1] = hkCpuWorldRayCastJob;
    runs[2] = hkCpuKdTreeBuildJobFast;
    runs[3] = hkCpuKdTreeBuildFastDistributedJob;
    runs[4] = hkCpuKdTreeBuildFastDistributedSubJob;
    runs[5] = hkCpuKdTreeBuildSetupJob;
    runs[6] = hkCpuKdTreeBuildCoordinatorJob;
    runs[7] = hkCpuAutoRayBundleJob;
    queue->setHandler(3, {runs, 8, FnvHkQueries::popRay, FnvHkQueries::finishRay});
}
