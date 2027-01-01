#pragma once
#include "NiTArray.h"
#include "NiTMallocInterface.h"

// A90180 resizes the table, not the objects or callbacks it points to.
template<class T>
static void ResizeSlots(NiTArray<T*, NiTMallocInterface<T*>>& a, unsigned n)
{
    if (n == a.m_usMaxSize)
        return;
    if (n < a.m_usSize) {
        for (unsigned i = n; i < a.m_usSize; ++i)
            if (a.m_pBase[i]) {
                a.m_pBase[i] = nullptr;
                --a.m_usESize;
            }
        a.m_usSize = static_cast<unsigned short>(n);
    }
    auto** old = a.m_pBase;
    a.m_usMaxSize = static_cast<unsigned short>(n);
    a.m_pBase = n ? NiTMallocInterface<T*>::Allocate(a.m_usMaxSize) : nullptr;
    for (unsigned i = 0; i < a.m_usMaxSize; ++i)
        a.m_pBase[i] = i < a.m_usSize ? old[i] : nullptr;
    NiTMallocInterface<T*>::Deallocate(old);
}
