#pragma once
#include <stddef.h>

// Shared hkStringBuf view for the environment, dispatcher and D62190.
// The stored length includes the terminating zero.
struct InlineStorageString
{
    char* m_data;
    int m_iElementCount;
    int m_iCapacityState;
    char m_kStorage[128];

    InlineStorageString();
    InlineStorageString(const char*, const char* = nullptr, const char* = nullptr,
                        const char* = nullptr, const char* = nullptr, const char* = nullptr);
    InlineStorageString(const InlineStorageString&);
    ~InlineStorageString();
    InlineStorageString& operator=(const InlineStorageString&);
    InlineStorageString& operator=(const char*);
    InlineStorageString& operator+=(const char*);

    int getCapacity() const { return m_iCapacityState & 0x3fffffff; }
    int getLength() const { return m_iElementCount - 1; }
    const char* cString() const { return m_data; }
    void setLength(int length);
    void hkStringBuf_clear() throw();
    int FindSubstring(const char* s, int startIndex, int endIndex) const throw();
    void hkStringBuf_append(const char* s, int len) throw();
    int hkStringBuf_replace(const char* from, const char* to, int rtype);
};
static_assert(sizeof(InlineStorageString) == 0x8c);
static_assert(offsetof(InlineStorageString, m_iElementCount) == 4);
static_assert(offsetof(InlineStorageString, m_iCapacityState) == 8);
static_assert(offsetof(InlineStorageString, m_kStorage) == 12);
