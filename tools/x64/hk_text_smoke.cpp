#include <cassert>
#include <initializer_list>
#include <xmmintrin.h>
#include "hkStringPtr.h"
#include <climits>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include "fnv_win32_hk_text.h"
#include "fnv_win32_hk_format.h"
#include "hkErrStream.h"
#include "fnv_win32_hk_pack.h"
#include "fnv_native_havok_memory.h"
#include "hkMemoryRouter.h"
#include "hk_text_methods.inl"

static int format(char* buf, int n, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int result = hkString_vsnprintf(buf, n, fmt, args);
    va_end(args);
    return result;
}

// Test-only writer: the PC dispatches at +10h, with no prefix or trailing NUL.
static int calls;
static const char* expected;
static void* receiver;
static int __fastcall capture(void* self, void*, const void* buf, int count) {
    assert(self == receiver);
    assert(count == static_cast<int>(std::strlen(expected)));
    assert(!std::memcmp(buf, expected, count));
    ++calls;
    return count;
}

// Only the diagnostic receiver is substituted in the hull path.
static int reports;
struct TestError {
    int message(int kind, int id, const char* text, const char* file, int line) {
        assert(kind == 3);
        assert(!std::strcmp(file, ".\\GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp"));
        assert(id == (reports ? 0x79f9d887 : 0x79f9d886));
        assert(line == (reports ? 334 : 328));
        assert(!std::strcmp(text, reports ? "No mass properties available (0)" :
                                           "No index available (4294967295)"));
        ++reports;
        return 0;
    }
};
static TestError sink;
static TestError* DAT_01268360 = &sink;
#include "hk_report.inl"

namespace MatrixTest {
struct Receiver {
    int count = 0;
    void assertFailure(int severity, unsigned id, const char* text, const char* file, unsigned line) {
        assert(severity == 1 && id == 0xabbaab81 && line == 196);
        assert(!std::strcmp(file, ".\\Attributes\\hkxAttributeGroup.cpp"));
        assert(!std::strcmp(text, "Matrix attribute transform not found in Bones attribute group"));
        ++count;
    }
};
static Receiver receiver;
static Receiver* DAT_01268360 = &receiver;
#include "hk_matrix.inl"
MatrixHolder* AttrLookup::CallWithGlobalObject(const char* key) {
    assert(!std::strcmp(key, "transform"));
    return nullptr;
}
void check() {
    AttrLookup group;
    group.groupName = "Bones";
    auto* tagged = group.groupName.m_stringAndFlag;
    assert(reinterpret_cast<unsigned>(tagged) & 1);
    assert(group.GetAttributeMatrix("transform", false, nullptr) == 1 && !receiver.count);
    assert(group.GetAttributeMatrix("transform", true, nullptr) == 1 && receiver.count == 1);
    assert(group.groupName.m_stringAndFlag == tagged);
    alignas(16) char text[512] = {};
    alignas(2) static const char borrowed[] = "name%";
    hkErrStream stream(text, sizeof(text));
    hkStringPtr name;
    assert(&stream.WriteName(name) == &stream);
    name.m_stringAndFlag = borrowed;
    assert(&stream.WriteName(name) == &stream);
    assert(!std::strcmp(text, "(null)name%") && name.m_stringAndFlag == borrowed);
}
}

namespace QueueTest {
struct Receiver {
    int count = 0;
    void Log(int level, unsigned code, const char* message, const char* path, int line) {
        assert(level == 1 && code == 0xf0323454 && line == 1015);
        assert(!std::strcmp(path, ".\\World\\Simulation\\Multithreaded\\hkpMultithreadedSimulation.cpp"));
        assert(!std::strcmp(message, "Toi event queue full, consider using HK_COLLIDABLE_QUALITY_DEBRIS"
                                     " for some objects or increase hkpWorldCinfo::m_sizeOfToiEventQueue"));
        ++count;
    }
};
static Receiver receiver;
static Receiver* DAT_01268360 = &receiver;
static int continued;
void probe(int count34, unsigned capacity38) {
#include "hk_queue_full.inl"
    ++continued;
}
void check() {
    probe(3, 0xc0000003);
    assert(receiver.count == 1 && !continued);
    probe(2, 0xc0000003);
    assert(receiver.count == 1 && continued == 1);
}
}

struct Heap : bhkMemoryAllocator {
    int pending = 0;
    void* blockAlloc(int bytes) override {
        assert(!pending);
        pending = bytes;
        return bhkMemoryAllocator::blockAlloc(bytes);
    }
    void blockFree(void* raw, int bytes) override {
        assert(pending == bytes && raw);
        pending = 0;
        bhkMemoryAllocator::blockFree(raw, bytes);
    }
};

struct Sink : hkStreamWriter {
    int allowance = 2, position = 0, flushes = 0;
    char log[32] = {};
    Sink() { m_memSizeAndFlags = sizeof(Sink); }
    int write(const void* memory, int bytes) override {
        const int n = allowance < bytes ? allowance : bytes;
        assert(position + n <= sizeof(log));
        std::memcpy(log + position, memory, n);
        position += n;
        allowance -= n;
        return n;
    }
    void flush() override { ++flushes; }
    int tell() const override { return position; }
    hkResult seek(int offset, SeekWhence whence) override {
        assert(whence == STREAM_SET && position == 7);
        position = offset;
        return HK_SUCCESS;
    }
};

