#include "fnv_win32_agd_stream.h"
#include "fnv_native_stream_bytes.h"
#include "MemoryManagerGlobals.h"
#include <new>

bool NiAGDDataStream::IsEqual(const NiAGDDataStream& other) const
{
    return flags == other.flags && type == other.type && unitSize == other.unitSize &&
           totalSize == other.totalSize && stride == other.stride && block == other.block &&
           offset == other.offset;
}

unsigned NiAGDDataStream::ComponentCount() const
{
    return type >= 1 && type <= 32 ? 1 + ((type - 1) & 3) : 0;
}

// A72330: 3 quartets of 32-bit, 2 of 16-bit, then 3 of 8-bit formats.
void NiAGDDataStream::FillInByteSizeArray(unsigned* widths, unsigned* index, unsigned) const
{
    const unsigned width = type <= 12 ? 4 : type <= 20 ? 2 : 1;
    for (unsigned i = 0; i < ComponentCount(); ++i)
        widths[(*index)++] = width;
}

// A72CB0 / A72DB0. The flags byte is first in memory, last on disk.
void NiAGDDataStream::LoadBinary(NiStream& stream)
{
    using FnvStartup::ReadStreamValue;
    ReadStreamValue(stream, type);
    ReadStreamValue(stream, unitSize);
    ReadStreamValue(stream, totalSize);
    ReadStreamValue(stream, stride);
    ReadStreamValue(stream, block);
    ReadStreamValue(stream, offset);
    ReadStreamValue(stream, flags);
}

void NiAGDDataStream::SaveBinary(NiStream& stream) const
{
    using FnvStartup::WriteStreamValue;
    WriteStreamValue(stream, type);
    WriteStreamValue(stream, unitSize);
    WriteStreamValue(stream, totalSize);
    WriteStreamValue(stream, stride);
    WriteStreamValue(stream, block);
    WriteStreamValue(stream, offset);
    WriteStreamValue(stream, flags);
}

// A724E0 releases the block object. Buffer release is a separate virtual
// operation called before destruction, including for the packed subclass.
NiAGDDataBlock::~NiAGDDataBlock() = default;
void* NiAGDDataBlock::operator new(size_t bytes) noexcept { return g_memoryManager.Allocate(bytes); }
void NiAGDDataBlock::operator delete(void* p) { g_memoryManager.Deallocate(p); }
char* NiAGDDataBlock::AllocateBuffer(unsigned bytes)
{
    return bytes ? static_cast<char*>(g_memoryManager.Allocate(bytes)) : nullptr;
}
void NiAGDDataBlock::Lock(unsigned, unsigned) {} // D070A0 on ordinary CPU buffers
void NiAGDDataBlock::Unlock(unsigned, unsigned) {}
void NiAGDDataBlock::FreeBuffer(void* buffer)
{
    g_memoryManager.Deallocate(!buffer && owned ? data : buffer);
}

namespace {
unsigned agdByteCount(unsigned size, unsigned offset, unsigned short vertices,
                      const unsigned* widths, unsigned count)
{
    unsigned long long stride = 0;
    for (unsigned i = 0; i < count; ++i)
        stride += widths[i];
    const auto bytes = stride * vertices;
    if (offset > size || bytes > size - offset)
        throw std::runtime_error("Geometry stream exceeds its data block");
    return static_cast<unsigned>(bytes);
}

void agdReadList(NiStream& stream, unsigned* values, unsigned count)
{
    if (count > 32)
        throw std::runtime_error("Geometry stream list exceeds 32 entries");
    FnvStartup::ReadStreamBytes(stream, values, count * sizeof(unsigned), sizeof(unsigned));
}
}

// A72EB0. The file supplies the component lists; unlike SaveBinary, this
// routine does not reconstruct them from the in-memory stream descriptors.
void NiAGDDataBlock::LoadBinary(NiStream& stream, unsigned, NiAGDDataStream*, unsigned,
                                unsigned short vertices)
{
    using FnvStartup::ReadStreamValue;
    ReadStreamValue(stream, size);
    smallBuffer = vertices < 64;
    data = AllocateBuffer(size);
    if (size && !data)
        throw std::bad_alloc();
    owned = true;
    unsigned groups, offsets[32];
    ReadStreamValue(stream, groups);
    agdReadList(stream, offsets, groups);
    for (unsigned i = 0; i < groups; ++i) {
        unsigned count, widths[32];
        ReadStreamValue(stream, count);
        agdReadList(stream, widths, count);
        const unsigned n = agdByteCount(size, offsets[i], vertices, widths, count);
        auto* in = stream.m_pkIstr;
        const unsigned got = in->m_pfnRead(in, data ? data + offsets[i] : nullptr, n, widths, count);
        in->m_uiAbsoluteCurrentPos += got;
        if (got != n)
            throw std::runtime_error("Short geometry block read");
    }
    Lock(0, 0);
}

// A728D0: group relative to the first descriptor of each group. Equality
// with the stride boundary is still part of that group, not a new one.
void NiAGDDataBlock::SaveBinary(NiStream& stream, unsigned index, NiAGDDataStream* streams,
                                unsigned entries, unsigned short vertices)
{
    using FnvStartup::WriteStreamBytes;
    using FnvStartup::WriteStreamValue;
    WriteStreamValue(stream, size);
    NiAGDDataStream* sorted[32];
    unsigned found = 0;
    for (unsigned i = 0; i < entries; ++i) {
        auto* entry = &streams[i];
        if (entry->block != index)
            continue;
        if (found == 32)
            throw std::runtime_error("Too many streams in a geometry block");
        for (unsigned j = 0; j < found; ++j)
            if (sorted[j]->offset > entry->offset) {
                auto* temp = sorted[j];
                sorted[j] = entry;
                entry = temp;
            }
        sorted[found++] = entry;
    }
    if (!found)
        throw std::runtime_error("Geometry block has no matching streams");

    unsigned starts[33]{}, offsets[32]{}, groups = 1;
    for (unsigned i = 1; i < found; ++i) {
        const auto* first = sorted[starts[groups - 1]];
        if (sorted[i]->offset > first->offset + first->stride * vertices) {
            starts[groups] = i;
            offsets[groups++] = sorted[i]->offset;
        }
    }
    starts[groups] = found;
    WriteStreamValue(stream, groups);
    WriteStreamBytes(stream, offsets, groups * sizeof(unsigned), sizeof(unsigned));
    for (unsigned i = 0; i < groups; ++i) {
        unsigned count = 0, widths[32];
        for (unsigned j = starts[i]; j < starts[i + 1]; ++j) {
            if (sorted[j]->ComponentCount() > 32 - count)
                throw std::runtime_error("Too many components in a geometry block");
            sorted[j]->FillInByteSizeArray(widths, &count, 32);
        }
        WriteStreamValue(stream, count);
        WriteStreamBytes(stream, widths, count * sizeof(unsigned), sizeof(unsigned));
        const unsigned offset = sorted[starts[i]]->offset;
        const unsigned n = agdByteCount(size, offset, vertices, widths, count);
        if (n && !data)
            throw std::runtime_error("Missing geometry block data");
        auto* out = stream.m_pkOstr;
        const unsigned put = out->m_pfnWrite(out, data ? data + offset : nullptr, n, widths, count);
        out->m_uiAbsoluteCurrentPos += put;
        if (put != n)
            throw std::runtime_error("Short geometry block write");
    }
}
