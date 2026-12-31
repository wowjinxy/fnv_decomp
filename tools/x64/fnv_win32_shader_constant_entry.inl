#include "fnv_native_allocator.h"
#include "fnv_native_nistream.h"
#include "MemoryManager.h"
#include <cstring>
#include <new>

static_assert(sizeof(NiGlobalConstantEntry) == 0x18);
static_assert(offsetof(NiGlobalConstantEntry, m_kKey) == 8);
static_assert(offsetof(NiGlobalConstantEntry, m_eType) == 0x0c);
static_assert(offsetof(NiGlobalConstantEntry, m_uiDataSize) == 0x10);
static_assert(offsetof(NiGlobalConstantEntry, m_pvDataSource) == 0x14);

// @fnv 0x00aa00d0
NiGlobalConstantEntry::NiGlobalConstantEntry(const char* key, unsigned type, unsigned bytes,
                                             const void* data) throw()
    : m_eType(0), m_uiDataSize(0), m_pvDataSource(nullptr)
{
    // AA010C allocates a separate fixed string. The PC keeps its reference
    // after copying into the entry; neither the map nor AA0190 releases it.
    auto* pinned = ::new (MemoryManager::Instance().Allocate(sizeof(NiFixedString))) NiFixedString(key);
    FnvNif::AssignFixedString(m_kKey, *pinned);
    m_eType = type;
    ResizeAndCopy(bytes, data);
}

// @fnv 0x00aa1010
void NiGlobalConstantEntry::ResizeAndCopy(unsigned bytes, const void* data)
{
    if (m_uiDataSize < bytes) {
        _NiFree_00aa10f0(m_pvDataSource);
        m_pvDataSource = nullptr;
        m_uiDataSize = bytes;
    }
    if (!m_pvDataSource)
        m_pvDataSource = _NiMalloc_00aa1070(m_uiDataSize);
    if (data)
        std::memmove(m_pvDataSource, data, bytes);
}

// @fnv 0x00aa0190 (scalar deleting destructor)
// The member and base destructors release the key and object count, in order.
NiGlobalConstantEntry::~NiGlobalConstantEntry()
{
    _NiFree_00aa10f0(m_pvDataSource);
}

void FnvReleaseShaderConstantHandle(const char* handle)
{
    NiFixedString key(handle, 0);
    NiGlobalStringTable::IncRefCount(key.m_kHandle);
    NiShaderFactory_ReleaseGlobalShaderConstant(key);
}
