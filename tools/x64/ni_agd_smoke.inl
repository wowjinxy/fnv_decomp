#include "fnv_win32_agd_record.inl"
#include "fnv_win32_agd_binary.inl"

namespace {
struct GeometryStreamIO final : NiBinaryStream {
    unsigned char bytes[128]{};
    bool reading = false;
    unsigned nPayloads = 0;
    unsigned limit = sizeof(bytes);

    unsigned transfer(void* mem, unsigned n, unsigned* w, unsigned count)
    {
        const unsigned pos = GetPosition();
        if (pos == 28) {
            assert(count == 2 && w[0] == 4 && w[1] == 2 && n == 12);
            ++nPayloads;
        } else if (pos == 48) {
            assert(count == 1 && w[0] == 1 && n == 2);
            ++nPayloads;
        } else {
            assert(count == 1 && w[0] == 4 && (n == 4 || n == 8));
        }
        assert(pos <= limit);
        if (n > limit - pos)
            n = limit - pos;
        if (reading)
            std::memcpy(mem, bytes + pos, n);
        else
            std::memcpy(bytes + pos, mem, n);
        return n;
    }

    GeometryStreamIO()
    {
        m_pfnRead = [](NiBinaryStream* s, void* dst, unsigned n, unsigned* w, unsigned count) {
            return static_cast<GeometryStreamIO*>(s)->transfer(dst, n, w, count);
        };
        m_pfnWrite = [](NiBinaryStream* s, const void* src, unsigned n, unsigned* w, unsigned count) {
            return static_cast<GeometryStreamIO*>(s)->transfer(const_cast<void*>(src), n, w, count);
        };
    }
};

void checkAGDStreams()
{
    NiAGDDataStream* records = new NiAGDDataStream[4];
    for (unsigned i = 0; i < 4; ++i) {
        const auto& r = records[i];
        assert(r.flags == 2 && !r.type && !r.unitSize && !r.totalSize &&
               !r.stride && !r.block && !r.offset);
    }
    auto& first = records[0];
    for (int c : {0, 0x4000, -1}) {
        for (unsigned flags = 0; flags <= 255; ++flags) {
            first.flags = static_cast<unsigned char>(flags);
            first.SetConsistency(c);
            assert(first.flags == ((flags & 0xf9) | (c ? 3 : 2)));
        }
    }
    for (unsigned type = 0; type <= 33; ++type) {
        first.type = type;
        unsigned words[6]{}, at = 1;
        first.FillInByteSizeArray(words, &at, 6);
        const unsigned n = !type || type == 33 ? 0 : (type % 4 ? type % 4 : 4);
        assert(at == n + 1 && words[0] == 0 && words[at] == 0);
        for (unsigned j = 1; j < at; ++j)
            assert(words[j] == (type <= 12 ? 4 : type <= 20 ? 2 : 1));
    }

    OrderedStreamIO io;
    NiStream stream;
    first.flags = 0xa7;
    first.type = 21;
    first.unitSize = 1;
    first.totalSize = 2;
    first.stride = 1;
    first.block = 7;
    first.offset = 16;
    const unsigned expected[] = {21, 1, 2, 1, 7, 16};
    io.bytes[25] = 0x81;
    stream.m_pkOstr = &io;
    first.SaveBinary(stream);
    stream.m_pkOstr = nullptr;
    assert(io.GetPosition() == 25 && !std::memcmp(io.bytes, expected, 24) &&
           io.bytes[24] == 0xa7 && io.bytes[25] == 0x81);
    NiAGDDataStream copy;
    io.m_uiAbsoluteCurrentPos = 0;
    stream.m_pkIstr = &io;
    copy.LoadBinary(stream);
    assert(io.GetPosition() == 25 && copy.IsEqual(first));
    copy.flags ^= 1;
    assert(!copy.IsEqual(first));
    io.limit = 24;
    io.m_uiAbsoluteCurrentPos = 0;
    bool shortRead = false;
    try { copy.LoadBinary(stream); }
    catch (const std::runtime_error&) { shortRead = true; }
    stream.m_pkIstr = nullptr;
    assert(shortRead && io.GetPosition() == 24);

    // Descending offsets. Offset 4 equals the first group's stride * 2;
    // offset 16 falls beyond it. A different block must be ignored.
    records[1].block = 7;
    records[1].type = 13;
    records[1].offset = 4;
    records[2].block = 7;
    records[2].type = 1;
    records[2].stride = 2;
    records[3].block = 1;
    records[3].type = 8;

    GeometryStreamIO groups;
    NiAGDDataBlock source;
    char bytes[18];
    for (unsigned i = 0; i < sizeof(bytes); ++i)
        bytes[i] = static_cast<char>(i + 1);
    source.size = sizeof(bytes);
    source.data = bytes;
    stream.m_pkOstr = &groups;
    source.SaveBinary(stream, 7, records, 4, 2);
    stream.m_pkOstr = nullptr;
    const unsigned header[] = {18, 2, 0, 16, 2, 4, 2};
    const unsigned second[] = {1, 1};
    assert(groups.GetPosition() == 50 && groups.nPayloads == 2);
    assert(!std::memcmp(groups.bytes, header, 28) && !std::memcmp(groups.bytes + 28, bytes, 12));
    assert(!std::memcmp(groups.bytes + 40, second, 8) && !std::memcmp(groups.bytes + 48, bytes + 16, 2));
    source.FreeBuffer(nullptr);
    assert(bytes[0] == 1 && bytes[17] == 18);

    struct RecordingBlock : NiAGDDataBlock {
        bool locked = false;
        void Lock(unsigned a, unsigned b) override {
            assert(!a && !b && owned && smallBuffer && data && data[17] == 18);
            locked = true;
        }
    };
    auto* result = new RecordingBlock;
    groups.reading = true;
    groups.m_uiAbsoluteCurrentPos = 0;
    stream.m_pkIstr = &groups;
    result->LoadBinary(stream, 7, nullptr, 0, 2);
    stream.m_pkIstr = nullptr;
    assert(result->locked && result->size == sizeof(bytes) && result->data != bytes);
    assert(groups.GetPosition() == 50 && groups.nPayloads == 4);
    assert(!std::memcmp(result->data, bytes, 12) && !std::memcmp(result->data + 16, bytes + 16, 2));
    result->FreeBuffer(nullptr);
    delete result;

    // Offset 16 plus two bytes overflows a block declared to be 17 bytes.
    groups.m_uiAbsoluteCurrentPos = 0;
    groups.bytes[0] = 17;
    stream.m_pkIstr = &groups;
    RecordingBlock bad;
    bool rejected = false;
    try { bad.LoadBinary(stream, 7, nullptr, 0, 2); }
    catch (const std::runtime_error&) { rejected = true; }
    stream.m_pkIstr = nullptr;
    assert(rejected && !bad.locked && groups.GetPosition() == 48);
    bad.FreeBuffer(nullptr);
    delete[] records;
}
}
