#include "fnv_win32_hk_snapshot_root.h"
#include "fnv_win32_hk_string_calls.h"

static int afterObject(const hkRootLevelContainer& root, const void* previous)
{
    const auto& list = root.m_namedVariants;
    int pos = 0;
    while (previous && pos < list.m_iElementCount &&
           list.m_data[pos++].m_pReferencedResource.m_pRetainedObject != previous) {}
    return pos;
}

// @fnv 0x00d48080
void* hkRootLevelContainer::findObjectByType(const char* type, const void* previous)
{
    for (int i = afterObject(*this, previous); i < m_namedVariants.m_iElementCount; ++i) {
        auto& entry = m_namedVariants.m_data[i];
        if (entry.className() && !hkString_strCmp(type, entry.className()))
            return entry.m_pReferencedResource.m_pRetainedObject;
    }
    return nullptr;
}

// @fnv 0x00d48150
void* hkRootLevelContainer::findObjectByName(const char* name, const void* previous)
{
    for (int i = afterObject(*this, previous); i < m_namedVariants.m_iElementCount; ++i) {
        auto& entry = m_namedVariants.m_data[i];
        const char* stored = entry.untag(entry.m_name);
        if (stored && !hkString_strCmp(name, stored))
            return entry.m_pReferencedResource.m_pRetainedObject;
    }
    return nullptr;
}
