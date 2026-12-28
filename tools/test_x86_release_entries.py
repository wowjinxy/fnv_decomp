"""Win32 deleting entries and aggregate Release: check adjustments and ABI."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_release_entries import KD, AGGREGATE


def run():
    kd, aggregate = source(KD), source(AGGREGATE)
    assert 'static ThunkOwner g_thunk' not in kd
    check('secondary_release', r'''
#include <cassert>
#include <cstddef>
#include <new>
#include <unknwn.h>
struct Outer : IUnknown {
    ULONG refs = 4;
    HRESULT __stdcall QueryInterface(REFIID,void**) override { assert(false); return E_NOINTERFACE; }
    ULONG __stdcall AddRef() override { assert(false); return 0; }
    ULONG __stdcall Release() override { return --refs; }
};
''' + aggregate[aggregate.index('struct AggregateFD4\n'):aggregate.index('struct IID9FD5A0\n')]
        + aggregate[aggregate.index('static_assert(offsetof(AggregateFD4'):aggregate.index('// FUN_009fdd30:')] + r'''
static void* expected;
static int destructed, released;
struct Heap {
    void blockFree(void* address, int count) {
        assert(destructed == 1 && address == expected && count == 0xb123);
        ++released;
    }
};
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter router; return router; }
    Heap& heap() { static Heap h; return h; }
};
''' + kd[kd.index('struct FUN_00d0a4f0\n'):kd.index('// @fnv 0x00d0a4f0')] + r'''
FUN_00d0a4f0::~FUN_00d0a4f0() { assert(this == expected); ++destructed; }
''' + kd[kd.index('namespace fnv_00d0adc0 {'):kd.index('namespace fnv_00d9d800 {')]
        + kd[kd.index('static_assert(offsetof(FUN_00d0a4f0'):kd.index('// Adds typed-array helpers')] + r'''
int main() {
    Outer outer;
    struct Wrapper { AggregateFD4 prefix; int padding[3]; } wrapper{};
    wrapper.prefix.m_pOuter = &outer;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&wrapper);
    using Release = ULONG (__stdcall*)(void*);
    Release one = ReleaseOuter_009fdd10, two = ReleaseOuter_009fdd20;
    assert(one(bytes + 0x14) == 3);
    assert(two(bytes + 0x18) == 2);
    for (unsigned view = 0; view <= 1; ++view) {
        for (unsigned flags = 0; flags <= 3; ++flags) {
            using Owner = fnv_00d0adc0::hkObjD0AD;
            alignas(Owner) unsigned char storage[sizeof(Owner)] = {};
            expected = ::new (storage) Owner;
            *reinterpret_cast<unsigned short*>(storage+4) = 0xb123;
            destructed = released = 0;
            void* result = view
                ? reinterpret_cast<KdPhantomEntry*>(storage+0x18)->Destroy(flags)
                : reinterpret_cast<KdEntityEntry*>(storage+0x14)->Destroy(flags);
            assert(result == expected && destructed == 1 && released == int(flags & 1));
        }
    }
}
''')


if __name__ == '__main__':
    run()
