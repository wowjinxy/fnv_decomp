#include "fnv_win32_hk_attribute.h"
#include "hkMemoryRouter.h"
#include <new>

// @fnv 0x00e5cdb0
template<> void hkArrayBase<hkxAttribute>::_spliceInto(hkMemoryAllocator& heap,
        int index, int removed, const hkxAttribute* source, int count) {
    const int size = m_iElementCount - removed + count;
    const int tail = m_iElementCount - index - removed;
    const int capacity = getCapacity();
    if (size > capacity) {
        const int doubled = 2 * capacity;
        hkArrayUtil::_reserve(heap, this, size < doubled ? doubled : size, sizeof(hkxAttribute));
    }
    for (int i = 0; i < removed; ++i)
        m_data[index + i].~hkxAttribute();
    // D2CC70 relocates a possibly overlapping tail. No retain or release.
    if (tail)
        std::memmove(m_data + index + count, m_data + index + removed, tail * sizeof(hkxAttribute));
    for (int i = 0; i < count; ++i) {
        auto* item = ::new(m_data + index + i) hkxAttribute;
        item->m_name.CopyFrom(&source[i].m_name);
        if (source[i].m_value.m_pRetainedObject)
            source[i].m_value.m_pRetainedObject->addReference();
        item->m_value.m_pRetainedObject = source[i].m_value.m_pRetainedObject;
    }
    m_iElementCount = size;
}

// @fnv 0x00e5cce0
hkxAttributeGroup& hkxAttributeGroup::operator=(const hkxAttributeGroup& other) {
    m_name.CopyFrom(&other.m_name);
    auto& entries = m_attributes;
    for (int i = 0; i < entries.m_iElementCount; ++i)
        entries.m_data[i].~hkxAttribute();
    // Read the source size only after clearing the destination, even on self-assignment.
    entries.m_iElementCount = 0;
    const int count = other.m_attributes.m_iElementCount;
    if (count)
        entries._insertAt(hkMemoryRouter::getInstance().heap(), 0, other.m_attributes.m_data, count);
    return *this;
}
