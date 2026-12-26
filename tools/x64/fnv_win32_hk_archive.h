#pragma once
#include "hkStreamReader.h"

class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(hkStreamReader* reader, bool swap);
    hkIArchive(const char* path, bool swap);
    hkIArchive(const void* data, int size, bool swap);
    ~hkIArchive() override;
    static void operator delete(void* storage);

    void setStreamReader(hkStreamReader* reader);
    hkStreamReader* getStreamReader() const;
    int read(void* dst, int bytes);
    hkBool isOk() const;
    void hkIArchive_readArrayGeneric(void* dst, int width, int count);

    template<class T> T readValue()
    {
        T value;
        hkIArchive_readArrayGeneric(&value, sizeof(T), 1);
        return value;
    }

    hkStreamReader* m_streamReader;
    bool m_swapByteOrder;
};

static_assert(sizeof(hkIArchive) == 0x10);
static_assert(offsetof(hkIArchive, m_streamReader) == 8);
static_assert(offsetof(hkIArchive, m_swapByteOrder) == 12);
