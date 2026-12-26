#pragma once
#include "fnv_win32_hk_job_storage.h"
#include "fnv_win32_hk_job_ring.h"
#include "fnv_win32_hk_job_thread.h"
#include "fnv_win32_hk_semaphore.h"
#include "fnv_win32_monitor_slot.h"
#include "hkMonitorStream.h"
#include <intrin.h>
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

namespace {
    inline void recordJobMarker(const char* name)
    {
        auto* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_0126835c));
        auto*& cursor = stream->m_end.m_storage;
        if (cursor < stream->m_capacityMinus16.m_storage) {
            std::memcpy(cursor, &name, 4);
            _ReadWriteBarrier();
            const unsigned tick = static_cast<unsigned>(__rdtsc());
            std::memcpy(cursor + 4, &tick, 4);
            cursor += 12;
        }
    }
}
