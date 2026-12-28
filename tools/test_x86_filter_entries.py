"""Exercise the eight production filter offsets with a recording heap."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_filter_entries import FILTER, GROUP, STAGE


def run():
    parts = []
    for path in (FILTER, GROUP, STAGE):
        s = source(path)
        start = s.rindex('namespace fnv_00dff470 {', 0, s.index('} // namespace fnv_00dff470'))
        end = '} // namespace fnv_00dff470'
        parts.append(s[start:s.index(end, start) + len(end)])
        if path == FILTER:
            start = s.rindex('namespace fnv_00dff470 {', 0, s.index('// @fnv 0x00dff470'))
            end = '}  // namespace fnv_00dff470'
            parts.append(s[start:s.index(end, start) + len(end)])
    check('filter_entries', r'''
#include <cassert>
#include <new>
#include "fnv_win32_filter_entries.h"
static int frees;
static void* expected;
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter h; return h; }
    hkMemoryRouter& heap() { return *this; }
    void blockFree(void* p, int n) {
        assert(p == expected && n == 0x8120);
        ++frees;
    }
};
''' + '\n'.join(parts) + r'''
using namespace fnv_00dff470;
template<class T> void exercise(unsigned offset, FUN_00dff470_cls* (T::*entry)(unsigned char)) {
    for (unsigned flags = 0; flags < 4; ++flags) {
        alignas(16) unsigned char buf[32] = {};
        auto* o = new (buf) FUN_00dff470_cls();
        expected = o;
        o->m_uSize = 0x8120;
        T* secondary = o;
        assert(reinterpret_cast<unsigned char*>(secondary) == buf + offset);
        frees = 0;
        assert((secondary->*entry)(flags) == expected);
        assert(frees == (flags & 1) && buf[24] == 0);
    }
}
int main() {
    exercise(8, &SpawnedBase1::Destroy_00c66630);
    exercise(8, &SpawnedBase1::Destroy_00dff440);
    exercise(12, &SpawnedBase2::Destroy_00c66640);
    exercise(12, &SpawnedBase2::Destroy_00dff450);
    exercise(16, &SpawnedBase3::Destroy_00c66650);
    exercise(16, &SpawnedBase3::Destroy_00cbfc00);
    exercise(20, &SpawnedBase4::Destroy_00c66660);
    exercise(20, &SpawnedBase4::Destroy_00dff460);
}
''')


if __name__ == '__main__':
    run()
