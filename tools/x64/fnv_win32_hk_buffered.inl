#include "fnv_win32_hk_buffered.h"
#include "fnv_win32_hk_pack.h"
#include "hkClass.h"
#include "hkMemoryRouter.h"
#include "hkStatisticsCollector.h"
#include <cstring>

// @fnv 0x00d274c0
hkBufferedStreamWriter::hkBufferedStreamWriter(void* memory, int bytes, hkBool string)
    : m_destination(nullptr), m_buffer(static_cast<char*>(memory)), m_position(0),
      m_capacity(string ? bytes - 1 : bytes), m_owned(false)
{
    if (string)
        hkString_memSet(memory, 0, bytes);
}

// @fnv 0x00d27460
hkBufferedStreamWriter::hkBufferedStreamWriter(hkStreamWriter* destination, int bytes)
    : m_destination(destination), m_position(0), m_capacity(bytes), m_owned(true)
{
    if (destination)
        destination->addReference();
    m_buffer = static_cast<char*>(hkMemoryRouter::alignedAlloc(
        hkMemoryRouter::getInstance().heap(), bytes, 64));
}

// @fnv 0x00d27520
hkBufferedStreamWriter::~hkBufferedStreamWriter()
{
    flush();
    if (m_destination)
        m_destination->removeReference();
    if (m_owned)
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), m_buffer);
}

// @fnv 0x00d27570 (deallocation arm of the scalar deleting destructor)
void hkBufferedStreamWriter::operator delete(void* object) noexcept
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(object) + offsetof(hkReferencedObject, m_memSizeAndFlags),
                sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(object, bytes);
}

// @fnv 0x00d27560
const hkClass* hkBufferedStreamWriter::getClassType() const
{
    // FBEA70: parentless descriptor, no declared members.
    static char name[] = "hkBufferedStreamWriter";
    static hkClass descriptor{name, nullptr, sizeof(hkBufferedStreamWriter)};
    return &descriptor;
}

// @fnv 0x00d27420
void hkBufferedStreamWriter::calcContentStatistics(hkStatisticsCollector* collector, const hkClass*) const
{
    collector->AddMemoryChunk(1, "Buffer", m_buffer, m_capacity, 0);
    collector->addChildObject("stream", m_destination, nullptr);
}

// @fnv 0x00d27210
int hkBufferedStreamWriter::flushBuffer()
{
    if (!m_destination)
        return 0;
    const int pending = m_position;
    int sent = 0;
    while (sent < pending) {
        const int count = m_destination->write(m_buffer + sent, pending - sent);
        if (!count)
            return sent; // PC leaves the original position on a short drain.
        sent += count;
    }
    m_position = 0;
    return sent;
}

// @fnv 0x00d27260
int hkBufferedStreamWriter::write(const void* memory, int size)
{
    auto* bytes = static_cast<const char*>(memory);
    int remaining = size;
    while (remaining > m_capacity - m_position) {
        const int available = m_capacity - m_position;
        hkString_memCpy(m_buffer + m_position, bytes, available);
        bytes += available;
        remaining -= available;
        m_position += available;
        const int pending = m_position;
        if (flushBuffer() != pending)
            return size - remaining;
    }
    hkString_memCpy(m_buffer + m_position, bytes, remaining);
    m_position += remaining;
    return size;
}

// @fnv 0x00d272e0
void hkBufferedStreamWriter::flush()
{
    flushBuffer();
    if (m_destination)
        m_destination->flush();
}

// @fnv 0x00d27300
hkBool hkBufferedStreamWriter::isOk() const
{
    return m_destination ? m_destination->isOk() : hkBool(m_position != m_capacity);
}

// @fnv 0x00d27340
hkBool hkBufferedStreamWriter::seekTellSupported() const
{
    return m_destination ? m_destination->seekTellSupported() : hkBool(true);
}

// @fnv 0x00d27380
hkResult hkBufferedStreamWriter::seek(int offset, SeekWhence whence)
{
    if (m_destination) {
        flushBuffer();
        return m_destination->seek(offset, whence);
    }

    int target = -1;
    const unsigned position = m_position;
    switch (whence) {
    case STREAM_SET: target = offset; break;
    case STREAM_CUR: target = static_cast<int>(position + offset); break;
    case STREAM_END: target = static_cast<int>(position - offset); break;
    }
    if (target < 0) {
        m_position = 0;
        return HK_FAILURE;
    }
    if (target > m_capacity) {
        m_position = m_capacity;
        return HK_FAILURE;
    }
    m_position = target;
    return HK_SUCCESS;
}

// @fnv 0x00d273f0
int hkBufferedStreamWriter::tell() const
{
    if (!m_destination)
        return m_position;
    const int base = m_destination->tell();
    return base < 0 ? -1 : static_cast<int>(static_cast<unsigned>(base) + m_position);
}
