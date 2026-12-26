#include "fnv_win32_hk_istream.h"
#include "fnv_win32_hk_memory_reader.h"
#include "fnv_native_havok_base.h"
#include "hkFileSystem.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include <cstring>

// @fnv 0x00dcc130
hkIstream::hkIstream(hkStreamReader* reader) : m_reader(reader)
{
    reader->addReference();
}

// @fnv 0x00dcc670
hkIstream::hkIstream(const char* path) : m_reader(DAT_01268364->OpenReader(path)) {}

// @fnv 0x00dcc6a0
hkIstream::hkIstream(const void* data, int size)
    : m_reader(new hkMemoryStreamReader(data, size, hkMemoryStreamReader::Borrow)) {}

// @fnv 0x00dcc160
hkIstream::~hkIstream()
{
    if (m_reader)
        m_reader->removeReference();
}

// @fnv 0x00dcca30
void hkIstream::operator delete(void* storage)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstancePtr()->heap().blockFree(storage, bytes);
}

// @fnv 0x00dcc180
hkBool hkIstream::isOk() const
{
    return m_reader ? m_reader->isOk() : hkBool(false);
}
