// The PC owner has one game-heap array. Each entry has six separately
// allocated Gamebryo buffers; the renderer, not the entry, owns +28.
#include "NiSkinPartition.h"
#include "NiRenderer.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "MemoryManagerGlobals.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"
#include <climits>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <new>

static_assert(sizeof(NiSkinPartition) == 0x10 && offsetof(NiSkinPartition, m_uiPartitionCount) == 8);
static_assert(offsetof(NiSkinPartition, m_pPartitions) == 0xc);
static_assert(sizeof(NiSkinPartition::Partition) == 0x2c);
static_assert(offsetof(NiSkinPartition::Partition, m_usVertices) == 0x1c);
static_assert(offsetof(NiSkinPartition::Partition, m_usBonesPerVertex) == 0x24);
static_assert(offsetof(NiSkinPartition::Partition, m_pkBuffData) == 0x28);

const NiRTTI NiSkinPartition::ms_RTTI("NiSkinPartition", &NiObject::ms_RTTI); // FB5E40
const NiRTTI* NiSkinPartition::GetRTTI() const { return &ms_RTTI; } // A820D0
NiObject* __cdecl NiSkinPartition_CreateObject() { return new NiSkinPartition; } // A81FB0

// A824D0: slot 64 consumes renderer state while all records are alive.
NiSkinPartition::~NiSkinPartition()
{
    if (auto* renderer = NiRenderer::ms_pRenderer)
        renderer->PurgeSkinPartitionRendererData(this);
    delete[] m_pPartitions;
}

void* NiSkinPartition::Partition::operator new[](size_t bytes)
{
    if (auto* p = g_memoryManager.Game_DoHeapAlloc(bytes))
        return p;
    throw std::bad_alloc();
}
void NiSkinPartition::Partition::operator delete[](void* p) noexcept
{
    g_memoryManager.Deallocate(p);
}

// A81BA0 leaves the other counts to the loader.
NiSkinPartition::Partition::Partition()
    : m_pusBones(nullptr), m_pfWeights(nullptr), m_pusVertexMap(nullptr),
      m_pucBonePalette(nullptr), m_pusTriList(nullptr), m_pusStripLengths(nullptr),
      m_usStrips(0), m_pkBuffData(nullptr) {}

// A81BD0
NiSkinPartition::Partition::~Partition()
{
    _NiFree_00aa10f0(m_pusBones);
    _NiFree_00aa10f0(m_pfWeights);
    _NiFree_00aa10f0(m_pusVertexMap);
    _NiFree_00aa10f0(m_pucBonePalette);
    _NiFree_00aa10f0(m_pusTriList);
    _NiFree_00aa10f0(m_pusStripLengths);
}

namespace {
template<class T>
unsigned PartitionBytes(unsigned n)
{
    if (n > UINT_MAX / sizeof(T))
        throw std::bad_array_new_length();
    return n * sizeof(T);
}

template<class T>
void ReadPartitionArray(NiStream& stream, T*& field, unsigned count)
{
    const auto bytes = PartitionBytes<T>(count);
    field = static_cast<T*>(_NiMalloc_00aa1070(bytes));
    if (bytes && !field)
        throw std::bad_alloc();
    FnvStartup::ReadStreamBytes(stream, field, bytes, sizeof(T));
}

template<class T>
void WritePartitionArray(NiStream& stream, const T* field, unsigned count)
{
    FnvStartup::WriteStreamBytes(stream, field, PartitionBytes<T>(count), sizeof(T));
}
} // namespace

