#pragma once
#include "hkStreamReader.h"

class hkIstream : public hkReferencedObject
{
public:
    explicit hkIstream(hkStreamReader* reader);
    explicit hkIstream(const char* path);
    hkIstream(const void* data, int size);
    ~hkIstream() override;
    static void operator delete(void* storage);
    hkBool isOk() const;
    hkStreamReader* m_reader;
};

static_assert(sizeof(hkIstream) == 12 && offsetof(hkIstream, m_reader) == 8);
