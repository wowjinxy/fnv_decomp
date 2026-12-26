#include "fnv_win32_hk_memory_reader.h"
#include "hkIArchive.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include <cstring>

// @fnv 0x00dd91a0
// Initial reference belongs to the archive. Only the bytes are borrowed.
hkIArchive::hkIArchive(const void* data, int size, bool swap)
    : m_swapByteOrder(swap)
{
    m_streamReader = new hkMemoryStreamReader(data, size, hkMemoryStreamReader::Borrow);
}

// @fnv 0x00e05b40
hkMemoryStreamReader::hkMemoryStreamReader(const void* data, int size, MemoryType mode)
    : m_position(0), m_size(size), m_mark(-1), m_mode(mode)
{
    if (mode == Copy) {
        auto* copy = hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstancePtr()->heap(), size);
        m_data = static_cast<unsigned char*>(copy);
        if (size)
            std::memmove(copy, data, size);
    } else {
        m_data = static_cast<const unsigned char*>(data);
    }
}

// @fnv 0x00e05bb0
hkMemoryStreamReader::~hkMemoryStreamReader()
{
    if (m_mode == Copy || m_mode == TakeOwnership)
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstancePtr()->heap(), const_cast<unsigned char*>(m_data));
}

// @fnv 0x00e05bf0
void hkMemoryStreamReader::operator delete(void* storage)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstancePtr()->heap().blockFree(storage, bytes);
}

// @fnv 0x00e059a0
hkBool hkMemoryStreamReader::isOk() const
{
    return static_cast<unsigned>(m_position) != static_cast<unsigned>(m_size) + 1u;
}

// @fnv 0x00e059c0
hkBool hkMemoryStreamReader::markSupported() const { return m_size != 0; }

// @fnv 0x00e059d0
hkResult hkMemoryStreamReader::setMark(int)
{
    m_mark = m_position;
    return HK_SUCCESS;
}

// @fnv 0x00e059e0
hkResult hkMemoryStreamReader::rewindToMark()
{
    if (m_mark < 0)
        return HK_FAILURE;
    m_position = m_mark;
    return HK_SUCCESS;
}

// @fnv 0x00e05a00
hkBool hkMemoryStreamReader::seekTellSupported() const { return true; }

// @fnv 0x00e05a10
hkResult hkMemoryStreamReader::seek(int offset, int whence)
{
    int pos = -1;
    switch (whence) {
    case 0: pos = offset; break;
    case 1: pos = static_cast<int>(static_cast<unsigned>(m_position) + offset); break;
    case 2: pos = static_cast<int>(static_cast<unsigned>(m_size) - offset); break;
    }
    m_position = pos < 0 ? 0 : (pos > m_size ? m_size : pos);
    return m_position == pos ? HK_SUCCESS : HK_FAILURE;
}

// @fnv 0x00e05a70
int hkMemoryStreamReader::tell() const { return m_position; }

// @fnv 0x00e05a80
int hkMemoryStreamReader::read(void* dst, int bytes)
{
    if (!isOk())
        return 0;
    const int remaining = m_size - m_position;
    const int count = bytes < remaining ? bytes : remaining;
    // CB1260 -> EC44D0 copies backward for overlapping destinations.
    if (count)
        std::memmove(dst, m_data + m_position, count);
    m_position += count;
    if (!count && bytes)
        m_position = static_cast<int>(static_cast<unsigned>(m_size) + 1u);
    return count;
}

// @fnv 0x00e05af0
int hkMemoryStreamReader::skip(int bytes)
{
    if (!isOk())
        return 0;
    const int remaining = m_size - m_position;
    const int count = bytes < remaining ? bytes : remaining;
    m_position += count;
    if (!count && bytes)
        m_position = static_cast<int>(static_cast<unsigned>(m_size) + 1u);
    return count;
}
