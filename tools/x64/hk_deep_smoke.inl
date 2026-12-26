// Fixture only: stand in for the two still-unlinked field serializers.
// Exercise the actual copy, archive lifetime, padding and graph traversal.
namespace DeepTest {
struct Record { void* first; void* second; void* old; void* local; void* raw; };
static Record root, child, prior, saved;
static char name[] = "fixture";
static hkClass type{name, nullptr, sizeof(Record)};
static int count;
static bool empty;
static unsigned char stack[256];

template<class T> void append(hkArrayBase<T>& lane, T record) {
    if (lane.getSize() == lane.getCapacity())
        hkArrayUtil::_reserveMore(hkMemoryRouter::getInstance().heap(), &lane, sizeof(T));
    lane.m_data[lane.m_iElementCount++] = record;
}
}

unsigned FUN_00e04920_cls::hkObjectCopier_saveBody(unsigned src, unsigned in, Scratch16* s, unsigned out) {
    using namespace DeepTest;
    if (in == unsigned(&g_0126cae8)) {
        assert(in == out && !flags && !s->archive.m_byteSwap);
        s->archive.m_writer->write(reinterpret_cast<void*>(src), sizeof(hkClass));
        return 0;
    }
    if (flags == 2) {
        assert(in == unsigned(&type) && out == in && s->archive.m_writer->tell() == 0);
        ++count;
        return 0;
    }
    assert(in == out && in == unsigned(&type) && flags == 0x12345678 && !m_flag14);
    auto* writer = s->archive.m_writer;
    assert(!s->archive.m_byteSwap && writer->getReferenceCount() == 2);
    unsigned pos = writer->tell();
    assert(pos == 32 * count && src == unsigned(count ? &child : &root));
    ++count;
    if (!empty) writer->write(reinterpret_cast<void*>(src), sizeof(Record));
    return pos;
}

unsigned FUN_00e04920_cls::hkObjectCopier_saveExtras(unsigned src, unsigned, Scratch16* s, unsigned,
                                                     unsigned start, unsigned frame, unsigned level) {
    using namespace DeepTest;
    assert(!level && hkMemoryRouter::getInstance().stack().m_next.val() == stack);
    if (!flags || flags == 2) return 0;
    assert(s->archive.m_writer->tell() == (empty ? 0 : start + 32));
    if (empty) return 0;
    auto& r = *reinterpret_cast<RelocInfo*>(frame);
    auto& item = *reinterpret_cast<Record*>(src);
    int off = int(start);
    append(r.m_pGlobal, TypedPointerRecord{off, item.first, &type, 0});
    append(r.m_pGlobal, TypedPointerRecord{off + 4, item.second, &type, 0});
    append(r.m_pGlobal, TypedPointerRecord{off + 8, item.old, &type, 0});
    append(r.m_pTrailingData, LocalFixup{off + 12, off + 8});
    append(r.m_pGlobal, TypedPointerRecord{off + 16, item.raw, nullptr, 0});
    return 0;
}

namespace DeepTest {
struct Listener : LoadedObjectReg {
    FUN_00cb18f0_t* published;
    int calls = 0;
    void v00() override { assert(false); }
    void v01() override { assert(false); }
    void v02() override { assert(false); }
    void v03() override { assert(false); }
    void RegisterLoadedObject(void* p, const char* n) override {
        auto* base = reinterpret_cast<char*>(copyOffset(*published, &root, 0));
        assert(base && n == name && p == base + 32 * calls);
        assert(copyOffset(*published, &child, 0) == int(base + 64));
        ++calls;
    }
};

static void check() {
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.stack().m_next = stack;
    hkMemoryRouter::replaceInstance(&router);
    {
        auto opposite = fnvHkHostLayout;
        opposite.m_bLittleEndian ^= 1;
        FUN_00e04920_cls converter(fnvHkHostLayout, opposite, 1234);
        assert(converter.m_flag14 == 1 && converter.flags == 1234 && converter.getReferenceCount() == 1);
        assert(converter.original(&root) == &root);
        unsigned char a[16]{}, b[16]{};
        b[13] = 1;
        assert(!converter.compatible(a, b));
        a[12] = b[12] = 0x18;
        assert(converter.compatible(a, b));
        CopiedOffsets map;
        Listener listener;
        listener.published = &map;
        map.insert(heap, int(&prior), int(&saved));
        root = {&child, &child, &prior, nullptr, &child};
        child = {&root, nullptr, &prior, nullptr, &root};
        count = 0;
        empty = true;
        assert(!Object_ProcessEntries_00e4afe0(&root, type, &map, nullptr, &listener, 0x12345678));
        assert(count == 1 && !listener.calls && copyOffset(map, &root, -1) == -1);
        empty = false;
        count = 0;
        auto* base = static_cast<char*>(Object_ProcessEntries_00e4afe0(
            &root, type, &map, nullptr, &listener, 0x12345678));
        assert(base && count == 3 && listener.calls == 3);
        for (int pos : {0, 32, 64}) {
            Record copy;
            std::memcpy(&copy, base + pos, sizeof(copy));
            assert(copy.first == (pos ? base : base + 64) && copy.raw == copy.first);
            assert(copy.second == (pos ? nullptr : base + 64));
            assert(copy.old == &saved && copy.local == base + pos + 8);
            for (int i = 20; i < 32; ++i) assert(!base[pos + i]);
        }
        assert(router.stack().m_next.val() == stack);
        hkMemoryRouter::easyFree(heap, base);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
}
