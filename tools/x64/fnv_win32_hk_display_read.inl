#include "hkDisplaySerializeIStream.h"
#include "hkGeometry.h"
#include "fnv_win32_hk_byte_array.inl"

static_assert(sizeof(hkGeometry) == 24 && offsetof(hkGeometry, m_triangles) == 12);
static_assert(sizeof(hkVector4) == 16 && sizeof(hkGeometry::Triangle) == 16);
static_assert(offsetof(hkGeometry::Triangle, m_material) == 12);

__forceinline hkGeometry::hkGeometry() {}

// @fnv 0x00cce530
hkGeometry::~hkGeometry() = default;

// @fnv 0x00ddabe0
hkDisplaySerializeIStream::hkDisplaySerializeIStream(hkStreamReader* reader)
    : hkIArchive(reader, false) {}

// @fnv 0x00ddac60
void hkDisplaySerializeIStream::readQuadVector4(hkVector4& v)
{
    hkIArchive_readArrayGeneric(&v, 4, 3);
    v.w = 0.0f;
}

// @fnv 0x00ddac00
static void readTriangle(hkIArchive& stream, hkGeometry::Triangle& t)
{
    // Three scalar transfers. The fourth word is not part of this format.
    t.m_a = stream.readValue<int>();
    t.m_b = stream.readValue<int>();
    t.m_c = stream.readValue<int>();
}

template<class T>
static T& appendRecord(hkArray<T>& a)
{
    a.reserve(a.m_iElementCount + 1);
    return a.m_data[a.m_iElementCount++];
}

// @fnv 0x00ddacd0
void hkDisplaySerializeIStream::readGeometry(hkGeometry* g)
{
    const int vertices = readValue<int>();
    for (int i = 0; i < vertices; ++i)
        readQuadVector4(appendRecord(g->m_vertices));
    const int triangles = readValue<int>();
    for (int i = 0; i < triangles; ++i)
        readTriangle(*this, appendRecord(g->m_triangles));
}
