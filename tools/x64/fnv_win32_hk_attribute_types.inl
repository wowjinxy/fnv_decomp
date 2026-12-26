#include "fnv_win32_hk_attribute.h"
namespace fnv_00cb0fe0 {
int CompareStringsCaseInsensitive(const char*, const char*);
}

// @fnv 0x00e5c490
int hkxAttributeGroup::findAttributeIndexByName(const char* name) const {
    for (int i = 0; i < m_attributes.m_iElementCount; ++i) {
        if (!fnv_00cb0fe0::CompareStringsCaseInsensitive(m_attributes.m_data[i].m_name.cString(), name))
            return i;
    }
    return -1;
}

// @fnv 0x00e5c540
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findAttributeObjectByName(
        const char* name, const hkClass* expected) const {
    const hkRefVariant found = findAttributeVariantByName(name);
    if (!found.m_pRetainedObject)
        return nullptr;
    if (expected && fnv_00cb0fe0::CompareStringsCaseInsensitive(
            expected->getName(), found.hkRefVariant_getClass()->getName()))
        return nullptr;
    return found.m_pRetainedObject;
}

extern hkClass hkxSparselyAnimatedBoolClass;
// @fnv 0x00e5c5b0
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findBool(const char* name) const {
    return findAttributeObjectByName(name, &hkxSparselyAnimatedBoolClass);
}
extern hkClass g_0126e5b8;
// @fnv 0x00e5c5d0
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findInt(const char* name) const {
    return findAttributeObjectByName(name, &g_0126e5b8);
}
extern hkClass hkxSparselyAnimatedEnumClass;
// @fnv 0x00e5c5f0
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findEnum(const char* name) const {
    return findAttributeObjectByName(name, &hkxSparselyAnimatedEnumClass);
}
extern hkClass hkxSparselyAnimatedStringClass;
// @fnv 0x00e5c610
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findString(const char* name) const {
    return findAttributeObjectByName(name, &hkxSparselyAnimatedStringClass);
}
extern hkClass hkxAnimatedFloatClass;
// @fnv 0x00e5c630
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findFloat(const char* name) const {
    return findAttributeObjectByName(name, &hkxAnimatedFloatClass);
}
extern hkClass hkxAnimatedVectorClass;
// @fnv 0x00e5c650
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findVector(const char* name) const {
    return findAttributeObjectByName(name, &hkxAnimatedVectorClass);
}
extern hkClass g_0126ea80;
// @fnv 0x00e5c670
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findQuaternion(const char* name) const {
    return findAttributeObjectByName(name, &g_0126ea80);
}
extern hkClass hkxAnimatedMatrixClass;
// @fnv 0x00e5c690
__declspec(noinline) hkReferencedObject* hkxAttributeGroup::findMatrix(const char* name) const {
    return findAttributeObjectByName(name, &hkxAnimatedMatrixClass);
}
