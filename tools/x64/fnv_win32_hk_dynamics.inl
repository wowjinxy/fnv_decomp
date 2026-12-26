#include "fnv_win32_hk_world_jobs.h"

// The queue passes one 128-byte job plus a separate 16-byte-prefixed
// replacement. Keep each callback's typed view local to its implementation.
namespace FnvHkJobs {
    static_assert(sizeof(D96600Blob) == 128 && offsetof(D96600Blob, unk18) == 0x18);
    static_assert(offsetof(S00d967a0_Rec, m1C) == 0x1c && sizeof(S00d967a0_Rec) <= 128);
    static_assert(offsetof(JobRecord, m_kJob) == 16 && sizeof(JobRecord) <= 144);
    static_assert(offsetof(fnv_00d969e0::Out, m_kEvent) == 16 && sizeof(fnv_00d969e0::Out) <= 144);

    int __cdecl popIntegrate(void* q, void* data, void* src, void* dst)
    {
        return PopPart(reinterpret_cast<int>(q), reinterpret_cast<int>(data),
                       static_cast<D96600Blob*>(src), static_cast<D96600Blob*>(dst));
    }

    int __cdecl finishIntegrate(void* q, void* data, const void* src, void* dst)
    {
        return fnv_00d969e0::hkpJobQueueUtils_finishIntegrateJob(static_cast<fnv_00d969e0::A0Cls*>(q),
            reinterpret_cast<int>(data), static_cast<fnv_00d969e0::Ev*>(const_cast<void*>(src)),
            static_cast<fnv_00d969e0::Out*>(dst));
    }

    int __cdecl popCollision(void* q, void* data, void* src, void* dst)
    {
        return SplitRecord(reinterpret_cast<int>(q), reinterpret_cast<int>(data),
                           static_cast<S00d967a0_Rec*>(src), static_cast<S00d967a0_Rec*>(dst));
    }

    int __cdecl finishCollision(void* q, void* data, const void* src, void* dst)
    {
        return TryCreateSubtype14Job(q, data, *static_cast<const DynamicsJob*>(src),
                                    *static_cast<JobRecord*>(dst));
    }
}
