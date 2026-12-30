"""Win32 queued menu CRT state, pending checks, dispatch and partial clear."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_atomic_exchange import EXTRA, OWNER, THREAD
from x86_menu_requests import UI, INIT, CLEAR


def run():
    init = source(INIT)
    flow = source(UI + 'interface.cpp')
    owner = source(OWNER)
    check('menu_requests', '\n'.join([
        '#define WIN32_LEAN_AND_MEAN\n#define NOMINMAX\n#include <windows.h>\n#include <cassert>',
        '#include "fnv_x64.h"\n#include "fnv_win32_menu_requests.h"',
        method(source(THREAD), 'unsigned int __cdecl gm_GetCurrentThreadId()\n{'),
        owner[owner.index('typedef long(__stdcall* InterlockedCompareExchange_t)'):owner.index('struct ObjB4037')],
        next(s for s in flow.splitlines() if s == 'void __cdecl ProgramFlow() {}'),
        method(source('src/unmapped/sleep.cpp'), 'void BSSleep(unsigned long auiMSec)'),
        method(source(EXTRA), 'void RecursiveSpinLock::Lock('),
        method(init, 'GlobalObject_00709f80::GlobalObject_00709f80()'),
        init[init.index('GlobalObject_00709f80 g_011d8950;'):init.index('// @fnv 0x00f8cb70')],
        method(source(CLEAR), 'void __cdecl Interface_ClearMenuQueue()'),
        method(source(UI + 'interfacemanager.cpp'), 'bool Interface_IsMenuQueuedToOpen()'),
        SETUP,
        method(flow, 'void Interface_HandleQueuedMenuOpen()\n{'),
        '}',
        method(flow, 'void __cdecl Interface_QueueMenuCreate(int param_1'),
        method(flow, 'void Interface_CreateRaceSexMenu(int aeContext)'),
        TEST,
    ]), ('include/RecursiveSpinLock.h',))


SETUP = r'''
class TESObjectREFR { public: virtual ~TESObjectREFR() = default; };
class Actor : public TESObjectREFR {};
static Actor actor;
static bool defer = true;
static bool accepted;
static int calls, messages, opened;
bool __cdecl AILinearTaskThreadManager_ShouldQueue3DTask() { return defer; }
bool DialogMenu_IsDialogActive() { return false; }
void DialogMenu_ServiceStart() { assert(false); }
struct { int n = 2; int* Int() { return &n; } } g_011c3ea4;
void RaceSexMenu_Create(int) { assert(false); }

// The surrounding game services are observed here, not linked or run.
void Interface_HandleQueuedMenuOpen() { ++calls; }
namespace s7094f0 {
struct {
    int uiPipboyMode = 0;
    bool IsInMenuMode() { return false; }
    int CombatController_GetCombatState() { return 0; }
} menu;
auto InterfaceManager_GetSingleton() { return &menu; }
bool Interface_CreateDialogMenu(TESObjectREFR* ref, int a, int b) {
    assert(g_011d89c0.m_uiRecursionCount == 1 && ref == &actor && a == 31 && b == 37);
    ++opened;
    return accepted;
}
bool MessageMenu_Create() {
    assert(g_011d89c0.m_uiRecursionCount == 1);
    ++messages;
    return true;
}
int RaceSexMenu_Create(int context) { assert(context == 123); return 1; }
int Interface_CreateContainerMenu(TESObjectREFR* ref, int mode) {
    assert(ref == &actor && mode == 2);
    return 1;
}
bool Interface_CreateHackingMenu(TESObjectREFR*) { assert(false); return false; }
bool Interface_CreateComputerMenu(TESObjectREFR*) { assert(false); return false; }
bool InitStartMenu(int, int) { assert(false); return false; }
void HUDMainMenu_UpdateVisibilityState(int) { assert(false); }
bool DestroyCompanionWheelMenu(Actor*) { assert(false); return false; }
static const char s_szPlayerNameEntryMenu[] = "";
struct NameMenu {
    NameMenu(int, int) { assert(false); }
    void Tile_SetParent(int, int) {}
    void FUN_00707e10(const char*) {}
    void FUN_00409480(void*) {}
};
struct NameTile { void FUN_00a1dc70(NameMenu*, int) {} };
'''

TEST = r'''
#include <initializer_list>
int main() {
    auto& a = g_011d8950;
    auto& b = g_011d8998;
    assert(&a != &b && !g_011d89c0.m_uiOwningThreadID);
    for (auto p : { &a, &b }) {
        assert(!p->menuType && !p->reference && !p->greeting && !p->speakAs);
        assert(!p->raceContext && p->containerMode == 1);
    }
    int ref = reinterpret_cast<int>(&actor);
    Interface_QueueMenuCreate(7, ref, 11, 12, 13);
    assert(!Interface_IsMenuQueuedToOpen() && b.menuType == 7 && b.reference == &actor);
    Interface_QueueMenuCreate(4, ref, 31, 37, 41);
    assert(Interface_IsMenuQueuedToOpen() && !calls);
    s7094f0::menu.uiPipboyMode = 1;
    s7094f0::Interface_HandleQueuedMenuOpen();
    assert(!opened && messages == 1 && a.menuType == 4 && !b.menuType && !b.reference);
    assert(b.greeting == 11 && b.speakAs == 12 && b.containerMode == 13);
    s7094f0::menu.uiPipboyMode = 0;
    s7094f0::Interface_HandleQueuedMenuOpen();
    assert(opened == 1 && a.reference == &actor && a.menuType == 4);
    accepted = true;
    s7094f0::Interface_HandleQueuedMenuOpen();
    assert(opened == 2 && !a.reference && !a.menuType && a.greeting == 31 && a.speakAs == 37);
    Interface_CreateRaceSexMenu(123);
    assert(a.menuType == 5 && a.raceContext == 123 && a.containerMode == 41);
    s7094f0::Interface_HandleQueuedMenuOpen();
    Interface_QueueMenuCreate(1, ref, 0, 0, 2);
    s7094f0::Interface_HandleQueuedMenuOpen();
    assert(!g_011d89c0.m_uiRecursionCount && !g_011d89c0.m_uiOwningThreadID);
    assert(!Interface_IsMenuQueuedToOpen());
    Interface_QueueMenuCreate(7, ref, 6, 7, 8);
    defer = false;
    Interface_QueueMenuCreate(2, ref, 10, 20, 30);
    assert(calls == 1 && !a.menuType && !a.reference && !b.menuType && !b.reference);
    assert(a.raceContext == 123 && a.greeting == 10 && a.speakAs == 20 && a.containerMode == 30);
    assert(!b.raceContext && b.greeting == 6 && b.speakAs == 7 && b.containerMode == 8);
}
'''

if __name__ == '__main__':
    run()
