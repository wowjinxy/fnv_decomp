"""Exercise the PC mouse gates, top-menu query and surgery pixel handoff."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_rendered_selection import FRAME, SURGERY, UI

SETUP = r'''
#include <cassert>
#include "fnv_win32_mouse_menu.h"
#include "fnv_win32_ui_queries.h"
struct InterfaceInterfaceView {
    enum { eMainFour=1, eStatsMenu=1003, eInventoryMenu=1002, eRepairMenu=1035,
           eItemModMenu=1061, eMapMenu=1023 };
};
static int top, queried, stackReads, sent, dims;
struct InterfaceManager {
    bool bStateFlag0;
    int uiCurrentMode;
    bool IsInMenuMode();
    int GetTopEnterStackEntry() { ++stackReads; return top; }
};
static InterfaceManager* current;
InterfaceManager* InterfaceManager_GetSingleton() { return current; }
static bool visible;
bool Interface_IsMenuIDVisible(int menuID, unsigned mask) {
    assert(!mask && !queried);
    queried = menuID;
    return visible;
}
static int window;
int GetActiveWindow(){return window;}
namespace FnvStartup { int MainWindow(const void*){return 1;} }
namespace FnvInput {
    bool active;
    bool MouseNonExclusive(){return active;}
}
struct FUN_00871d10_t { bool TESMain_HandleMouseMove(int, int); };
static unsigned char surgery[0x91];
void* DAT_011dada4;
unsigned Renderer_GetScreenWidth(){++dims; return 800;}
int Renderer_GetScreenHeight(){++dims; return 600;}
void Interface_SetCursorPos(float x,float y) {
    assert(x == -0.25f && y == 1.5f);
    ++sent;
}
'''

CASES = r'''
int main() {
    FUN_00871d10_t main;
    InterfaceManager ui{false, 0};
    window = 1;
    FnvInput::active = true;
    assert(!main.TESMain_HandleMouseMove(0,0));
    assert(!Interface_IsTopMenuID(0));
    current = &ui;
    assert(!main.TESMain_HandleMouseMove(0,0));
    assert(!Interface_IsTopMenuID(0));
    ui.bStateFlag0 = true;
    ui.uiCurrentMode = 1;
    assert(!main.TESMain_HandleMouseMove(0,0));
    ui.uiCurrentMode = 0x101;
    window = 2;
    assert(!main.TESMain_HandleMouseMove(0,0));
    window = 1;
    FnvInput::active = false;
    assert(!main.TESMain_HandleMouseMove(0,0));
    FnvInput::active = true;
    assert(!stackReads && !sent && !dims);
    top = 1;
    for (int id = 1000; id <= 1062; ++id) {
        const bool child = id==1003 || id==1002 || id==1035 || id==1023 || id==1061;
        for (int v=0; v<2; ++v) {
            visible = v != 0;
            queried = 0;
            assert(Interface_IsTopMenuID(id) == (child && visible));
            assert(queried == (child ? id : 0));
        }
    }
    assert(Interface_IsTopMenuID(1));
    assert(main.TESMain_HandleMouseMove(-200,900) && sent==1 && dims==2);
    top = 0x41e;
    assert(main.TESMain_HandleMouseMove(-200,900) && sent==1 && dims==2);
    DAT_011dada4 = surgery;
    surgery[0x90] = 1;
    assert(main.TESMain_HandleMouseMove(-200,900) && sent==1 && dims==2);
    surgery[0x90] = 0;
    assert(main.TESMain_HandleMouseMove(-200,900) && sent==2 && dims==4);
}
'''


def run():
    ui, frame, surgery = map(source, (UI, FRAME, SURGERY))
    bodies = [
        method(ui, 'bool InterfaceManager::IsInMenuMode()'),
        method(ui, 'bool Interface_IsInMenuMode()'),
        method(ui, 'bool __cdecl Interface_IsTopMenuID(int aeMenuID)'),
        method(ui, 'void __cdecl Interface_SetSurgeryCursorPos(int aiXPos, int aiYPos)'),
        method(surgery, 'void __cdecl SurgeryMenu_SetCursorPos(int arg0, int arg1)'),
        method(frame, 'bool FUN_00871d10_t::TESMain_HandleMouseMove(int x, int y)'),
    ]
    check('mouse_menu', SETUP + '\n'.join(bodies) + CASES)


if __name__ == '__main__':
    run()
