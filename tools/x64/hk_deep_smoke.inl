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

static void checkEnumWrites() {
    using M = hkClassMember;
    struct Reader final : S_00dba990_Target {
        int reads = 0;
        void v0() override { assert(false); }
        void v1() override { assert(false); }
        void v2() override { assert(false); }
        void v3() override { assert(false); }
        void v4() override { assert(false); }
        void v5() override { assert(false); }
        void v6() override { assert(false); }
        void v7() override { assert(false); }
        void v8() override { assert(false); }
        void v9() override { assert(false); }
        void v10() override { assert(false); }
        const char* text = nullptr;
        const char* v11(void* handle) override {
            assert(handle == &reads);
            return text;
        }
        int v12(void* handle) override {
            assert(handle == &reads);
            ++reads;
            return static_cast<int>(0x89abcdefu);
        }
        void v13() override { assert(false); }
        const float* data = nullptr;
        int count = -1;
        const float* v14(void* handle, int n) override {
            assert(handle == &reads && n == count);
            return data;
        }
        float v15(void* handle) override {
            assert(handle == &reads);
            return -1.125f;
        }
        __int64 written = 0;
        void v16(void* handle, __int64 value) override {
            assert(handle == &reads);
            written = value;
        }
        void v17(void* handle, const float* values, int n) override {
            assert(handle == &reads);
            count = n;
            data = values;
        }
        void v18() override { assert(false); }
        float real = 0;
        void v19(void* handle, float value) override {
            assert(handle == &reads);
            real = value;
        }
        void v20(void* handle, const char* s) override {
            assert(handle == &reads);
            text = s;
        }
    } reader;
    NativeObjectCopier copier{};
    S_00dba990 input{&reader, &reader.reads};
    const char text[] = "hk", empty[] = "";
    for (auto* s : {text, empty, static_cast<const char*>(nullptr)}) {
        input.setString(s);
        assert(reader.text == s && input.asString() == s);
    }
    alignas(16) float columns[16]{};
    for (int width : {4, 8, 12, 16}) {
        input.setVector(columns, width);
        assert(reader.data == columns && reader.count == width && input.asVector(width) == columns);
    }
    input.setReal(-0.875f);
    assert(reader.real == -0.875f);
    input.setInt64(-0x123456789aLL);
    assert(reader.written == -0x123456789aLL);
    assert(input.asReal() == -1.125f && reader.reads == 0);
    input.setInt(-123);
    assert(reader.written == -123);
    input.setInt(0x7fffffff);
    assert(reader.written == 0x7fffffff && reader.reads == 0);
    M field{};
    field.m_type = M::TYPE_INT32;
    assert(copier.fillNativeEnumMember(nullptr, &field, nullptr, nullptr) == 1);
    for (auto kind : {M::TYPE_ENUM, M::TYPE_FLAGS}) {
        field.m_type = kind;
        field.m_enum = nullptr;
        assert(copier.fillNativeEnumMember(nullptr, &field, nullptr, nullptr) == 0);
        field.m_enum = reinterpret_cast<hkClassEnum*>(&reader);
        for (auto t : {M::TYPE_UINT8, M::TYPE_INT16, M::TYPE_INT32, M::TYPE_UINT64}) {
            field.m_subtype = t;
            unsigned char buf[10];
            std::memset(buf, 0x55, sizeof(buf));
            const int before = reader.reads;
            assert(!copier.fillNativeEnumMember(buf + 1, &field, &input, nullptr));
            assert(reader.reads == before + 1);
            const int width = t == M::TYPE_UINT8 ? 1 : t == M::TYPE_INT16 ? 2 : t == M::TYPE_INT32 ? 4 : 0;
            assert(buf[0] == 0x55);
            const unsigned char expected[] = {0xef, 0xcd, 0xab, 0x89};
            for (int i = 0; i < 9; ++i)
                assert(buf[i + 1] == (i < width ? expected[i] : 0x55));
        }
    }
}

template<class T>
static void checkColumnCopy(void (*copy)(void*, const void*)) {
    struct alignas(16) Guarded {
        unsigned char left[16];
        T item;
        unsigned char right[16];
    } target;
    T source;
    for (size_t i = 0; i < sizeof(source); ++i)
        reinterpret_cast<unsigned char*>(&source)[i] = static_cast<unsigned char>(i + 1);
    std::memset(&target, 0x5a, sizeof(target));
    copy(&target.item, &source);
    copy(&target.item, &target.item);
    assert(std::memcmp(&source, &target.item, sizeof(source)) == 0);
    for (int i = 0; i < 16; ++i)
        assert(target.left[i] == 0x5a && target.right[i] == 0x5a);
}

