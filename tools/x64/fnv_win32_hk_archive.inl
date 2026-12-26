#include "hkIArchive.h"
#include "fnv_native_havok_base.h"
#include "hkFileSystem.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include <cstring>

// @fnv 0x00dd9130
hkIArchive::hkIArchive(hkStreamReader* reader, bool swap)
    : m_streamReader(reader), m_swapByteOrder(swap)
{
    reader->addReference();
}

// @fnv 0x00dd9160
hkIArchive::hkIArchive(const char* path, bool swap) : m_swapByteOrder(swap)
{
    m_streamReader = DAT_01268364->OpenReader(path);
}

// @fnv 0x00dd9110
void hkIArchive::setStreamReader(hkStreamReader* reader)
{
    reader->addReference();
    m_streamReader->removeReference();
    m_streamReader = reader;
}

// @fnv 0x00dd91f0
hkIArchive::~hkIArchive()
{
    if (m_streamReader)
        m_streamReader->removeReference();
}

// @fnv 0x00dd9210
void hkIArchive::operator delete(void* storage)
{
    // The deleting destructor passes the entire unsigned word, not getAllocatedSize().
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstancePtr()->heap().blockFree(storage, bytes);
}

// @fnv 0x00dd90d0
int hkIArchive::read(void* dst, int bytes) { return m_streamReader->read(dst, bytes); }

// @fnv 0x00dd90e0
hkBool hkIArchive::isOk() const { return m_streamReader->isOk(); }

// @fnv 0x00dd9100
hkStreamReader* hkIArchive::getStreamReader() const { return m_streamReader; }
