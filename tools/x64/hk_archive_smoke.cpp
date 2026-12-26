#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <fnv_win32_hk_display_read.inl>
#include <fnv_win32_hk_memory_reader.h>
#include <fnv_win32_hk_istream.h>
#include <hkFileSystem.h>
#include "easy.inl"

struct Heap final : bhkMemoryAllocator {
    void* tracked = nullptr;
    int released = 0;
    void blockFree(void* p, int n) override {
        if (p == tracked) {
            assert(!released);
            released = n;
            tracked = nullptr;
        }
        bhkMemoryAllocator::blockFree(p, n);
    }
};

static void save(const void* bytes, size_t n)
{
    FILE* f = std::fopen("archive.bin", "wb");
    assert(f && std::fwrite(bytes, 1, n, f) == n);
    assert(std::fclose(f) == 0);
}

static void memoryStreams(Heap& heap)
{
    using Reader = hkMemoryStreamReader;
    unsigned char src[] = {1, 2, 3, 4, 5};
    unsigned char dst[8]{};
    {
        hkIArchive archive(src, sizeof(src), true);
        auto* r = archive.getStreamReader();
        assert(r->getReferenceCount() == 1 && r->getAllocatedSize() == 28);
        assert(r->isOk() && r->markSupported() && r->seekTellSupported());
        assert(r->rewindToMark() == HK_FAILURE);
        src[0] = 9;
        assert(archive.readValue<unsigned short>() == 0x0902);
        assert(r->setMark(0) == HK_SUCCESS && r->tell() == 2);
        assert(r->read(dst, 8) == 3 && !std::memcmp(dst, src + 2, 3));
        assert(r->isOk() && r->tell() == 5 && r->skip(0) == 0 && r->isOk());
        assert(!r->read(dst, 1) && !archive.isOk() && r->tell() == 6);
        assert(!r->skip(2) && !r->read(dst, 1) && r->tell() == 6);
        assert(r->rewindToMark() == HK_SUCCESS && r->isOk() && r->tell() == 2);
        assert(r->seek(1, 2) == HK_SUCCESS && r->tell() == 4);
        assert(r->seek(-3, 1) == HK_SUCCESS && r->tell() == 1);
        assert(r->seek(9, 0) == HK_FAILURE && r->tell() == 5);
        assert(r->seek(-6, 1) == HK_FAILURE && r->tell() == 0);
        assert(r->skip(8) == 5 && r->isOk());
        assert(!r->skip(1) && !r->isOk());
        assert(r->seek(2, 9) == HK_FAILURE && !r->tell() && r->isOk());
        assert(r->read(src + 1, 4) == 4 && !std::memcmp(src, "\x09\x09\x02\x03\x04", 5));
        heap.tracked = r;
    }
    assert(heap.released == 28);
    heap.released = 0;
    {
        Reader copy(src, 5, Reader::Copy);
        heap.tracked = const_cast<unsigned char*>(copy.m_data) - 16;
        src[0] = 0;
        assert(copy.read(dst, 1) == 1 && dst[0] == 9);
    }
    assert(heap.released == 21);
    heap.released = 0;
    {
        auto* owned = static_cast<unsigned char*>(hkMemoryRouter::easyAlloc(heap, 7));
        heap.tracked = owned - 16;
        Reader adopt(owned, 7, Reader::TakeOwnership);
        assert(adopt.m_data == owned);
    }
    assert(heap.released == 23);
    heap.released = 0;
    {
        hkIstream empty(src, 0);
        assert(empty.isOk() && !empty.m_reader->markSupported());
        assert(!empty.m_reader->read(dst, 0) && empty.isOk());
        assert(!empty.m_reader->read(dst, 1) && !empty.isOk());
        auto* input = new hkIstream(empty.m_reader);
        assert(empty.m_reader->getReferenceCount() == 2);
        heap.tracked = input;
        input->removeReference();
        assert(empty.m_reader->getReferenceCount() == 1 && heap.released == 12);
        heap.released = 0;
    }
}

