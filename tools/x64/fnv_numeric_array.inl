// Win32 save IDs use Gamebryo's large scalar array. The form pointer
// and reference-counted arrays in nitlargearray.inl own different items.
#include "fnv_native_allocator.h"
#include "NiTLargePrimitiveArray.h"
#include "NiTMallocInterface.h"

using NumericIdArray = NiTLargeArray<unsigned, NiTMallocInterface<unsigned>>;
using NumericIdStorage = NiTLargePrimitiveArray<unsigned>;
static_assert(sizeof(NumericIdStorage) == 0x18);
static_assert(offsetof(NumericIdArray, m_pBase) == 4);
static_assert(offsetof(NumericIdArray, m_uiSize) == 0x0c);
static_assert(offsetof(NumericIdArray, m_uiESize) == 0x10);
static_assert(offsetof(NumericIdArray, m_uiGrowBy) == 0x14);

// 00864160 and 008635A0. The constructor does not initialize spare slots.
template<> NumericIdArray::NiTLargeArray(unsigned capacity, unsigned grow)
    : m_pBase(capacity ? static_cast<unsigned*>(_NiMalloc_00aa1070(capacity * sizeof(unsigned))) : nullptr),
      m_uiMaxSize(capacity), m_uiSize(0), m_uiESize(0), m_uiGrowBy(grow) {}
template<> NumericIdStorage::NiTLargePrimitiveArray(unsigned capacity, unsigned grow)
    : NumericIdArray(capacity, grow) {}
template<> NumericIdArray::~NiTLargeArray() { _NiFree_00aa10f0(m_pBase); }
template<> NumericIdStorage::~NiTLargePrimitiveArray() {}

// 00863DB0: clear scalar IDs, not the pointer releases at 00A64250.
template<> void NumericIdStorage::ClearSaveIDs()
{
    for (unsigned i = 0; i < m_uiSize; ++i)
        m_pBase[i] = 0;
    m_uiSize = 0;
    m_uiESize = 0;
}

// @fnv 0x00864280
template<> void NumericIdArray::SetSize(unsigned capacity)
{
    if (capacity == m_uiMaxSize)
        return;
    if (capacity < m_uiSize)
    {
        for (unsigned i = capacity; i < m_uiSize; ++i)
        {
            if (m_pBase[i])
            {
                m_pBase[i] = 0;
                --m_uiESize;
            }
        }
        m_uiSize = capacity;
    }
    unsigned* old = m_pBase;
    m_uiMaxSize = capacity;
    m_pBase = capacity ? static_cast<unsigned*>(_NiMalloc_00aa1070(capacity * sizeof(unsigned))) : nullptr;
    for (unsigned i = 0; i < m_uiSize; ++i)
        m_pBase[i] = old[i];
    for (unsigned i = m_uiSize; i < capacity; ++i)
        m_pBase[i] = 0;
    _NiFree_00aa10f0(old);
}

// @fnv 0x0061bd20
template<> void NumericIdArray::SetAt(unsigned index, const unsigned& value)
{
    if (index >= m_uiSize)
    {
        m_uiSize = index + 1;
        if (value)
            ++m_uiESize;
    }
    else if (value && !m_pBase[index])
        ++m_uiESize;
    else if (!value && m_pBase[index])
        --m_uiESize;
    m_pBase[index] = value;
}

// @fnv 0x00864240
template<> unsigned NumericIdArray::SetAtGrow(unsigned index, const unsigned& value)
{
    if (index >= m_uiMaxSize)
        SetSize(index + m_uiGrowBy);
    SetAt(index, value);
    return index;
}

// @fnv 0x00863d90
template<> unsigned NumericIdArray::Add(const unsigned& value)
{
    return SetAtGrow(m_uiSize, value);
}
