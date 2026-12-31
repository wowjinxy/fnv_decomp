// This translation unit owns both pointer array instantiations.
#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_win32_system_desc.h"
#undef FNV64_NITARRAY_INLINE_BODIES
#include "fnv_native_allocator.h"
#include <new>

namespace FnvD3D9 { FnvSystemDesc* system = nullptr; }

template<> FnvModeDesc** NiTMallocInterface<FnvModeDesc*>::Allocate(unsigned n)
{
    return static_cast<FnvModeDesc**>(_NiMalloc_00aa1070(n * sizeof(FnvModeDesc*)));
}
template<> FnvAdapterDesc** NiTMallocInterface<FnvAdapterDesc*>::Allocate(unsigned n)
{
    return static_cast<FnvAdapterDesc**>(_NiMalloc_00aa1070(n * sizeof(FnvAdapterDesc*)));
}
template<> void NiTMallocInterface<FnvModeDesc*>::Deallocate(FnvModeDesc** p) { _NiFree_00aa10f0(p); }
template<> void NiTMallocInterface<FnvAdapterDesc*>::Deallocate(FnvAdapterDesc** p) { _NiFree_00aa10f0(p); }

// A90180: resize the table, not the pointed-to objects. E7BBF0
// preallocates one slot per adapter and E7B7D0 grows by 16 modes.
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

template<> void NiTArray<FnvModeDesc*, NiTMallocInterface<FnvModeDesc*>>::SetSize(unsigned n)
{
    ResizeSlots(*this, n);
}
template<> void NiTArray<FnvAdapterDesc*, NiTMallocInterface<FnvAdapterDesc*>>::SetSize(unsigned n)
{
    ResizeSlots(*this, n);
}

// E7B9E5 / E7B932: keep all refresh rates, including repeated values.
void FnvModeDesc::AppendRate(unsigned rate)
{
    auto* node = ::new (rates.m_kItemCount.Allocate()) FnvAdapterFormats::Node{nullptr, rates.m_pkTail, rate};
    if (rates.m_pkTail)
        rates.m_pkTail->m_pkNext = node;
    else
        rates.m_pkHead = node;
    rates.m_pkTail = node;
    ++rates.m_kItemCount.m_uiCount;
}

// @fnv 0x00e7bcd0
FnvSystemDesc::~FnvSystemDesc()
{
    for (unsigned i = 0; i < adapters.m_usSize; ++i)
        delete adapters.m_pBase[i];
}