static void checkBuffers() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    alignas(16) char text[512];
    for (int pattern : {0, 0xff}) {
        std::memset(text, pattern, sizeof(text));
        {
            hkErrStream stream(text, sizeof(text));
            auto* writer = stream.m_writer;
            assert(static_cast<void*>(writer) == text + 480);
            assert(writer->getReferenceCount() == (pattern ? 2 : 1));
            assert(writer->m_memSizeAndFlags == (pattern ? 0xffff : 0));
            assert(!std::strcmp(stream.getClassType()->m_name, "hkOstream"));
            assert(stream.getClassType()->m_objectSize == 12);
            assert(!std::strcmp(writer->getClassType()->m_name, "hkBufferedStreamWriter"));
            assert(writer->getClassType()->m_objectSize == 28);
            assert(writer->isOk() && writer->seekTellSupported());
            char input[500];
            std::memset(input, 'x', sizeof(input));
            assert(writer->write(input, sizeof(input)) == 479);
            assert(!writer->isOk() && writer->tell() == 479);
            assert(!std::memcmp(input, text, 479) && !text[479]);
            assert(writer->seek(19, hkStreamWriter::STREAM_END) == HK_SUCCESS && writer->tell() == 460);
            assert(writer->seek(20, hkStreamWriter::STREAM_CUR) == HK_FAILURE && writer->tell() == 479);
            assert(writer->seek(-1, hkStreamWriter::STREAM_SET) == HK_FAILURE && writer->tell() == 0);
        }
        short refs;
        std::memcpy(&refs, text + 486, sizeof(refs));
        assert(refs == 1 && !heap.pending);
        for (int i = 508; i < 512; ++i)
            assert(static_cast<unsigned char>(text[i]) == pattern);
    }
    {
        hkOstream stream(text, 4, false);
        assert(heap.pending == 28);
        assert(stream.m_writer->write("abcd!", 5) == 4);
        assert(!std::memcmp(text, "abcd", 4));
    }
    assert(!heap.pending);
    Sink sink;
    {
        hkBufferedStreamWriter writer(&sink, 4);
        assert(heap.pending == 84 && sink.getReferenceCount() == 2);
        assert(!(reinterpret_cast<unsigned>(writer.m_buffer) & 63));
        assert(writer.write("abcdef", 6) == 4 && writer.m_position == 4);
        assert(sink.position == 2 && writer.tell() == 6);
        sink.allowance = 20;
        writer.flush();
        assert(!writer.m_position && !std::memcmp(sink.log, "ababcd", 6));
        assert(writer.write("Z", 1) == 1);
        assert(writer.seek(0, hkStreamWriter::STREAM_SET) == HK_SUCCESS);
        assert(sink.log[6] == 'Z' && writer.tell() == 0);
    }
    assert(sink.flushes == 2 && sink.getReferenceCount() == 1 && !heap.pending);
    hkMemoryRouter::replaceInstance(nullptr);
}

int main() {
    void* slots[5] = {};
    slots[4] = reinterpret_cast<void*>(&capture);
    void** table = slots;
    receiver = &table;
    struct { unsigned int header[2]; void* writer; } object = {{0, 0}, receiver};
    static_assert(sizeof(object) == sizeof(hkOstream));
    auto* out = reinterpret_cast<hkOstream*>(&object);
    const struct { int value; const char* repr; } cases[] = {
        {INT_MIN, "-2147483648"}, {-1, "-1"}, {0, "0"}, {INT_MAX, "2147483647"}
    };
    for (const auto& entry : cases) {
        expected = entry.repr;
        assert(&out->WriteInt(entry.value) == out);
    }
    expected = "(null)";
    assert(&out->ProcessAndReturnValue_00cc01c0(nullptr) == out);
    expected = "";
    assert(&out->ProcessAndReturnValue_00cc01c0("") == out);
    expected = "a%b";
    assert(&out->ProcessAndReturnValue_00cc01c0("a%b\0c") == out);
    expected = "a: -34";
    hkOstream_printf(out, "%s: %i", "a", -34);
    assert(calls == 8);
    expected = "4294967295";
    assert(&out->operator<<(UINT_MAX) == out);
    expected = "0123ABCD";
    assert(&out->operator<<(reinterpret_cast<const void*>(0x0123abcd)) == out);
    expected = "true";
    assert(WriteOstreamBool(out, nullptr, true) == out);
    expected = "false";
    assert(WriteOstreamBool(out, nullptr, false) == out);
    expected = "-32768";
    assert(WriteOstreamShort(out, nullptr, SHRT_MIN) == out);
    expected = "65535";
    assert(WriteOstreamUInt16(out, nullptr, USHRT_MAX) == out);
    expected = "1.250000";
    assert(&out->WriteFloat(1.25f) == out);
    expected = "-9223372036854775808";
    assert(WriteOstreamInt64(out, nullptr, LLONG_MIN) == out);
    expected = "18446744073709551615";
    assert(WriteOstreamUInt64(out, nullptr, ULLONG_MAX) == out);
    assert(calls == 17);
    expected = "err";
    auto* err = reinterpret_cast<hkErrStream*>(&object);
    assert(&err->operator<<("err") == err);
    checkBuffers();
    MatrixTest::check();
    QueueTest::check();
    reportHullState(UINT_MAX, false);
    reportHullState(0, true);
    assert(calls == 18 && reports == 2);
    char buf[5] = "xxxx";
    assert(hkString_snprintf(buf, 3, "%i", 123) == 3);
    assert(!std::memcmp(buf, "123x", 4));
    assert(hkString_snprintf(buf, 3, "%i", -123) < 0);
    assert(!std::memcmp(buf, "-12x", 4));
    assert(format(buf, 5, "%s%i", "x", -12) == 4);
    assert(!std::strcmp(buf, "x-12"));
    assert(format(buf, 2, "%i", 456) < 0);
    assert(!std::memcmp(buf, "4512", 4));
    assert(format(nullptr, 0, "%s%i", "abc", -9) == 5);
}
