#include "fnv_win32_collision_tables.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_viewer_strings.inl"
#include "NiViewerStrings.h"

static_assert(sizeof(NiUnionBV) == 0x18);
static_assert(offsetof(NiUnionBV, m_kBoundingVolume) == 4);
static_assert(offsetof(NiUnionBV, m_uiWhichObjectIntersect) == 0x14);

using VolumeArray = NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>>;

// E9EDD0 allocates but does not initialize the two spare slots.
template<> VolumeArray::NiTArray(unsigned capacity, unsigned step)
    : m_usMaxSize(static_cast<unsigned short>(capacity)), m_usSize(0),
      m_usESize(0), m_usGrowBy(static_cast<unsigned short>(step))
{
    m_pBase = m_usMaxSize ? static_cast<NiBoundingVolume**>(
        _NiMalloc_00aa1070(m_usMaxSize * sizeof(*m_pBase))) : nullptr;
}

template<> NiTPrimitiveArray<NiBoundingVolume*>::NiTPrimitiveArray(unsigned capacity, unsigned step)
    : VolumeArray(capacity, step) {}

NiUnionBV::NiUnionBV() throw() : m_kBoundingVolume(2, 1), m_uiWhichObjectIntersect(0) {}

// A90180: resize storage, not the volume objects.
template<> void VolumeArray::SetSize(unsigned n)
{
    if (n == m_usMaxSize)
        return;
    if (n < m_usSize) {
        for (unsigned i = n; i < m_usSize; ++i)
            if (m_pBase[i]) {
                m_pBase[i] = nullptr;
                --m_usESize;
            }
        m_usSize = static_cast<unsigned short>(n);
    }
    auto** previous = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(n);
    m_pBase = n ? static_cast<NiBoundingVolume**>(
        _NiMalloc_00aa1070(m_usMaxSize * sizeof(*m_pBase))) : nullptr;
    for (unsigned i = 0; i < m_usSize; ++i)
        m_pBase[i] = previous[i];
    for (unsigned i = m_usSize; i < m_usMaxSize; ++i)
        m_pBase[i] = nullptr;
    _NiFree_00aa10f0(previous);
}

// BA3AA0 tracks occupied entries separately from the high-water mark.
template<> void VolumeArray::SetAt(unsigned i, NiBoundingVolume* const& item)
{
    if (i >= m_usSize) {
        m_usSize = static_cast<unsigned short>(i + 1);
        if (item)
            ++m_usESize;
    } else if (item && !m_pBase[i]) {
        ++m_usESize;
    } else if (!item && m_pBase[i]) {
        --m_usESize;
    }
    m_pBase[i] = item;
}

// A64330: fill a hole before growing.
template<> unsigned VolumeArray::AddFirstEmpty(NiBoundingVolume* const& item)
{
    if (!item)
        return ~0u;
    for (unsigned i = 0; i < m_usSize; ++i)
        if (!m_pBase[i]) {
            m_pBase[i] = item;
            ++m_usESize;
            return i;
        }
    const unsigned index = m_usSize;
    if (index >= m_usMaxSize)
        SetSize(index + m_usGrowBy);
    SetAt(index, item);
    return index;
}

// E9EFE0 / E9F020
NiBoundingVolume* __cdecl FnvCollision::LoadUnion(NiStream& stream)
{
    void* mem = FnvMemory::Allocate(sizeof(NiUnionBV));
    auto* volume = mem ? ::new (mem) NiUnionBV : nullptr;
    volume->LoadBinary(stream);
    return volume;
}

void NiUnionBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    for (unsigned i = 0; i < count; ++i) {
        auto* child = CreateFromStream(stream);
        if (!child)
            continue;
        unsigned j = 0;
        while (j < m_kBoundingVolume.m_usSize && m_kBoundingVolume.m_pBase[j] != child)
            ++j;
        if (j == m_kBoundingVolume.m_usSize)
            m_kBoundingVolume.AddFirstEmpty(child);
    }
}

// E9ED50
void NiUnionBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    const unsigned count = m_kBoundingVolume.m_usSize;
    FnvStartup::WriteStreamValue(stream, count);
    for (unsigned i = 0; i < m_kBoundingVolume.m_usSize; ++i)
        if (auto* child = m_kBoundingVolume.m_pBase[i])
            child->SaveBinary(stream);
}

// E9E930
void NiUnionBV::v5(NiBoundingVolume* model, void* world)
{
    const auto& src = static_cast<NiUnionBV*>(model)->m_kBoundingVolume;
    for (unsigned i = 0; i < m_kBoundingVolume.m_usSize; ++i)
        m_kBoundingVolume.m_pBase[i]->v5(src.m_pBase[i], world);
}

// E9E8C0 compares children in order via slot 10, not pointer identity.
int NiUnionBV::IsEqual(const NiBoundingVolume& other) const
{
    if (other.F3() != 4)
        return 0;
    const auto& a = static_cast<const NiUnionBV&>(other).m_kBoundingVolume;
    if (a.m_usSize != m_kBoundingVolume.m_usSize)
        return 0;
    for (unsigned i = 0; i < a.m_usSize; ++i)
        if (m_kBoundingVolume.m_pBase[i]->IsDifferent(a.m_pBase[i]))
            return 0;
    return 1;
}

bool NiUnionBV::IsDifferent(NiBoundingVolume* other)
{
    return !IsEqual(*other);
}

// E9F0B0
void NiUnionBV::AddViewerStrings(char* prefix, NiTPrimitiveArray<char*>* output)
{
    auto& strings = *reinterpret_cast<NiViewerStringsArray*>(output);
    AppendViewerString(strings, FormatViewerText(prefix, 12, "%s = UNION_BV"));
    for (unsigned i = 0; i < m_kBoundingVolume.m_usSize; ++i) {
        char* child = FormatViewerLine("", 13, "   child %i", int(i));
        m_kBoundingVolume.m_pBase[i]->AddViewerStrings(child, output);
    }
}
