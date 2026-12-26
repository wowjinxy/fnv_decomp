#include <cassert>
#include <climits>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include "fnv_win32_hk_text.h"
#include "fnv_win32_hk_format.h"
#include "hkErrStream.h"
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
static char* message;
static int length;
static int __fastcall capture(void* self, void*, const void* buf, int count) {
    assert(self == receiver);
    if (message) {
        assert(count >= 0 && length + count < 480);
        std::memcpy(message + length, buf, count);
        length += count;
        message[length] = 0;
        ++calls;
        return count;
    }
    assert(count == static_cast<int>(std::strlen(expected)));
    assert(!std::memcmp(buf, expected, count));
    ++calls;
    return count;
}

// Supply the unresolved stream lifetime and error sink only in this test.
static hkOstream* observed;
static int reports;
struct TestStream {
    TestStream(char* dst, int size) {
        assert(size == 512 && !message);
        message = dst;
        length = 0;
    }
    operator hkOstream&() const { return *observed; }
    ~TestStream() { assert(message); message = nullptr; }
};
struct TestError {
    int message(int kind, int id, const char* text, const char* file, int line) {
        assert(kind == 3 && text == ::message);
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
#define hkErrStream TestStream
#include "hk_report.inl"
#undef hkErrStream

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
    observed = out;
    reportHullState(UINT_MAX, false);
    reportHullState(0, true);
    assert(!message && calls == 24 && reports == 2);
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
