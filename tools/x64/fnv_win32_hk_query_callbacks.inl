#include "fnv_win32_hk_queries.h"

namespace FnvHkQueries {
    static_assert(sizeof(SDF7_JobQueueEntry) == 128 && sizeof(JobSrc) <= 128);
    static_assert(sizeof(Obj_df7a90) <= 128 && sizeof(JobOut) <= 144);

    int __cdecl popQuery(void* queue, void* data, void* src, void* dst)
    {
        return SplitJob(queue, data, *static_cast<SDF7_JobQueueEntry*>(src),
                       *static_cast<SDF7_JobQueueEntry*>(dst));
    }
    int __cdecl finishQuery(void* queue, void* data, const void* src, void*)
    {
        return hkpCollisionQueryJobQueueUtils_finishCollisionJob(
            reinterpret_cast<int>(queue), reinterpret_cast<int>(data),
            static_cast<Obj_df7a90*>(const_cast<void*>(src)));
    }
    int __cdecl popRay(void* queue, void* data, void* src, void* dst)
    {
        return CopyAndAdvance(reinterpret_cast<unsigned>(queue), reinterpret_cast<unsigned>(data),
                             static_cast<char*>(src), static_cast<int*>(dst));
    }
    int __cdecl finishRay(void* queue, void* data, const void* src, void* dst)
    {
        return hkpRayCastQueryJobQueueUtils_finishRayCastQueryJob(queue, data,
            static_cast<JobSrc*>(const_cast<void*>(src)), static_cast<JobOut*>(dst));
    }
}
