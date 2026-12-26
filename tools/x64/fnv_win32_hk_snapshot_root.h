#pragma once
#include "hkClass.h"
#include "hkRootLevelContainer.h"
#include "hkStringPtr.h"
#include "hkRefVariant.h"

extern hkClass hkpPhysicsDataClass;
class hkRootLevelContainerNamedVariant {
public:
    hkStringPtr m_name;
    hkStringPtr m_pClassName;
    hkRefVariant m_pReferencedResource;

    void set(const char* name, const void* object, const hkClass* info)
    {
        m_name = name;
        m_pReferencedResource.FUN_00d47770(object, info);
        m_pClassName = m_pReferencedResource.hkRefVariant_getClass()
            ? m_pReferencedResource.hkRefVariant_getClass()->getName() : nullptr;
    }
    const char* className() const
    {
        return m_pReferencedResource.hkRefVariant_getClass()
            ? m_pReferencedResource.hkRefVariant_getClass()->getName() : untag(m_pClassName);
    }
    static const char* untag(const hkStringPtr& name)
    {
        return reinterpret_cast<const char*>(reinterpret_cast<unsigned>(name.m_stringAndFlag) & ~1u);
    }
};
static_assert(sizeof(hkRootLevelContainerNamedVariant) == 12);
static_assert(offsetof(hkRootLevelContainerNamedVariant, m_pReferencedResource) == 8);
