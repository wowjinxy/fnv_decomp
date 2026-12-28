#pragma once
#include <cstddef>
#include "hkArray.h"

struct ValueCD2A {
    int m_kPointA;
    int m_kPointB;
    ValueCD2A() : m_kPointA(0), m_kPointB(0) {}
};
struct EntryCD2A {
    int m_key;
    int m_unk04;
    ValueCD2A m_uiFilterValue;
};
class OwnerCD2A {
public:
    int unk00[0x78 / 4];
    hkArray<EntryCD2A> m_entries;
    ValueCD2A hkpWorldObject_removeProperty(int key);
};
static_assert(offsetof(OwnerCD2A, m_entries) == 0x78);
static_assert(sizeof(EntryCD2A) == 16 && offsetof(EntryCD2A, m_uiFilterValue) == 8);
static_assert(sizeof(ValueCD2A) == 8);
