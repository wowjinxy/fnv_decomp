#include <cassert>
#include <cstdio>
#include <cstring>
#include "fnv_win32_hk_pack.h"
#include "fnv_win32_hk_format.h"
#include "fnv_win32_hk_dup.h"
#include "fnv_native_havok_memory.h"
#include "pack_methods.inl"

static void* pending;
static int observed;
struct CaptureHeap : bhkMemoryAllocator {
    void bufFree(void* p, int bytes) override {
        assert(p == pending && bytes == 8);
        pending = nullptr;
        ++observed;
        bhkMemoryAllocator::bufFree(p, bytes);
    }
};

static unsigned char expected[64] = {
    0x57,0xe0,0xe0,0x57, 0x10,0xc0,0xc0,0x10, 1,2,3,4, 7,0,0,0,
    5,6,7,8, 9,10,11,12
};

static void __fastcall capture(void*, void*, int stream, void* header, hkClass* type, void* fixups) {
    assert(stream == 123 && type == &hkPackfileHeaderClass && !pending);
    assert(!std::strcmp(type->m_name, "hkPackfileHeader") && type->m_objectSize == sizeof(expected));
    assert(type->m_declaredMembers.m_iElementCount == 11);
    const auto& version = type->m_declaredMembers.m_data[9];
    assert(!std::strcmp(version.m_name, "contentsVersion") && version.m_cArraySize == 16);
    assert(version.m_offset == offsetof(Dbc860Header, version));
    assert(!std::memcmp(header, expected, 64));
    unsigned int words[13];
    std::memcpy(words, fixups, sizeof(words));
    for (int i = 0; i < 13; ++i)
        assert(words[i] == (i % 3 == 2 ? 0x80000000u : 0u));
    // Make the sink produce one real local fixup. The generated release
    // routine must return this exact buffer before saveFileHeader returns.
    int bytes = 8;
    pending = hkMemoryRouter::getInstance().heap().bufAlloc(bytes);
    assert(pending && bytes == 8);
    auto* frame = static_cast<Dbc860Frame*>(fixups);
    frame->first = {reinterpret_cast<int>(pending), 1, 1};
}

int main() {
    CaptureHeap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    const auto& section = hkPackfileSectionHeaderClass;
    assert(!std::strcmp(section.m_name, "hkPackfileSectionHeader") && section.m_objectSize == 48);
    assert(section.m_declaredMembers.m_iElementCount == 9);
    const auto* fields = section.m_declaredMembers.m_data;
    assert(fields[0].m_cArraySize == 19 && fields[1].m_offset == 19);
    assert(fields[2].m_offset == 20 && fields[8].m_offset == 44);
    void* dispatch[4] = {nullptr, nullptr, nullptr, reinterpret_cast<void*>(&capture)};
    void** table = dispatch;
    Dbc860Src writer = {0x04030201, 0x08070605, 0xfeed1234, nullptr};
    auto check = [&](const char* name, const char* bytes, int count) {
        const int before = observed;
        std::memset(expected + 24, 0xff, 40);
        std::memcpy(expected + 40, bytes, count);
        writer.m_0c = const_cast<char*>(name);
        saveFileHeader(&writer, 123, 0x0c0b0a09, reinterpret_cast<Dbc860Sink*>(&table));
        assert(observed == before + 1 && !pending);
    };
    check(nullptr, "Havok-7.1.0-r1", 15);
    check("", "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0", 16);
    check("old", "old\0\0\0\0\0\0\0\0\0\0\0\0", 16);
    check("0123456789abcdefEXTRA", "0123456789abcdef", 16);

    char sentinel[10] = "abcdefghi";
    CopyIfNonEmpty(sentinel, nullptr, 0);
    assert(!std::strcmp(sentinel, "abcdefghi"));
    assert(hkString_memCpy(sentinel + 1, sentinel, 6) == sentinel + 1);
    assert(!std::strcmp(sentinel, "aabcdefhi"));
    hkPackfileWriter_getCurrentVersion(sentinel + 1, 5);
    assert(!std::strcmp(sentinel, "aHavokfhi"));
    hkMemoryRouter::replaceInstance(nullptr);
}