int main()
{
    hkMemoryRouter router;
    Heap heap;
    hkMemoryRouter::replaceInstance(&router);
    router.setHeap(&heap);
    memoryStreams(heap);
    unsigned char data[36];
    for (int i = 0; i < 36; ++i) data[i] = static_cast<unsigned char>(i);
    save(data, sizeof(data));
    DAT_01268364 = FnvHavok::CreateNativeFileSystem();
    {
        hkIstream file("archive.bin");
        hkIArchive archive("archive.bin", false);
        assert(file.isOk() && archive.isOk());
        assert(file.m_reader->getReferenceCount() == 1 && archive.getStreamReader()->getReferenceCount() == 1);
        assert(archive.readValue<unsigned short>() == 0x0100 && file.m_reader->tell() == 0);
    }
    DAT_01268364->removeReference();
    DAT_01268364 = nullptr;
    auto* a = FnvHavok::OpenFileReader("archive.bin");
    auto* b = FnvHavok::OpenFileReader("archive.bin");
    {
        hkIArchive ar(a, true);
        assert(a->getReferenceCount() == 2);
        a->removeReference();
        ar.setStreamReader(a);
        assert(ar.getStreamReader() == a && a->getReferenceCount() == 1);
        int pos = 0;
        for (int w : {1, 2, 3, 4, 8}) {
            unsigned char out[18]{};
            ar.hkIArchive_readArrayGeneric(out + 1, w, 2);
            assert(out[0] == 0 && out[2*w+1] == 0);
            for (int i = 0; i < 2*w; ++i)
                assert(out[i+1] == pos + (w == 3 ? i : (i/w+1)*w-1-i%w));
            pos += 2*w;
        }
        assert(ar.isOk());
        unsigned char raw[40]{};
        assert(ar.read(raw, 1) == 0 && !ar.isOk());
        ar.setStreamReader(b);
        assert(ar.isOk() && b->getReferenceCount() == 2);
        assert(ar.read(raw, 40) == 36 && !std::memcmp(data, raw, 36));
    }
    assert(b->getReferenceCount() == 1);
    b->removeReference();

    struct Packet {
        int vertices;
        float xyz[6];
        int triangles;
        int indices[3];
        int end[2];
    } packet = {2, {1,2,3,4,5,6}, 1, {3,1,2}, {-1,0}};
    save(&packet, sizeof(packet));
    auto* r = FnvHavok::OpenFileReader("archive.bin");
    auto* stream = new hkDisplaySerializeIStream(r);
    assert(stream->getAllocatedSize() == 16 && !stream->m_swapByteOrder);
    hkGeometry::Triangle borrowed[2] = {{5,6,7,8}, {0,0,0,91}};
    {
        hkGeometry g;
        g.m_triangles.m_data = borrowed;
        g.m_triangles.m_iElementCount = 1;
        g.m_triangles.m_iCapacityState = 0x80000002;
        stream->readGeometry(&g);
        assert(g.m_vertices.m_iElementCount == 2 && g.m_triangles.m_iElementCount == 2);
        auto* v = g.m_vertices.m_data;
        assert(v[0].x == 1 && v[0].y == 2 && v[0].z == 3 && !v[0].w);
        assert(v[1].x == 4 && v[1].y == 5 && v[1].z == 6 && !v[1].w);
        assert(borrowed[0].m_a == 5 && borrowed[0].m_material == 8);
        assert(borrowed[1].m_a == 3 && borrowed[1].m_b == 1 && borrowed[1].m_c == 2);
        assert(borrowed[1].m_material == 91);
        stream->readGeometry(&g);
        assert(g.m_vertices.m_iElementCount == 2 && g.m_triangles.m_iElementCount == 2);
        assert(r->tell() == sizeof(packet));
    }
    heap.tracked = stream;
    stream->m_memSizeAndFlags |= 0x8000;
    stream->removeReference();
    assert(heap.released == 0x8010 && r->getReferenceCount() == 1);
    r->removeReference();
    hkMemoryRouter::replaceInstance(nullptr);
}
