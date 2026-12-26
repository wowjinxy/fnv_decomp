#pragma once
#include "hkStreamWriter.h"

// 010EA388. No backing buffer: only a signed cursor and high-water mark.
class hkOffsetOnlyStreamWriter : public hkStreamWriter {
public:
    hkOffsetOnlyStreamWriter();
    hkBool isOk() const override;
    int write(const void*, int bytes) override;
    hkBool seekTellSupported() const override;
    hkResult seek(int offset, SeekWhence whence) override;
    int tell() const override;
    int m_offset;
    int m_eofOffset;
};
static_assert(sizeof(hkOffsetOnlyStreamWriter) == 16);
static_assert(offsetof(hkOffsetOnlyStreamWriter, m_offset) == 8);
static_assert(offsetof(hkOffsetOnlyStreamWriter, m_eofOffset) == 12);
