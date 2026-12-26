#pragma once
#include "hkStreamReader.h"

// PC vtable 010EA540, including the three hkReferencedObject slots.
class hkMemoryStreamReader : public hkStreamReader
{
public:
    enum MemoryType : int { Copy = 0, TakeOwnership = 1, Borrow = 2 };
    hkMemoryStreamReader(const void* data, int size, MemoryType mode);
    ~hkMemoryStreamReader() override;
    static void operator delete(void* storage);

    hkBool isOk() const override;
    int read(void* dst, int bytes) override;
    int skip(int bytes) override;
    hkBool markSupported() const override;
    hkResult setMark(int limit) override;
    hkResult rewindToMark() override;
    hkBool seekTellSupported() const override;
    hkResult seek(int offset, int whence) override;
    int tell() const override;

    const unsigned char* m_data;
    int m_position;
    int m_size;
    int m_mark;
    MemoryType m_mode;
};

static_assert(sizeof(hkMemoryStreamReader) == 0x1c);
static_assert(offsetof(hkMemoryStreamReader, m_data) == 8);
static_assert(offsetof(hkMemoryStreamReader, m_position) == 12);
static_assert(offsetof(hkMemoryStreamReader, m_size) == 16);
static_assert(offsetof(hkMemoryStreamReader, m_mark) == 20);
static_assert(offsetof(hkMemoryStreamReader, m_mode) == 24);
