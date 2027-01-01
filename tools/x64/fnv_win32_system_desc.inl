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

#include "fnv_win32_resize_slots.h"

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
