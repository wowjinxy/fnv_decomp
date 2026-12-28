#pragma once
#include <cstddef>

// 00A82190 reads only the sorted data pointer and unsigned count.
// The 16-byte records in the skin builder own the allocation, not this view.
struct Holder
{
    unsigned short* m_pusData;
    unsigned int m_u4;
    unsigned int m_uiCount;
    bool ContainsSortedSubset(const Holder* pkOther);
};
static_assert(sizeof(Holder) == 12 && offsetof(Holder, m_uiCount) == 8);
