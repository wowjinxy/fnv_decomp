#include "hkStatisticsCollector.h"
#include "hkVtableClassRegistry.h"
#include "hkMemoryRouter.h"
#include "fnv_win32_hk_classes.h"
#include "fnv_win32_hk_stat_size.h"
#include <cstring>

// @fnv 0x00d06f50
hkStatisticsCollector::hkStatisticsCollector(const hkVtableClassRegistry* registry)
    : m_vtblRegistry(registry), m_includeUnmanagedArrayMemory(0) {}

// @fnv 0x00d06f70
hkStatisticsCollector::~hkStatisticsCollector() {
    m_clientData = 0;
}

// D07070 and DDFB40: the compiler runs the appropriate destructor first.
// Deallocation uses the original unsigned field, not the reporting mask.
void hkStatisticsCollector::operator delete(void* p) noexcept {
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(p) + 4, sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(p, bytes);
}

// @fnv 0x00d06d50
const hkClass* hkStatisticsCollector::findClass(const hkReferencedObject* obj) const {
    if (!obj)
        return nullptr;
    if (auto* type = obj->getClassType())
        return type;
    return m_vtblRegistry ? m_vtblRegistry->GetClassFromVirtualInstance(obj) : nullptr;
}

// @fnv 0x00d06d90
int hkStatisticsCollector::referencedSize(const hkReferencedObject* obj) const {
    const int bytes = obj->m_memSizeAndFlags & 0x7fff;
    if (bytes || !m_includeUnmanagedArrayMemory)
        return bytes;
    // Size fallback uses registry +10 directly, not the object's class slot.
    auto* type = m_vtblRegistry->GetClassFromVirtualInstance(obj);
    return type ? GetObjectSize(type) : 0;
}

// @fnv 0x00d06dd0
void hkStatisticsCollector::addReferencedObjectMemory(const hkReferencedObject* obj, int flags) {
    if (!(flags & 1)) {
        int bytes = referencedSize(obj);
        AddMemoryChunk(0, nullptr, obj, bytes, hkMemoryRouter::getInstance().heap().getAllocatedSize(obj, bytes));
    }
}

// @fnv 0x00d06e10
void hkStatisticsCollector::addObjectMemory(const hkClass* type, const void* obj, int flags) {
    if (!(flags & 1)) {
        int bytes = GetObjectSize(type);
        AddMemoryChunk(0, nullptr, obj, bytes, hkMemoryRouter::getInstance().heap().getAllocatedSize(obj, bytes));
    }
}

// @fnv 0x00d06fb0
void hkStatisticsCollector::addNormalChunk(const char* name, const void* p, int bytes, int allocated) {
    if (bytes > 0 && !allocated)
        allocated = hkStatisticsCollector_getAllocatedSize(p, bytes);
    AddMemoryChunk(1, name, p, bytes, allocated);
}
