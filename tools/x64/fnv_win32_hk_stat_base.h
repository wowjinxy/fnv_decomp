#pragma once
#include "hkReferencedObject.h"

class hkVtableClassRegistry;
template<class T, class Allocator> class hkArray;

// 010CCE98: destructor and two inherited operations, then five pure slots.
class hkStatisticsCollector : public hkReferencedObject {
public:
    explicit hkStatisticsCollector(const hkVtableClassRegistry*);
    ~hkStatisticsCollector() override;
    static void operator delete(void* p) noexcept;

    virtual void addReferencedObject(const char*, const void*, int flags) = 0;
    virtual void addObject(const hkClass*, const char*, const void*, int flags) = 0;
    virtual void AddMemoryChunk(int, const char*, const void*, int used, int allocated) = 0;
    virtual void beginObject(const char*) = 0;
    virtual void endObject() = 0;

    void addNormalChunk(const char*, const void*, int size, int allocated);
    void addReferencedObjectMemory(const hkReferencedObject*, int flags);
    void addObjectMemory(const hkClass*, const void*, int flags);
    const hkClass* findClass(const hkReferencedObject*) const;
    int referencedSize(const hkReferencedObject*) const;
    template<class T, class Allocator> void addArray(const char*, const hkArray<T, Allocator>&);

    int m_clientData;
    const hkVtableClassRegistry* m_vtblRegistry;
    unsigned char m_includeUnmanagedArrayMemory;
};
static_assert(sizeof(hkStatisticsCollector) == 0x14 &&
              offsetof(hkStatisticsCollector, m_clientData) == 8 &&
              offsetof(hkStatisticsCollector, m_vtblRegistry) == 12 &&
              offsetof(hkStatisticsCollector, m_includeUnmanagedArrayMemory) == 16);
