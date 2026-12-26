#pragma once
#include "hkStreamWriter.h"
#include <cstddef>

// PC 010CE448. A writer may own its buffer independently of its own
// allocation: CC0500 allocates the object but borrows the byte range.
class hkBufferedStreamWriter final : public hkStreamWriter {
public:
    hkBufferedStreamWriter(void* memory, int bytes, hkBool string);
    hkBufferedStreamWriter(hkStreamWriter* destination, int bytes);
    ~hkBufferedStreamWriter() override;
    static void operator delete(void* object) noexcept;
    const hkClass* getClassType() const override;
    void calcContentStatistics(hkStatisticsCollector*, const hkClass*) const override;
    hkBool isOk() const override;
    int write(const void*, int) override;
    void flush() override;
    hkBool seekTellSupported() const override;
    hkResult seek(int offset, SeekWhence whence) override;
    int tell() const override;
    int flushBuffer();

    hkStreamWriter* m_destination;
    char* m_buffer;
    int m_position;
    int m_capacity;
    hkBool m_owned;
};

static_assert(sizeof(hkBufferedStreamWriter) == 28);
static_assert(offsetof(hkBufferedStreamWriter, m_destination) == 8);
static_assert(offsetof(hkBufferedStreamWriter, m_buffer) == 12);
static_assert(offsetof(hkBufferedStreamWriter, m_position) == 16);
static_assert(offsetof(hkBufferedStreamWriter, m_capacity) == 20);
static_assert(offsetof(hkBufferedStreamWriter, m_owned) == 24);
