// Win32 reflection descriptors used by reference tracking and serialization.
// Keep the two dynamic initializers at their original positions in 1681.
#include "fnv_win32_hk_classes.h"
#include "hkClass.h"
#include "hkClassMember.h"
#include "hkClassEnum.h"
#include "hkReferencedObject.h"
#include <cstddef>

class hkClassEnumItem
{
  public:
    int value;
    const char* name;
};
static_assert(sizeof(hkClassEnumItem) == 8 && sizeof(hkClassEnum) == 20);
static_assert(sizeof(hkClass) == 0x30 && offsetof(hkClass, m_declaredMembers) == 0x18);
static_assert(offsetof(hkClass, m_numImplementedInterfaces) == 12);
static_assert(sizeof(hkClassMember) == 0x18 && offsetof(hkClassMember, m_flags) == 0x10);
static_assert(sizeof(hkBaseObject) == 4 && sizeof(hkReferencedObject) == 8);
static_assert(offsetof(hkReferencedObject, m_memSizeAndFlags) == 4);
static_assert(offsetof(hkReferencedObject, m_referenceCount) == 6);

namespace {
char referencedName[] = "hkReferencedObject";
char baseName[] = "hkBaseObject";
char sizeField[] = "memSizeAndFlags";
char countField[] = "referenceCount";

// 010CC488: real fields, but not part of serialized object state.
hkClassMember referenceFields[] = {
    {sizeField, nullptr, nullptr, hkClassMember::TYPE_UINT16, 0, 0,
     hkClassMember::SERIALIZE_IGNORED, offsetof(hkReferencedObject, m_memSizeAndFlags), nullptr},
    {countField, nullptr, nullptr, hkClassMember::TYPE_INT16, 0, 0,
     hkClassMember::SERIALIZE_IGNORED, offsetof(hkReferencedObject, m_referenceCount), nullptr}
};

// D472A0 writes the interface count, not the preceding unused argument.
__declspec(noinline) hkClass makeReferenceDescriptor() {
    hkClass type{};
    InitializeClass(&type, nullptr, referencedName, &g_012691c8, sizeof(hkReferencedObject),
                    nullptr, 0, nullptr, 0, referenceFields, 2, nullptr, nullptr, 0, 0);
    return type;
}

__declspec(noinline) hkClass makeBaseDescriptor() {
    hkClass type{};
    InitializeClass(&type, nullptr, baseName, nullptr, sizeof(hkBaseObject),
                    nullptr, 1, nullptr, 0, nullptr, 0, nullptr, nullptr, 0, 0);
    return type;
}

__declspec(noinline) hkClass makePlainDescriptor(char* name, hkClass* parent, int size, int interfaces,
                                                hkClassMember* fields, int count, unsigned flags, int version,
                                                hkClassEnum* declared = nullptr, int enumCount = 0,
                                                int* defaults = nullptr) {
    hkClass type{};
    InitializeClass(&type, nullptr, name, parent, size, nullptr, interfaces,
                    declared, enumCount, fields, count, defaults, nullptr, flags, version);
    return type;
}

hkClass makeSimpleDescriptor(char* name, hkClass* parent, int size, int interfaces, int version) {
    return makePlainDescriptor(name, parent, size, interfaces, nullptr, 0, 0, version);
}
}
