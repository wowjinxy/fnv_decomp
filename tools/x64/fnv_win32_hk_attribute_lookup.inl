#include "fnv_win32_hk_attribute.h"

// E5C4D0 returns an owning copy; E5C540 borrows from the original group.
hkRefVariant::hkRefVariant(const hkRefVariant& other) throw() : m_pRetainedObject(other.m_pRetainedObject) {
    if (m_pRetainedObject)
        m_pRetainedObject->addReference();
}

hkRefVariant::~hkRefVariant() throw() {
    if (m_pRetainedObject)
        m_pRetainedObject->removeReference();
    m_pRetainedObject = nullptr;
}

// @fnv 0x00e5c4d0
__declspec(noinline) hkRefVariant hkxAttributeGroup::findAttributeVariantByName(const char* name) const {
    const int index = findAttributeIndexByName(name);
    if (index < 0)
        return hkRefVariant{};
    return m_attributes.m_data[index].m_value;
}

// @fnv 0x00e3e840
hkRefVariant hkxAttributeHolder::findAttributeVariantByName(const char* name) const {
    if (name) {
        for (int i = 0; i < m_attributeGroups.m_iElementCount; ++i) {
            const hkRefVariant found = m_attributeGroups.m_data[i].findAttributeVariantByName(name);
            if (found.m_pRetainedObject)
                return hkRefVariant(found);
        }
    }
    return hkRefVariant{};
}