static void checkMemberLayouts() {
    checkColumnCopy<FUN_00c6cd00_cls>(copyMatrix3);
    checkColumnCopy<S48>(copyRotationColumns);
    checkColumnCopy<DC3710Transform>(copyMatrix4);
    checkColumnCopy<hkMatrix4>(copyTransform);
    checkEnumWrites();
    struct Temp : bhkMemoryAllocator {
        int released = 0;
        void bufFree(void* p, int bytes) override {
            assert(bytes == 4 || bytes == 8);
            ++released;
            bhkMemoryAllocator::bufFree(p, bytes);
        }
    } temp;
    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setTemp(&temp);
    hkMemoryRouter::replaceInstance(&router);
    using M = hkClassMember;
    ReflectionValueStorage value;
    unsigned char source[64];
    std::memset(&value, 0x5a, sizeof(value));
    std::memset(source, 0x7b, sizeof(source));
    assert(value.SetData(source, M::TYPE_MATRIX4) == 0 && value.m_type == M::TYPE_MATRIX4);
    assert(!std::memcmp(value.m_data, source, 64) && value.unk0C == 0x5a5a5a5a);
    assert(value.SetData(nullptr, M::TYPE_STRUCT) == 1 && value.m_type == M::TYPE_MATRIX4);
    assert(value.SetData(nullptr, M::TYPE_VOID) == 1 && value.m_type == M::TYPE_MATRIX4);
    source[0] = 1;
    source[1] = 2;
    assert(value.SetData(source, M::TYPE_BOOL) == 0 && value.m_data[0] == 1 && value.m_data[1] == 0x7b);
    M element{};
    assert(hkStatisticsCollectorUtil__getArrayElementSize(&element) == -1);
    element.m_subtype = M::TYPE_MATRIX3;
    assert(hkStatisticsCollectorUtil__getArrayElementSize(&element) == 48);
    hkClass storage{};
    storage.m_objectSize = 72;
    element.m_class = &storage;
    element.m_subtype = M::TYPE_STRUCT;
    assert(hkStatisticsCollectorUtil__getArrayElementSize(&element) == 72);
    for (int i = 0; i <= M::TYPE_MAX; ++i) {
        auto* entry = hkClassMember_getClassMemberTypeProperties(i);
        assert(entry == fnvHkMemberTypes + i && entry->id == i && entry->name[0]);
    }
    hkClass base{}, child{}, nested{};
    M parent[2]{}, fields[3]{}, inner[2]{};
    base.m_declaredMembers = {parent, 2};
    child.m_parent = &base;
    child.m_declaredMembers = {fields, 3};
    nested.m_declaredMembers = {inner, 2};
    parent[0].m_type = M::TYPE_INT32;
    parent[1].m_type = M::TYPE_CHAR;
    fields[0].m_type = M::TYPE_CHAR;
    fields[1].m_type = M::TYPE_STRUCT;
    fields[1].m_class = &nested;
    fields[1].m_cArraySize = 2;
    fields[2].m_type = M::TYPE_FLAGS;
    fields[2].m_subtype = M::TYPE_UINT16;
    fields[2].m_flags = M::ALIGN_16;
    inner[0].m_type = M::TYPE_POINTER;
    inner[0].m_class = &child;
    inner[1].m_type = M::TYPE_BOOL;
    inner[1].m_cArraySize = 3;
    for (int reuse : {0, 1}) {
        CopiedOffsets visited;
        auto rules = fnvHkHostLayout;
        rules.m_bReusePaddingOptimization = static_cast<unsigned char>(reuse);
        int before = temp.released;
        fnvHkComputeOffsets(rules, &child, visited, 1);
        assert(temp.released >= before + 2);
        assert(base.m_objectSize == 8 && parent[1].m_offset == 4);
        assert(nested.m_objectSize == 8 && inner[1].m_offset == 4);
        assert(fields[0].m_offset == (reuse ? 5 : 8));
        assert(fields[1].m_offset == (reuse ? 8 : 12));
        assert(GetMemberSize(&fields[1]) == 16 && GetMemberAlignment(&fields[1]) == 4);
        assert(GetMemberSize(&fields[2]) == 2 && GetMemberAlignment(&fields[2]) == 16);
        assert(fields[2].m_offset == 32 && child.m_objectSize == 48);
        assert(copyOffset(visited, &child, -1) == 0 && copyOffset(visited, &nested, -1) == 0);
        child.m_objectSize = 13;
        fnvHkComputeOffsets(rules, &child, visited, 1);
        assert(child.m_objectSize == 13);
    }
    for (int optimized : {0, 1}) {
        CopiedOffsets visited;
        hkClass parentType{}, derived{};
        M field{};
        field.m_type = M::TYPE_BOOL;
        derived.m_parent = &parentType;
        derived.m_declaredMembers = {&field, 1};
        auto rules = fnvHkHostLayout;
        rules.m_bEmptyBaseClassOptimization = static_cast<unsigned char>(optimized);
        fnvHkComputeOffsets(rules, &derived, visited, 1);
        assert(parentType.m_objectSize == 1 && field.m_offset == 1 - optimized);
        assert(derived.m_objectSize == 2 - optimized);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
