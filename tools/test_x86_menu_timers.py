"""Exercise the native Win32 interface timer code with a controlled clock."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_menu_timers import UI

SETUP = r"""
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <new>
#include "fnv_win32_menu_timers.h"

struct InterfaceManager {
    class Timer;
    char pad[0x164];
    Timer* pTimerList;
    static void NewTimer(void*, float);
    static void ClearTimer(void*);
    static float GetTimerPercent(void*);
    void UpdateAllTimers();
    void FreeTimerList();
} manager;
InterfaceManager* InterfaceManager_GetSingleton() { return &manager; }
struct GameTimerRecord {
    char pad[0xc];
    float fDelta;
    static float QGlobalTimeMultiplier();
} g_timeGlobal;
struct { int eMode; } DAT_011f2250;
float DAT_011ac3a0 = 0.25f;

static int contexts, live;
static bool tracking;
struct AutoMemHelper {
    AutoMemHelper(int n, bool enabled, const char*, int line) {
        assert(n == 13 && enabled && line == 5210 && !contexts);
        ++contexts;
    }
    ~AutoMemHelper() { --contexts; }
};
void* operator new(size_t n) {
    if (tracking) {
        assert(n == 0x14 && (contexts == 1 || !live));
        ++live;
    }
    if (void* p = malloc(n)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept {
    if (tracking && p) { assert(live > 0); --live; }
    free(p);
}
void operator delete(void* p, size_t) noexcept { ::operator delete(p); }
"""

TEST = r"""
int main() {
    using T = InterfaceManager::Timer;
    int a=3, b=3, c=3;
    tracking = true;
    T* h = manager.pTimerList = new T;
    assert(!h->previous && !h->next && !h->key && h->elapsed == 0 && h->duration == 0.001f);
    h->previous = h;
    assert(InterfaceManager::GetTimerPercent(&a) == 1);
    Interface_ClearTimer(&a);
    Interface_UpdateAllTimers();
    Interface_NewTimer(&a, 2);
    Interface_NewTimer(&b, 1);
    Interface_NewTimer(&c, 1);
    assert(!contexts && live == 4 && h->next->previous == h && !h->previous->next);
    g_timeGlobal.fDelta = 0.25f;
    DAT_011f2250.eMode = 3;
    Interface_UpdateAllTimers();
    assert(InterfaceManager::GetTimerPercent(&a) == 0.125f);
    Interface_NewTimer(&b, 4);
    assert(live == 4 && h->next->next->key == &c && h->previous->key == &b);
    assert(h->next->next->previous == h->next && h->previous->previous == h->next->next);
    assert(InterfaceManager::GetTimerPercent(&b) == 0);
    DAT_011f2250.eMode = 4;
    Interface_UpdateAllTimers();
    assert(live == 3 && h->next->next == h->previous && h->previous->previous == h->next);
    assert(InterfaceManager::GetTimerPercent(&b) == 0.25f);
    assert(InterfaceManager::GetTimerPercent(&c) == 1);
    Interface_ClearTimer(&b);
    assert(live == 2 && h->previous == h->next && !h->previous->next);
    Interface_NewTimer(nullptr, -5);
    assert(h->previous->duration == 0 && InterfaceManager::GetTimerPercent(nullptr) == -1);
    Interface_UpdateAllTimers();
    assert(live == 1 && h->previous == h && !h->next);
    Interface_NewTimer(&a, 1);
    Interface_NewTimer(&b, 2);
    h->next->elapsed = -0.5f;
    h->previous->elapsed = 5.0f;
    assert(InterfaceManager::GetTimerPercent(&a) == 0 && InterfaceManager::GetTimerPercent(&b) == 1);
    Interface_ClearTimer(&a);
    assert(h->next->key == &b && h->next->previous == h && live == 2);
    Interface_NewTimer(&a, 0);
    manager.FreeTimerList();
    assert(!manager.pTimerList && !live && !contexts && a==3 && b==3 && c==3);
    tracking = false;
}
"""


def run():
    wrappers = source(UI + 'interface.cpp')
    check('menu_timers', '\n'.join([
        SETUP,
        method(source('src/staging/blk_00400000_od.cpp'), 'float BSMIN(float a, float b)'),
        method(source('src/fallout_shared/magic/effectitem.cpp'), 'float __cdecl BSMAX_00404010(float fA, float fB)'),
        '#include "fnv_win32_menu_timers.inl"',
        method(wrappers, 'void __cdecl Interface_NewTimer(void* apPointer, float afLength)'),
        method(wrappers, 'void Interface_UpdateAllTimers()'),
        method(wrappers, 'void __cdecl Interface_ClearTimer(void* apPointer)'),
        TEST,
    ]))


if __name__ == '__main__':
    run()
