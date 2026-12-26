#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <fnv_win32_hk_display_read.inl>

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

int main()
{
    hkMemoryRouter router;
    Heap heap;
    hkMemoryRouter::replaceInstance(&router);
    router.setHeap(&heap);
    unsigned char data[36];
    for (int i = 0; i < 36; ++i) data[i] = static_cast<unsigned char>(i);
    save(data, sizeof(data));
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
