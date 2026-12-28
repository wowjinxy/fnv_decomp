"""Check both adjusted release paths and the locked Win32 debug display list."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_debug_display import PROCESS, WORLD


def run():
    display, world = map(source, (PROCESS, WORLD))
    entries = display[display.index('extern char DAT_010d7ed0;'):display.index('namespace fnv_00ddcbe0')]
    handlers = world[world.index('static_assert(offsetof(hkDebugDisplay, m_debugDisplayHandlers)'):
                     world.index('class Ce52e0Helper')]
    check('display_process', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
static volatile int DAT_01269cdc;
char DAT_010d7ed0, DAT_010d7eb0, DAT_010d7e5c, DAT_010d7cfc, DAT_010d1508, DAT_0102e388;
struct hkProcess;
struct hkProcessFactory {
    struct Contexts {};
    using Creator = hkProcess* (*)(const Contexts&);
    Creator registered;
    int calls;
    int RegisterProcess(const char* name, Creator creator) {
        assert(!strcmp(name, "Debug Display"));
        registered = creator;
        ++calls;
        return 23;
    }
} factory;
hkProcessFactory* DAT_01269cd0 = &factory;
struct hkDebugDisplayHandler {};
int inside, lock, releases, bytes, grows;
void EnterCriticalSection(void* p) { assert(p == &lock && !inside); ++inside; }
void LeaveCriticalSection(void* p) { assert(p == &lock && inside == 1); --inside; }
alignas(16) unsigned char block[36];
struct Heap {
    void* blockAlloc(int n) {
        assert(n == sizeof block && !inside);
        memset(block, 0xCD, n);
        return block;
    }
    void blockFree(void*, int);
} heap;
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter router; return router; }
    Heap& heap() { return ::heap; }
};
struct List {
    hkDebugDisplayHandler** m_data;
    int m_iElementCount, m_iCapacityState;
    static constexpr int CAPACITY_MASK = 0x3fffffff;
    int indexOf(hkDebugDisplayHandler* item) const {
        assert(inside);
        for (int i=0; i<m_iElementCount; ++i)
            if (m_data[i] == item) return i;
        return -1;
    }
};
struct hkArrayUtil {
    static void _reserveMore(Heap& h, List* l, int size) {
        assert(inside && &h == &heap && size == 4 && !l->m_iElementCount);
        static hkDebugDisplayHandler* items[4];
        *l = {items, 0, 4};
        ++grows;
    }
};
struct hkDebugDisplay {
    int prefix[2];
    List m_debugDisplayHandlers;
    void* m_arrayLock = &lock;
    void addDebugDisplayHandler(hkDebugDisplayHandler*);
    void removeDebugDisplayHandler(hkDebugDisplayHandler*);
} display;
hkDebugDisplay* DAT_012681e0 = &display;
''' + handlers + entries + r'''
using namespace DebugDisplayPC;
void Heap::blockFree(void* p, int n) {
    assert(!inside && p == block && display.m_debugDisplayHandlers.m_iElementCount == 0);
    assert(static_cast<Process*>(p)->vf == &DAT_0102e388);
    ++releases;
    bytes = n;
}
int main() {
    auto& list = display.m_debugDisplayHandlers;
    list.m_iCapacityState = int(0x80000000u);
    for (unsigned i=0; i<4; ++i) {
        hkProcess* sub = i == 0 ? Create({}) : factory.registered({});
        assert(factory.calls == 1 && DAT_01269cdc == 23 && factory.registered == Create);
        auto* full = reinterpret_cast<Process*>(block);
        assert(reinterpret_cast<void*>(sub) == block+8);
        assert(full->size == 36 && full->references == 1 && full->active == 1);
        assert(full->rest[0] == 0xcd && full->rest[18] == 0xcd);
        assert(full->vf == &DAT_010d7ed0 && full->process.vf == &DAT_010d7eb0);
        assert(full->handler.vf == &DAT_010d7e5c);
        assert(list.m_iElementCount == 1 && reinterpret_cast<void*>(list.m_data[0]) == block+32);
        full->size = 0x8201;
        releases = 0;
        Process* result = i<2 ? full->handler.Destroy(i) : full->process.Destroy(i);
        assert(result == full && !list.m_iElementCount && !inside);
        assert(full->vf == &DAT_0102e388 && full->process.vf == &DAT_010d1508);
        assert(full->handler.vf == &DAT_010d7cfc);
        assert(releases == (i&1) && (!releases || bytes == 0x8201));
    }
    hkDebugDisplayHandler a,b,c;
    display.addDebugDisplayHandler(&a);
    display.addDebugDisplayHandler(&b);
    display.addDebugDisplayHandler(&c);
    display.removeDebugDisplayHandler(&a);
    display.removeDebugDisplayHandler(&a);
    assert(grows == 1 && list.m_iElementCount == 2 && !inside);
    assert(list.m_data[0] == &c && list.m_data[1] == &b);
}
''')


if __name__ == '__main__':
    run()
