#pragma once
#include "fnv_win32_hk_attribute.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"

namespace HkAttributes {
// The capacity sign bit protects only the buffer. Even in packed storage,
// the live elements own variants and tagged strings, released in forward order.
template<class T> inline void destroyArray(hkArray<T>& rows) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    T* data = rows.m_data;
    int count = rows.m_iElementCount;
    for (int i = 0; i < count; ++i)
        data[i].~T();
    rows.m_iElementCount = 0;
    if (!(rows.m_iCapacityState & 0x80000000u))
        heap.bufFree(rows.m_data, (rows.m_iCapacityState & 0x3fffffffu) * sizeof(T));
    rows.m_data = nullptr;
    rows.m_iCapacityState = 0x80000000u;
}
}

template<> inline hkArray<hkxAttribute>::~hkArray() {
    HkAttributes::destroyArray(*this);
}
template<> inline hkArray<hkxAttributeGroup>::~hkArray() {
    HkAttributes::destroyArray(*this);
}
