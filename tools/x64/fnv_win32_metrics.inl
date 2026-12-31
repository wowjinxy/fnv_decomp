// 010A1460 RTTI: NiTObjectArray<NiPointer<NiMetricsOutputModule>>.
// Only the inherited NiRefObject prefix is used; the array does not create modules.
#include "NiTObjectArray.h"
#include "fnv_native_allocator.h"
#include <new>

class NiMetricsOutputModule : public NiRefObject {
protected:
    NiMetricsOutputModule() = default;
};

namespace FnvMetrics {
using Slot = NiPointer<NiMetricsOutputModule>;
using Base = NiTArray<Slot, NiTNewInterface<Slot>>;
using Outputs = NiTObjectArray<Slot>;
static_assert(sizeof(Slot) == 4 && sizeof(Outputs) == 16);
static_assert(offsetof(Base, m_pBase) == 4 && offsetof(Base, m_usMaxSize) == 8);
static_assert(offsetof(Base, m_usSize) == 10 && offsetof(Base, m_usESize) == 12);
static_assert(offsetof(Base, m_usGrowBy) == 14);

// C1D790 / A47600: one count word followed by default-constructed slots.
// Release in reverse allocation order even when the logical size is smaller.
static Slot* Allocate(unsigned short capacity)
{
    auto* count = static_cast<unsigned*>(FnvMemory::Allocate(4 + sizeof(Slot) * capacity));
    if (!count)
        return nullptr;
    *count = capacity;
    auto* slots = reinterpret_cast<Slot*>(count + 1);
    for (unsigned i = 0; i < capacity; ++i)
        ::new (slots + i) Slot();
    return slots;
}

static void Free(Slot* slots)
{
    if (slots) {
        auto* count = reinterpret_cast<unsigned*>(slots) - 1;
        for (unsigned i = *count; i; --i)
            slots[i - 1].~Slot();
        FnvMemory::Free(count);
    }
}
}

template<> FnvMetrics::Base::NiTArray(unsigned capacity, unsigned growth)
    : m_pBase(nullptr), m_usMaxSize(static_cast<unsigned short>(capacity)), m_usSize(0),
      m_usESize(0), m_usGrowBy(static_cast<unsigned short>(growth))
{
    if (m_usMaxSize)
        m_pBase = FnvMetrics::Allocate(m_usMaxSize);
}
template<> FnvMetrics::Outputs::NiTObjectArray(unsigned capacity, unsigned growth)
    : NiTArray(capacity, growth) {}

// A9BBC0 / FDB270
template<> FnvMetrics::Base::~NiTArray() { FnvMetrics::Free(m_pBase); }

// @fnv 0x00a9ba90
template<> void FnvMetrics::Base::SetAt(unsigned index, const FnvMetrics::Slot& value)
{
    static const FnvMetrics::Slot empty;
    if (index >= m_usSize) {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (value != empty)
            ++m_usESize;
    } else if (value != empty) {
        if (m_pBase[index] == empty)
            ++m_usESize;
    } else if (m_pBase[index] != empty) {
        --m_usESize;
    }
    // Release the previous module before re-reading and acquiring the source.
    m_pBase[index] = value;
}

// @fnv 0x00a47770
template<> void FnvMetrics::Base::SetSize(unsigned capacity)
{
    if (capacity == m_usMaxSize)
        return;
    if (capacity < m_usSize) {
        for (unsigned i = capacity; i < m_usSize; ++i) {
            if (m_pBase[i].m_pObject) {
                m_pBase[i] = nullptr;
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(capacity);
    }
    auto* old = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_pBase = capacity ? FnvMetrics::Allocate(m_usMaxSize) : nullptr;
    if (capacity)
        for (unsigned i = 0; i < m_usSize; ++i)
            m_pBase[i] = old[i];
    FnvMetrics::Free(old);
}

namespace FnvMetrics {
// 011F600C: FB65E0 / FDB260. Construct before outputs so reverse order
// releases any remaining module references while the lock is still live.
struct Guard {
    CRITICAL_SECTION section;
    Guard() { InitializeCriticalSection(&section); }
    ~Guard() { DeleteCriticalSection(&section); }
};
static_assert(sizeof(Guard) == 24);
static Guard lock;
static Outputs outputs(0, 5); // 011AC040
}

// @fnv 0x00a9bb60
void __cdecl NiMetricsLayer__SDMShutdown()
{
    using namespace FnvMetrics;
    EnterCriticalSection(&lock.section);
    if (outputs.m_usSize) {
        const Slot empty;
        for (unsigned i = 0; i < outputs.m_usSize; ++i)
            outputs.SetAt(i, empty);
    }
    outputs.SetSize(0);
    LeaveCriticalSection(&lock.section);
}
