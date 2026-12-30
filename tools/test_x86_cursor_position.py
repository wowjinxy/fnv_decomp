"""Exercise the Win32 interface wrapper, conversions and actual scene-bit writes."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rendered_selection import UI
from x86_scene_lock import AV

SETUP = r'''
#include <cassert>
#include <cstddef>
#include "fnv_win32_mouse_menu.h"
#include "NiPoint3.h"
struct NiTransform { float rotation[9]; NiPoint3 m_Translate; };
struct NiUpdateData {
    NiUpdateData(float t, bool a, bool b){assert(!t && !a && !b);}
};
struct NiAVObject {
    unsigned char pad[0x30];
    unsigned m_uFlags;
    NiTransform m_kLocal;
    int updates;
    void SetBit(bool, unsigned);
    void SetAppCulled(bool);
    void NiAVObject_SetTranslate(const NiPoint3&);
    NiPoint3& GetTranslate_0043c490();
    void Update(NiUpdateData&) { ++updates; }
};
struct TileImage {
    NiAVObject nodes[4]{};
    int reads{}, depthReads{}, shows{};
    NiAVObject* GetModel_0056c7f0() { assert(reads < 4); return nodes + reads++; }
    float GetFloat(int id) { assert(id == 0xfad); ++depthReads; return 125.0f; }
    void Set(int id,int v) { assert(id == 0xfa3 && v == 1); ++shows; }
};
struct InterfaceManager {
    bool bStateFlag0;
    unsigned char pad01[11];
    unsigned uiCurrentMode;
    unsigned char pad10[0x18];
    TileImage* pCursor;
    NiPoint3 kCursorPos02C, kCursorPos038;
    unsigned char pad44[0x7d-0x44];
    unsigned char byte07D;
    unsigned char pad7e[0xed - 0x7e];
    bool bHasMouseMoved;
    static float GetScreenWidth(){return 1280;}
    static float GetScreenHeight(){return 960;}
    static float GetRealScreenWidth(){return 640;}
    static float GetRealScreenHeight(){return 480;}
    static bool InterfaceManager_Has360Controller();
    void SetCursorPos(float,float);
};
static bool controller;
bool InterfaceManager::InterfaceManager_Has360Controller(){ return controller; }
static InterfaceManager* current;
InterfaceManager* InterfaceManager_GetSingleton(){ return current; }
'''

CASES = r'''
int main() {
    InterfaceManager ui{};
    TileImage tile;
    ui.pCursor = &tile;
    ui.uiCurrentMode = 0x102;
    auto& flags = tile.nodes[3].m_uFlags;
    flags = 0xdeadbeef;
    tile.nodes[0].m_kLocal.m_Translate.y = 42;
    Interface_SetCursorPos(.25f,.75f);
    current = &ui;
    Interface_SetCursorPos(.25f,.75f);
    assert(!tile.reads);
    ui.bStateFlag0 = true;
    Interface_SetCursorPos(.25f,.75f);
    auto& local = tile.nodes[1].m_kLocal.m_Translate;
    auto& target = ui.kCursorPos038;
    assert(local.x == -320 && local.y == 42 && local.z == -240);
    assert(target.x == 161.5f && target.y == -1 && target.z == 360);
    assert(tile.nodes[2].updates == 1 && tile.reads == 4);
    assert(ui.bHasMouseMoved && tile.shows == 1 && flags == 0xdeadbeee);
    tile.nodes[3].SetAppCulled(true);
    assert(flags == 0xdeadbeef);

    // A repeated position still refreshes the node, but not depth or visibility.
    tile.reads = 0;
    ui.bHasMouseMoved = false;
    Interface_SetCursorPos(.25f,.75f);
    assert(tile.reads == 3 && tile.nodes[2].updates == 2 && !ui.bHasMouseMoved);
    assert(tile.depthReads == 1 && tile.shows == 1 && flags == 0xdeadbeef);
    tile.reads = 0;
    target.x = 100;
    target.z = -40;
    Interface_SetCursorPos(.25f,.75f);
    assert(target.x == 370 && target.y == -1 && target.z == 260);
    assert(tile.depthReads == 2 && ui.bHasMouseMoved && tile.shows == 1);

    controller = true;
    tile.reads = 0;
    ui.bHasMouseMoved = false;
    Interface_SetCursorPos(.5f,.75f);
    assert(!ui.bHasMouseMoved && tile.shows == 1 && tile.depthReads == 3);
    assert(target.x == 321.5f && target.z == 360);
    tile.reads = 0;
    ui.byte07D = 1;
    Interface_SetCursorPos(.5f, .25f);
    assert(ui.bHasMouseMoved && tile.shows == 2 && flags == 0xdeadbeee);
    tile.reads = 0;
    ui.uiCurrentMode = 1;
    ui.bHasMouseMoved = false;
    Interface_SetCursorPos(.75f, .25f);
    assert(ui.bHasMouseMoved && tile.shows == 2 && tile.reads == 3);
}
'''


def run():
    tile = source('src/bsmenu/tile3d.cpp')
    check('cursor_position', '\n'.join([
        SETUP,
        method(tile, 'inline void NiAVObject::SetBit(bool val,'),
        method(tile, 'void NiAVObject::SetAppCulled(bool val)'),
        method(source(AV), 'void NiAVObject::NiAVObject_SetTranslate(const NiPoint3& position)'),
        method(source('src/fallout_shared/modelloader.cpp'),
               'NiPoint3& NiAVObject::GetTranslate_0043c490()'),
        method(source('src/gamebryo2.2/corelibs/nianimation/nitransforminterpolator.cpp'),
               'bool NiPoint3::operator!=(const NiPoint3& p)'),
        '#include "fnv_win32_cursor_position.inl"',
        method(source(UI), 'void Interface_SetCursorPos(float afX, float afY)'),
        CASES,
    ]))


if __name__ == '__main__':
    run()
