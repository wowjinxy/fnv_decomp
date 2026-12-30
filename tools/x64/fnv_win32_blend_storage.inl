// A36890 / A370B0 / A37170. MSVC supplies the count word and destroys
// smart pointers in reverse order. Only the item pointer is initialized.
#include "MemoryManager.h"
#include <cfloat>
#include <cstddef>
extern MemoryManager g_memoryManager;
using BlendItem = NiBlendInterpolator__InterpArrayItem;
static_assert(sizeof(BlendItem) == 24 && offsetof(BlendItem, m_fLastEvaluationTime) == 20);
static_assert(sizeof(NiBlendInterpolator) == 48 && offsetof(NiBlendInterpolator, m_pkInterpArray) == 20);
static_assert(offsetof(NiBlendInterpolator, m_fHighEaseSpinner) == 44);

void* BlendItem::operator new[](size_t bytes)
{
    return g_memoryManager.Allocate(static_cast<unsigned>(bytes));
}
void BlendItem::operator delete[](void* memory) noexcept
{
    g_memoryManager.Deallocate(memory);
}

// 011A83FF. Both the viewer and resizing use this same byte.
unsigned char NiBlendInterpolator::ms_ucArrayGrowBy = 2;

NiBlendInterpolator::NiBlendInterpolator() : NiBlendInterpolator(false, 0.f, 0) {}
NiBlendInterpolator::NiBlendInterpolator(bool managed, float threshold, unsigned char size)
    : m_uFlags(managed ? 1 : 0), m_ucArraySize(size), m_ucInterpCount(0), m_ucSingleIdx(0xff),
      m_cHighPriority(-128), m_cNextHighPriority(-128), m_pkInterpArray(nullptr),
      m_pkSingleInterpolator(nullptr), m_fWeightThreshold(threshold), m_fSingleTime(-FLT_MAX),
      m_fHighSumOfWeights(-FLT_MAX), m_fNextHighSumOfWeights(-FLT_MAX), m_fHighEaseSpinner(-FLT_MAX)
{
    if (size)
        m_pkInterpArray = new BlendItem[size];
}

NiBlendInterpolator::~NiBlendInterpolator()
{
    delete[] m_pkInterpArray;
}
