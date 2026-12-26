#include "fnv_win32_hk_offset_writer.h"

// @fnv 0x00e02ef0
hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter() : m_offset(0), m_eofOffset(0) {}

// @fnv 0x00e02e70
int hkOffsetOnlyStreamWriter::write(const void*, int bytes) {
    m_offset = static_cast<int>(static_cast<unsigned>(m_offset) + bytes);
    if (m_offset > m_eofOffset)
        m_eofOffset = m_offset;
    return bytes;
}

// @fnv 0x00e02e90
hkResult hkOffsetOnlyStreamWriter::seek(int offset, SeekWhence whence) {
    switch (whence) {
    case STREAM_SET: m_offset = offset; break;
    case STREAM_CUR: m_offset = static_cast<int>(static_cast<unsigned>(m_offset) + offset); break;
    case STREAM_END: m_offset = static_cast<int>(static_cast<unsigned>(m_eofOffset) - offset); break;
    }
    if (m_offset > m_eofOffset)
        m_eofOffset = m_offset;
    return HK_SUCCESS;
}

// @fnv 0x00e02ee0
int hkOffsetOnlyStreamWriter::tell() const { return m_offset; }

// @fnv 0x00e02f10
hkBool hkOffsetOnlyStreamWriter::isOk() const { return true; }

// @fnv 0x00e02f20
hkBool hkOffsetOnlyStreamWriter::seekTellSupported() const { return true; }