// A82D90. Only the palette has a presence byte in older files.
void NiSkinPartition::Partition::LoadBinary(NiStream& stream)
{
    using FnvStartup::ReadStreamValue;
    ReadStreamValue(stream, m_usVertices);
    ReadStreamValue(stream, m_usTriangles);
    ReadStreamValue(stream, m_usBones);
    ReadStreamValue(stream, m_usStrips);
    ReadStreamValue(stream, m_usBonesPerVertex);
    ReadPartitionArray(stream, m_pusBones, m_usBones);
    auto present = [&]() {
        unsigned char flag;
        ReadStreamValue(stream, flag);
        return flag != 0;
    };
    const bool legacy = stream.m_uiNifFileVersion < 0x0a000112;
    if (legacy || present())
        ReadPartitionArray(stream, m_pusVertexMap, m_usVertices);
    const auto weights = unsigned(m_usVertices) * m_usBonesPerVertex;
    if (legacy || present())
        ReadPartitionArray(stream, m_pfWeights, weights);
    if (m_usStrips)
        ReadPartitionArray(stream, m_pusStripLengths, m_usStrips);
    const auto indices = m_usStrips ? GetStripLengthSum() : m_usTriangles * 3u;
    if (legacy || present())
        ReadPartitionArray(stream, m_pusTriList, indices);
    if (present())
        ReadPartitionArray(stream, m_pucBonePalette, weights);
}

// A83CE0 and A830D0: always write the current wire format.
void NiSkinPartition::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiPartitionCount);
    for (unsigned i = 0; i < m_uiPartitionCount; ++i)
        m_pPartitions[i].SaveBinary(stream);
}

void NiSkinPartition::Partition::SaveBinary(NiStream& stream)
{
    using FnvStartup::WriteStreamValue;
    WriteStreamValue(stream, m_usVertices);
    WriteStreamValue(stream, m_usTriangles);
    WriteStreamValue(stream, m_usBones);
    WriteStreamValue(stream, m_usStrips);
    WriteStreamValue(stream, m_usBonesPerVertex);
    WritePartitionArray(stream, m_pusBones, m_usBones);
    auto optional = [&](const auto* p, unsigned count) {
        WriteStreamValue(stream, p != nullptr);
        if (p)
            WritePartitionArray(stream, p, count);
    };
    const auto weights = unsigned(m_usVertices) * m_usBonesPerVertex;
    optional(m_pusVertexMap, m_usVertices);
    optional(m_pfWeights, weights);
    if (m_usStrips)
        WritePartitionArray(stream, m_pusStripLengths, m_usStrips);
    optional(m_pusTriList, m_usStrips ? GetStripLengthSum() : m_usTriangles * 3u);
    optional(m_pucBonePalette, weights);
}

// A81FF0 / A81C90. PC equality assumes populated maps, weights and indices
// for nonzero counts; only the bone palette has an explicit presence test.
bool NiSkinPartition::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiSkinPartition*>(object);
    if (m_uiPartitionCount != other->m_uiPartitionCount)
        return false;
    for (unsigned i = 0; i < m_uiPartitionCount; ++i)
        if (!m_pPartitions[i].IsEqual(other->m_pPartitions[i]))
            return false;
    return true;
}

bool NiSkinPartition::Partition::IsEqual(const Partition& rhs) const
{
    if (m_usVertices != rhs.m_usVertices || m_usTriangles != rhs.m_usTriangles ||
        m_usBones != rhs.m_usBones || m_usStrips != rhs.m_usStrips ||
        m_usBonesPerVertex != rhs.m_usBonesPerVertex)
        return false;
    auto same = [](const auto* a, const auto* b, unsigned n) {
        return !n || !std::memcmp(a, b, n * sizeof(*a));
    };
    const auto weights = unsigned(m_usVertices) * m_usBonesPerVertex;
    if (!same(m_pusBones, rhs.m_pusBones, m_usBones) ||
        !same(m_pusVertexMap, rhs.m_pusVertexMap, m_usVertices) ||
        !same(m_pfWeights, rhs.m_pfWeights, weights) ||
        !same(m_pusStripLengths, rhs.m_pusStripLengths, m_usStrips) ||
        !same(m_pusTriList, rhs.m_pusTriList, m_usStrips ? GetStripLengthSum() : m_usTriangles * 3u))
        return false;
    if (bool(m_pucBonePalette) != bool(rhs.m_pucBonePalette))
        return false;
    return !m_pucBonePalette || same(m_pucBonePalette, rhs.m_pucBonePalette, weights);
}

// A846E0 formats each row as a title too.
void NiSkinPartition::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    for (unsigned i = 0; i < m_uiPartitionCount; ++i) {
        char text[32];
        std::snprintf(text, sizeof(text), "Partition %d = %d bones", int(i), m_pPartitions[i].m_usBones);
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(text));
    }
}
