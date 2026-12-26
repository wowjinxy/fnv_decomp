#pragma once
#include "hkStatisticsCollector.h"
#include "fnv_win32_hk_stat_size.h"

// CD2B00 and D07CF0: capacity sets the query size, not necessarily the
// number of bytes the heap reports. The two high bits are array flags.
namespace FnvHkStats {
template<class Array>
inline void reportWorldArray(hkStatisticsCollector* c, const char* name, const Array& array,
                             int stride = sizeof(*static_cast<Array*>(nullptr)->m_data))
{
    if ((array.m_iCapacityState & 0x80000000u) && !c->m_includeUnmanagedArrayMemory)
        return;
    int bytes = hkStatisticsCollector_getAllocatedSize(array.m_data,
        (array.m_iCapacityState & 0x3fffffff) * stride);
    c->AddMemoryChunk(3, name, array.m_data, array.m_iElementCount * stride, bytes);
}
}
