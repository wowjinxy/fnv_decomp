#include "NiAdditionalGeometryData.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_win32_agd_stream.h"
#include "fnv_native_stream_bytes.h"
#include <cstring>

static_assert(sizeof(NiAdditionalGeometryData) == 0x2c);
static_assert(offsetof(NiAdditionalGeometryData, m_usVertexCount) == 0x0c &&
              offsetof(NiAdditionalGeometryData, m_uiDataStreamCount) == 0x10 &&
              offsetof(NiAdditionalGeometryData, m_aDataStreamEntries) == 0x14 &&
              offsetof(NiAdditionalGeometryData, m_aDataBlocks) == 0x1c);

const NiRTTI NiAdditionalGeometryData::ms_RTTI("NiAdditionalGeometryData", &NiObject::ms_RTTI);
const NiRTTI* NiAdditionalGeometryData::GetRTTI() const { return &ms_RTTI; }
NiObject* __cdecl NiAdditionalGeometryData_CreateObject() { return new NiAdditionalGeometryData; }
bool NiAdditionalGeometryData::IsPacked() const { return false; }
NiAGDDataBlock* NiAdditionalGeometryData::CreateNiAGDDataBlock() { return new NiAGDDataBlock; }

NiAdditionalGeometryData::NiAdditionalGeometryData()
    : m_uiRevID(0), m_usVertexCount(0), m_uiDataStreamCount(0), m_aDataStreamEntries(nullptr),
      m_uiD3DStream(0), m_aDataBlocks(0, 1) {}

NiAdditionalGeometryData::~NiAdditionalGeometryData()
{
    for (unsigned i = 0; i < m_aDataBlocks.GetSize(); ++i)
        RemoveDataBlock(i, true);
    delete[] m_aDataStreamEntries;
}

// A72600 leaves the flag byte and the slot count alone.
bool NiAdditionalGeometryData::RemoveDataBlock(unsigned index, bool clear)
{
    if (index >= m_aDataBlocks.GetSize())
        return false;
    auto* found = m_aDataBlocks.GetAt(index);
    if (!found)
        return false;
    found->FreeBuffer(nullptr);
    delete found;
    m_aDataBlocks.SetAt(index, nullptr);
    if (clear)
        for (unsigned i = 0; i < m_uiDataStreamCount; ++i) {
            auto& entry = m_aDataStreamEntries[i];
            if (entry.block == index) {
                entry.type = entry.unitSize = entry.totalSize = 0;
                entry.stride = entry.block = entry.offset = 0;
            }
        }
    return true;
}

// A730E0 is used to grow the array. The original copies every old entry.
void NiAdditionalGeometryData::SetDataStreamCount(unsigned count)
{
    if (count < m_uiDataStreamCount)
        throw std::length_error("Geometry descriptor count cannot shrink here");
    auto* previous = m_aDataStreamEntries;
    m_aDataStreamEntries = new NiAGDDataStream[count];
    if (previous) {
        std::memcpy(m_aDataStreamEntries, previous, m_uiDataStreamCount * sizeof(*previous));
        delete[] previous;
    }
    m_uiDataStreamCount = count;
}

void NiAdditionalGeometryData::LoadBinary(NiStream& stream)
{
    using FnvStartup::ReadStreamValue;
    NiObject::LoadBinary(stream);
    ReadStreamValue(stream, m_usVertexCount);
    ReadStreamValue(stream, m_uiDataStreamCount);
    if (m_uiDataStreamCount) {
        m_aDataStreamEntries = new NiAGDDataStream[m_uiDataStreamCount];
        for (unsigned i = 0; i < m_uiDataStreamCount; ++i)
            m_aDataStreamEntries[i].LoadBinary(stream);
    }

    unsigned count;
    ReadStreamValue(stream, count);
    m_aDataBlocks.SetSize(count);
    for (unsigned i = 0; i < count; ++i) {
        unsigned char present;
        ReadStreamValue(stream, present);
        NiAGDDataBlock* block = nullptr;
        if (present) {
            block = CreateNiAGDDataBlock();
            if (!block)
                throw std::bad_alloc();
            try {
                block->LoadBinary(stream, i, m_aDataStreamEntries, m_uiDataStreamCount, m_usVertexCount);
            } catch (...) {
                if (block->owned)
                    block->FreeBuffer(nullptr);
                delete block;
                throw;
            }
        }
        m_aDataBlocks.SetAt(i, block);
    }
}

void NiAdditionalGeometryData::SaveBinary(NiStream& stream)
{
    using FnvStartup::WriteStreamValue;
    NiObject::SaveBinary(stream);
    WriteStreamValue(stream, m_usVertexCount);
    WriteStreamValue(stream, m_uiDataStreamCount);
    for (unsigned i = 0; i < m_uiDataStreamCount; ++i)
        m_aDataStreamEntries[i].SaveBinary(stream);
    const unsigned count = m_aDataBlocks.GetSize();
    WriteStreamValue(stream, count);
    for (unsigned i = 0; i < count; ++i) {
        auto* block = m_aDataBlocks.GetAt(i);
        WriteStreamValue(stream, block != nullptr);
        if (block)
            block->SaveBinary(stream, i, m_aDataStreamEntries, m_uiDataStreamCount, m_usVertexCount);
    }
}

