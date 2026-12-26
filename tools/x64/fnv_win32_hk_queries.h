#pragma once
#include "fnv_win32_hk_job_storage.h"

// Each run callback receives the same queue-owned 128-byte input/output
// slot. The narrower per-job views are only used before the next fetch.
int __cdecl hkCpuMoppAabbQueryJob(void*, void*); // DF7010
int __cdecl hkCpuPairGetClosestPointsJob(void*, void*); // DF6F80
int __cdecl hkCpuWorldGetClosestPointsJob(void*, void*); // DF6B50
int __cdecl hkCpuPairLinearCastJob(void*, void*); // DF79D0
int __cdecl hkCpuWorldLinearCastJob(void*, void*); // DF7340
int __cdecl hkCpuKdTreeAabbJob(void*, void*); // DF6950
int __cdecl hkCpuAabbTreeAabbJob(void*, void*); // DF6850
int __cdecl hkCpuShapeRayCastJob(void*, void*); // DF94B0
int __cdecl hkCpuWorldRayCastJob(void*, void*); // DF8DF0
int __cdecl hkCpuKdTreeBuildJobFast(void*, void*); // DF7D60
int __cdecl hkCpuKdTreeBuildFastDistributedJob(void*, void*); // DF7E20
int __cdecl hkCpuKdTreeBuildFastDistributedSubJob(void*, void*); // DF8440
int __cdecl hkCpuKdTreeBuildSetupJob(void*, void*); // DF8800
int __cdecl hkCpuKdTreeBuildCoordinatorJob(void*, void*); // DF8570
int __cdecl hkCpuAutoRayBundleJob(void*, void*); // DF7C00
namespace FnvHkQueries {
    int __cdecl popQuery(void*, void*, void*, void*);
    int __cdecl finishQuery(void*, void*, const void*, void*);
    int __cdecl popRay(void*, void*, void*, void*);
    int __cdecl finishRay(void*, void*, const void*, void*);
}
void __cdecl hkpCollisionQueryJobQueueUtils_registerWithJobQueue(FnvJobQueueStorage*);
void __cdecl hkpRayCastQueryJobQueueUtils_registerWithJobQueue(FnvJobQueueStorage*);
