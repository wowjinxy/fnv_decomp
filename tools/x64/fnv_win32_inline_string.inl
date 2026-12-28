// Win32 string buffer operations, emitted once in the dispatcher unit.
#include <string.h>

// CBBD80. setLength obtains the router even when inline capacity suffices.
InlineStorageString::InlineStorageString()
    : m_data(m_kStorage), m_iElementCount(0), m_iCapacityState(0x80000080u)
{
    setLength(0);
    m_data[0] = 0;
}

InlineStorageString::~InlineStorageString()
{
    hkMemoryAllocator& allocator = hkMemoryRouter::getInstance().temp();
    m_iElementCount = 0;
    if ((m_iCapacityState & 0x80000000u) == 0)
        allocator.bufFree(m_data, getCapacity());
    m_data = nullptr;
    m_iCapacityState = 0x80000000u;
}

void InlineStorageString::setLength(int length)
{
    hkMemoryAllocator& allocator = hkMemoryRouter::getInstance().temp();
    int count = length + 1;
    int capacity = getCapacity();
    if (capacity < count)
        hkArrayUtil::_reserve(allocator, this, count < 2 * capacity ? 2 * capacity : count, 1);
    m_iElementCount = count;
    m_data[length] = 0;
}

// D61B80 and D619D0 use exact-size allocation, not geometric growth.
InlineStorageString::InlineStorageString(const InlineStorageString& other)
    : m_data(m_kStorage), m_iElementCount(0), m_iCapacityState(0x80000080u)
{
    *this = other;
}

InlineStorageString& InlineStorageString::operator=(const InlineStorageString& other)
{
    hkMemoryAllocator& allocator = hkMemoryRouter::getInstance().temp();
    if (getCapacity() < other.m_iElementCount)
    {
        if ((m_iCapacityState & 0x80000000u) == 0)
            allocator.bufFree(m_data, getCapacity());
        int size = other.m_iElementCount;
        m_data = static_cast<char*>(allocator.bufAlloc(size));
        m_iCapacityState = size;
    }
    m_iElementCount = other.m_iElementCount;
    for (int i = 0; i < m_iElementCount; ++i)
        m_data[i] = other.m_data[i];
    return *this;
}

// D623D0 -> D61E30. Stop at the first null, grow only once for the join.
InlineStorageString::InlineStorageString(const char* a, const char* b, const char* c,
                                         const char* d, const char* e, const char* f)
    : m_data(m_kStorage), m_iElementCount(1), m_iCapacityState(0x80000080u)
{
    m_data[0] = 0;
    const char* pieces[] = {a, b, c, d, e, f, nullptr};
    int lengths[6], total = 0;
    for (int i = 0; pieces[i]; ++i)
    {
        lengths[i] = static_cast<int>(strlen(pieces[i]));
        total += lengths[i];
    }
    setLength(total);
    char* dest = m_data;
    for (int i = 0; pieces[i]; ++i)
    {
        memcpy(dest, pieces[i], lengths[i]);
        dest += lengths[i];
    }
}

// D61C10
InlineStorageString& InlineStorageString::operator=(const char* s)
{
    const int length = s ? static_cast<int>(strlen(s)) : 0;
    setLength(length);
    if (s)
        memcpy(m_data, s, length);
    return *this;
}

// D61DF0 -> D62630 -> D625A0, inserting before the old terminator.
InlineStorageString& InlineStorageString::operator+=(const char* s)
{
    int length = static_cast<int>(strlen(s));
    int start = getLength();
    hkMemoryAllocator& allocator = hkMemoryRouter::getInstance().temp();
    int count = m_iElementCount + length;
    int capacity = getCapacity();
    if (capacity < count)
        hkArrayUtil::_reserve(allocator, this, count < 2 * capacity ? 2 * capacity : count, 1);
    m_data[start + length] = m_data[start];
    for (int i = 0; i < length; ++i)
        m_data[start + i] = s[i];
    m_iElementCount = count;
    return *this;
}

// D61CC0
void InlineStorageString::hkStringBuf_clear() throw()
{
    setLength(0);
}

// D61480 does not use the final bound.
int InlineStorageString::FindSubstring(const char* s, int start, int) const throw()
{
    const char* found = strstr(m_data + start, s);
    return found ? static_cast<int>(found - m_data) : -1;
}

// D62080
void InlineStorageString::hkStringBuf_append(const char* s, int length) throw()
{
    if (length < 0)
        length = static_cast<int>(strlen(s));
    int start = getLength();
    setLength(start + length);
    memcpy(m_data + start, s, length);
}