// A727F0 compares descriptor fields, then walks the left-hand block array.
bool NiAdditionalGeometryData::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    const auto* rhs = static_cast<NiAdditionalGeometryData*>(other);
    if (m_usVertexCount != rhs->m_usVertexCount || m_uiDataStreamCount != rhs->m_uiDataStreamCount)
        return false;
    for (unsigned i = 0; i < m_uiDataStreamCount; ++i)
        if (!m_aDataStreamEntries[i].IsEqual(rhs->m_aDataStreamEntries[i]))
            return false;
    for (unsigned i = 0; i < m_aDataBlocks.GetSize(); ++i) {
        if (i >= rhs->m_aDataBlocks.GetAllocatedSize())
            return false;
        auto* a = m_aDataBlocks.GetAt(i);
        auto* b = rhs->m_aDataBlocks.GetAt(i);
        if (!a || !b) {
            if (a != b)
                return false;
        } else if (a->size != b->size || (a->size && std::memcmp(a->data, b->data, a->size))) {
            return false;
        }
    }
    return true;
}

void NiAGDDataBlock::GetViewerStrings(NiViewerStringsArray* strings)
{
    AppendViewerString(*strings, NiGetViewerString_00a7d510("        m_uiDataBlockSize", size));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("        m_pucDataBlock", data));
}

namespace {
void appendAGDStream(NiViewerStringsArray& strings, const NiAGDDataStream& s)
{
    static const char* const types[] = {
        "AGD_NITYPE_INVALID",
        "AGD_NITYPE_FLOAT1", "AGD_NITYPE_FLOAT2", "AGD_NITYPE_FLOAT3", "AGD_NITYPE_FLOAT4",
        "AGD_NITYPE_LONG1", "AGD_NITYPE_LONG2", "AGD_NITYPE_LONG3", "AGD_NITYPE_LONG4",
        "AGD_NITYPE_ULONG1", "AGD_NITYPE_ULONG2", "AGD_NITYPE_ULONG3", "AGD_NITYPE_ULONG4",
        "AGD_NITYPE_SHORT1", "AGD_NITYPE_SHORT2", "AGD_NITYPE_SHORT3", "AGD_NITYPE_SHORT4",
        "AGD_NITYPE_USHORT1", "AGD_NITYPE_USHORT2", "AGD_NITYPE_USHORT3", "AGD_NITYPE_USHORT4",
        "AGD_NITYPE_BYTE1", "AGD_NITYPE_BYTE2", "AGD_NITYPE_BYTE3", "AGD_NITYPE_BYTE4",
        "AGD_NITYPE_UBYTE1", "AGD_NITYPE_UBYTE2", "AGD_NITYPE_UBYTE3", "AGD_NITYPE_UBYTE4",
        "AGD_NITYPE_BLEND1", "AGD_NITYPE_BLEND2", "AGD_NITYPE_BLEND3", "AGD_NITYPE_BLEND4",
        "AGD_NITYPE_COUNT"
    };
    AppendViewerString(strings, NiGetViewerString_00a7d5e0("        m_uiType", s.type < 34 ? types[s.type] : "UNKNOWN!!!"));
    AppendViewerString(strings, NiGetViewerString_00a7d510("        m_uiUnitSize", s.unitSize));
    AppendViewerString(strings, NiGetViewerString_00a7d510("        m_uiTotalSize", s.totalSize));
    AppendViewerString(strings, NiGetViewerString_00a7d510("        m_uiStride", s.stride));
    AppendViewerString(strings, NiGetViewerString_00a7d510("        m_uiBlockIndex", s.block));
    AppendViewerString(strings, NiGetViewerString_00a7d510("        m_uiBlockOffset", s.offset));
    AppendViewerString(strings, NiGetViewerString("        Keep", (s.flags & 1) != 0));
    AppendViewerString(strings, NiGetViewerString_00a7d5e0("        Consistency", (s.flags & 6) == 2 ? "MUTABLE" : "STATIC"));
}
}

void NiAdditionalGeometryData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usVertexCount", m_usVertexCount));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiDataStreamCount", m_uiDataStreamCount));
    for (unsigned i = 0; i < m_uiDataStreamCount; ++i) {
        AppendViewerString(*strings, NiGetViewerString_00a7d510("    DataStream Index", i));
        appendAGDStream(*strings, m_aDataStreamEntries[i]);
    }
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_aDataBlocks.GetSize()", m_aDataBlocks.GetSize()));
    for (unsigned i = 0; i < m_aDataBlocks.GetSize(); ++i) {
        AppendViewerString(*strings, NiGetViewerString_00a7d510("    DataBlock Index", i));
        if (auto* b = m_aDataBlocks.GetAt(i)) {
            b->GetViewerStrings(strings);
        } else {
            AppendViewerString(*strings, NiGetViewerString_00a7d4d0("        m_uiDataBlockSize", 0));
            AppendViewerString(*strings, NiGetViewerString_00a7d5e0("        m_pucDataBlock", "NULL"));
        }
    }
}
