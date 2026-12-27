#pragma once
#include <cstddef>
#include "hkMemoryRouter.h"
#include "hkArray.h"
#include "fnv_win32_hk_move.h"

// CD1D80/CD1E20 and CDE880/CDE920 have the same control flow, but
// different source and tail strides. Both use the supplied allocator.
template<class T> struct HkSpliceArray {
    T* data;
    int count;
    unsigned capacity;
    void splice(hkMemoryAllocator& heap, int pos, int remove, const T* src, int insert);
    void insertRange(hkMemoryAllocator& heap, int pos, const T* src, int n);
};

template<class T>
void HkSpliceArray<T>::splice(hkMemoryAllocator& heap, int pos, int remove, const T* src, int insert) {
    const int length = count - remove + insert;
    const int tail = count - pos - remove;
    const int cap = capacity & 0x3fffffff;
    if (length > cap)
        hkArrayUtil::_reserve(heap, this, length < cap * 2 ? cap * 2 : length, sizeof(T));
    hkMemUtil_memMove(data + pos + insert, data + pos + remove, tail * sizeof(T));
    for (int i = 0; i < insert; ++i)
        data[pos + i] = src[i];
    count = length;
}

template<class T>
void HkSpliceArray<T>::insertRange(hkMemoryAllocator& heap, int pos, const T* src, int n) {
    splice(heap, pos, 0, src, n);
}

extern template struct HkSpliceArray<short>;
extern template struct HkSpliceArray<int>;
struct ScanObj : HkSpliceArray<short> {
    void insertOne(hkMemoryAllocator& heap, int pos, const short* value);
};
static_assert(sizeof(ScanObj) == 12 && offsetof(ScanObj, count) == 4);
static_assert(sizeof(HkSpliceArray<int>) == 12 && offsetof(HkSpliceArray<int>, capacity) == 8);
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
