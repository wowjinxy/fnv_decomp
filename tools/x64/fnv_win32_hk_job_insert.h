#pragma once
#include "fnv_win32_hk_job_storage.h"
#include "fnv_win32_hk_job_ring.h"

// D057A0/D057F0 always transfer a whole slot. A short producer's local
// record is only the prefix: do not read the rest from unrelated locals.
template<class T>
inline S_00d056a0_Elem fnvJobSlot(const T& job)
{
    static_assert(sizeof(T) <= sizeof(S_00d056a0_Elem));
    S_00d056a0_Elem slot{};
    std::memcpy(&slot, &job, sizeof(job));
    return slot;
}

// Distributed builds use overlapping 128-byte windows into packed arrays.
// Preserve their physical stride and only pad beyond the end of the array.
template<class T, size_t N>
inline S_00d056a0_Elem fnvJobWindow(const T (&jobs)[N], size_t index)
{
    static_assert(sizeof(T) == 0x60 || sizeof(T) == 0x70);
    const size_t offset = index * sizeof(T);
    const size_t remaining = sizeof(jobs) - offset;
    S_00d056a0_Elem slot{};
    std::memcpy(&slot, reinterpret_cast<const unsigned char*>(&jobs) + offset,
                remaining < sizeof(slot) ? remaining : sizeof(slot));
    return slot;
}

int __cdecl hkCpuSolveConstraintsJob(void* thread, void* queue, void* job);
int __cdecl hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob(void*, void*, void*) noexcept;
namespace fnv_00d95cf0 {
    int __cdecl integrateJob(void*, void*, void*);
}
