"""Win32: record the distinct heap, task allocator and COM releases."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_media_entries import MEDIA


def run():
    s = source(MEDIA)

    def part(a, b):
        i = s.index(a)
        return s[i:s.index(b, i)]

    bodies = '\n'.join([
        part('struct FUN_009fddd0_class', 'void __fastcall FUN_009fdc10'),
        part('struct FUN_009f9c20_cls\n{', 'struct SeekableStream'),
        part('// @fnv 0x009f9cb0', 'int __fastcall Object_UpdateFields_009fce80'),
        part('namespace fnv_009fce80 {', '}  // namespace fnv_009fce80') + '}',
        part('class SubA4\n', 'struct S_009fa2f0_table'),
        part('struct AggregateMediaEntry', '// FUN_009fdd60:'),
        part('// @fnv 0x009fd3c0', 'struct ReleaseWakeCall'),
    ])
    check('aggregate_media', r'''
#include <cassert>
#include <cstddef>
#include <intrin.h>
#include <new>
namespace fnv_009fce80 { extern int DAT_011f3298; }
static int initialRefs;
static int events[8], count, user, format;
static void *outer, *standalone;
int DAT_01093e24, DAT_01093de8, DAT_01093d9c, DAT_01093d84;
void FormHeapFreeAndLog_00401030(void* p) {
    assert(p == &user || p == outer);
    if (p == outer) assert(fnv_009fce80::DAT_011f3298 == initialRefs - 1);
    events[count++] = p == &user ? 1 : 6;
}
void CoTaskMemFree(void* p) {
    assert(p == &format || p == standalone);
    events[count++] = p == &format ? 2 : 7;
}
static void* slots[3];
static void** iface = slots;
void __stdcall release(void* p) {
    assert(p == &iface);
    if (initialRefs) assert(fnv_009fce80::DAT_011f3298 == initialRefs);
    events[count++] = 3;
}
void __stdcall unload(int h) {
    assert(h == 123 && fnv_009fce80::DAT_011f3298 == 0);
    events[count++] = 5;
}
''' + bodies + r'''
namespace fnv_009fce80 {
int DAT_011f3294, DAT_011f3298;
void(__stdcall* DAT_00fdf0a8)(int) = unload;
}
void populate(FUN_009f9c20_cls& record) {
    record.m_3c = &iface;
    record.m_40 = reinterpret_cast<void*>(4);
    record.m_44 = &format;
}
int main() {
    using namespace fnv_009fce80;
    slots[2] = reinterpret_cast<void*>(&release);
    for (int flags=0; flags<4; ++flags) {
        alignas(16) unsigned char buffer[0x90]{};
        outer = buffer;
        auto* internal = new(buffer + 8) FUN_009fa1f0_cls{};
        internal->m_14 = &user;
        populate(internal->m_34.media);
        DAT_011f3294 = 123;
        DAT_011f3298 = initialRefs = 1 + (flags >> 1);
        count = 0;
        auto* incoming = reinterpret_cast<AggregateMediaEntry*>(buffer+8);
        assert(incoming->Destroy(flags) == outer);
        // The production decrement is an intrinsic, not an imported callback.
        assert(DAT_011f3298 == initialRefs - 1);
        for (int i=0; i<3; ++i) assert(events[i] == i+1);
        int n = 3;
        if (!(flags & 2)) assert(events[n++] == 5);
        if (flags & 1) assert(events[n++] == 6);
        assert(n == count && DAT_011f3294 == (flags & 2 ? 123 : 0));
    }
    initialRefs = 0;
    FUN_009f9c20_cls record{};
    standalone = &record;
    count = 0;
    Runtime_ProcessState_009f9cb0(nullptr);
    assert(count == 0);
    populate(record);
    Runtime_ProcessState_009f9cb0(&record);
    assert(count == 3 && events[0] == 2 && events[1] == 3 && events[2] == 7);
    assert(!record.m_3c && !record.m_40 && !record.m_44);
    Object_ReleaseMediaTypeData(&record);
    assert(count == 3);
}
''')


if __name__ == '__main__':
    run()
