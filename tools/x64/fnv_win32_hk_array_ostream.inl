#include "hkArrayStreamWriter.h"

extern hkClass g_01268ad8;

// @fnv 0x00cc0630: adopt the writer's first reference; borrow the array.
hkOstream::hkOstream(hkArray<char>& buffer)
    : m_writer(new hkArrayStreamWriter(&buffer, 1))
{
}

// @fnv 0x00cc06f0: append to an existing buffer, excluding its trailing zero.
hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char>* arr, int ownership)
    : m_arr(arr), m_offset(arr->getSize()), m_ownerShip(ownership)
{
    m_arr->reserve(m_offset + 1);
    m_arr->m_data[m_offset] = 0;
}

// @fnv 0x00cc0780
hkArrayStreamWriter::~hkArrayStreamWriter() throw()
{
    if (!m_ownerShip && m_arr)
    {
        m_arr->~hkArray();
        hkMemoryRouter::getInstance().heap().blockFree(m_arr, sizeof(*m_arr));
    }
}

// @fnv 0x00cc07f0: same stored-size deallocation as the enclosing stream.
void hkArrayStreamWriter::operator delete(void* object) noexcept
{
    hkOstream::operator delete(object);
}

// @fnv 0x00cc0770
const hkClass* hkArrayStreamWriter::getClassType() const { return &g_01268ad8; }

// @fnv 0x00e3b490
hkBool hkArrayStreamWriter::isOk() const { return true; }
hkBool hkArrayStreamWriter::seekTellSupported() const { return true; }

// @fnv 0x00cc0760
int hkArrayStreamWriter::tell() const { return m_offset; }
