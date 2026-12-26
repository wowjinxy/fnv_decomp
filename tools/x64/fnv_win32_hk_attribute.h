#pragma once
#include "hkClass.h"
#include "hkxAttribute.h"
#include "hkxAttributeGroup.h"
#include "hkxAttributeHolder.h"
#include <cstring>
#include <cstddef>

template<> void hkArrayBase<hkxAttribute>::_spliceInto(
    hkMemoryAllocator&, int, int, const hkxAttribute*, int);
template<> void hkArrayBase<hkxAttribute>::_insertAt(
    hkMemoryAllocator&, int, const hkxAttribute*, int);

static_assert(sizeof(hkRefVariant) == 4 && sizeof(hkxAttribute) == 8);
static_assert(offsetof(hkxAttribute, m_value) == 4);
static_assert(sizeof(hkxAttributeGroup) == 16 && offsetof(hkxAttributeGroup, m_attributes) == 4);
static_assert(offsetof(hkxAttributeGroup, m_attributes.m_iElementCount) == 8);
static_assert(offsetof(hkxAttributeHolder, m_attributeGroups) == 8 && sizeof(hkxAttributeHolder) == 20);

// The animation records have distinct layouts beyond the array. Read just
// the typed pointer at +8 without aliasing the entire object as another class.
namespace HkAttributes {
template<class T> const T* samples(const hkReferencedObject* object) {
    static_assert(sizeof(hkReferencedObject) == 8 && sizeof(T*) == 4);
    const T* data;
    std::memcpy(&data, reinterpret_cast<const char*>(object) + sizeof(hkReferencedObject), sizeof(data));
    return data;
}
struct EnumItem {
    int value;
    hkStringPtr name;
};
struct Enum : hkReferencedObject {
    hkArray<EnumItem> items;
    int findValue(int, const char**) const;
};
static_assert(sizeof(EnumItem) == 8 && sizeof(Enum) == 20 && offsetof(Enum, items) == 8);
}
