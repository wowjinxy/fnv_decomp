"""Run the PC menu factory decisions and SPECIAL callback loop in isolation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_book_instances import BOOK, BOOK_FACTORY, VIGOR_FACTORY
from x86_curve_owners import definition


def run():
    vigor, book = source(VIGOR_FACTORY), source(BOOK_FACTORY)
    header = source('include/SPECIALBookMenu.h')
    arrays = '\n'.join(definition(header, '    struct ' + name) + ';'
                       for name in ('BkDisplayList :', 'BkButtonList :', 'BkGroup\n'))
    methods = '\n'.join((
        method(vigor, 'int LoveTesterMenu_GetClassStatic()'),
        method(book, 'int __cdecl SPECIALBookMenu_GetClassStatic()'),
        method(book, 'static bool HasBookTiles('),
        method(vigor, 'void __cdecl CreateLoveTesterMenu(int aiValue)'),
        method(book, 'extern "C" void SPECIALBookMenu_Create(int aiTotalPoints)'),
        method(source(BOOK), 'void SPECIALBookMenu::RefreshPage()'),
    ))
    for path, slot in ((BOOK, 'g_011daa9c'), ('src/fallout/interface/menus/lovetestermenu.cpp', 'g_011da2f4')):
        assert source(path).count(f'{slot} = nullptr;') == 1
    check('book_instances', r'''
#include <cassert>
#include <cstring>
#include <cstdarg>
#include "fnv_win32_book_menus.h"
#include "fnv_win32_trivial_array.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_book_cameras.h"
class NiCamera {
public:
    int refs = 0, releases = 0;
    NiPointer<NiCamera>* slot;
    void IncRefCount() { assert(slot->m_pObject == this); ++refs; }
    void DecRefCount() { assert(slot->m_pObject == this && refs == 1); --refs; ++releases; }
};
NiPointer<NiCamera> g_011da2f4, g_011daa9c;
NiCamera testerCamera{0, 0, &g_011da2f4};
NiCamera bookCamera{0, 0, &g_011daa9c};
struct BkDisplay { void (*m_cb)(void*); };
struct BkButton { void (*unused)(void*); void (*m_cb4)(void*); };
''' + arrays + r'''
LoveTesterMenu* DAT_011da2c8;
SPECIALBookMenu* DAT_011daa38;
static int stage, missing, kind;
struct TileMenu {};
struct Menu {
    int id;
    int pad[9];
    int GetClass() const { return id; }
    void SetTileMenu(TileMenu* p, bool flag) {
        assert(!DAT_011da2c8 && !DAT_011daa38 && p && !flag && stage++ == 0);
    }
    void SetMenuVisibility(bool flag) { assert(!flag && stage++ == 4); }
    TileMenu* GetTile() const { return nullptr; }
};
struct SPECIALBookMenu : Menu {
    int controls[8], pageIndex, limit;
    BkGroup m_groups[9];
    void InitBook() { assert(this == DAT_011daa38 && limit == 39 && stage++ == 1); }
    void* InitCamera() { assert(stage++ == 2); return &bookCamera; }
    void RefreshPage();
};
static_assert(offsetof(SPECIALBookMenu, controls) == 0x28);
struct LoveTesterMenu : Menu {
    int unk58;
    bool InitializeCollection(int* index) {
        assert(this == DAT_011da2c8 && stage == 1);
        *index = missing;
        return missing == 8;
    }
    void Setup() { assert(this == DAT_011da2c8 && unk58 == 39 && stage++ == 1); }
    void* InitCamera() { assert(stage++ == 2); return &testerCamera; }
};
Menu* current;
struct Tile;
Tile* loaded;
struct Tile {
    Tile* ReadFile(const char* path) {
        assert(strstr(path, kind ? "SPECIALBookMenu.xml" : "love_tester_menu.xml"));
        return loaded = new Tile;
    }
    Menu* GetMenu() { return current; }
    ~Tile() { if (this == loaded) { loaded = nullptr; if (stage == 2) ++stage; } }
};
struct UI { Tile* pMenuRoot; };
UI* InterfaceManager_GetSingleton() {
    static Tile root;
    static UI ui{&root};
    return &ui;
}
void FNV_Warning(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    assert(va_arg(args, int) == missing && stage++ == 1);
    va_end(args);
}
namespace fnv_007037e0 {
    void Interface_EmergencyCloseAllMenusAndBreakStuff() { assert(stage++ == 3); }
}
void HUDMainMenu_SetAutoDisplayObjectives(bool flag) { assert(flag && stage++ == 3); }
''' + methods + r'''
int main() {
    for (kind = 0; kind < 2; ++kind) {
        for (missing = 0; missing <= 8; ++missing) {
            SPECIALBookMenu special{};
            LoveTesterMenu tester{};
            special.id = 1060;
            tester.id = 1074;
            DAT_011daa38 = nullptr;
            DAT_011da2c8 = nullptr;
            stage = 0;
            if (kind) {
                current = &special;
                for (int i = 0; i < 8; ++i) special.controls[i] = i != missing;
                SPECIALBookMenu_Create(39);
                assert(DAT_011daa38 == &special && !DAT_011da2c8);
            } else {
                current = &tester;
                CreateLoveTesterMenu(39);
                assert(DAT_011da2c8 == &tester && !DAT_011daa38);
            }
            assert(stage == (missing == 8 ? 5 : 4));
            assert(bool(loaded) == (missing == 8));
            assert(testerCamera.refs == int(kind || missing == 8));
            assert(bookCamera.refs == int(kind && missing == 8));
            delete loaded;
        }
    }
    g_011da2f4 = &testerCamera;
    g_011daa9c = nullptr;
    g_011daa9c = nullptr;
    assert(bookCamera.releases == 1 && !bookCamera.refs && testerCamera.refs == 1);
    g_011daa9c = &bookCamera;
    g_011da2f4 = nullptr;
    assert(testerCamera.releases == 1 && !testerCamera.refs && bookCamera.refs == 1);
    g_011daa9c = nullptr;
    assert(bookCamera.releases == 2 && !bookCamera.refs);
    SPECIALBookMenu menu{};
    DAT_011daa38 = &menu;
    stage = 0;
    BkDisplay d{[](void*) { ++stage; DAT_011daa38->pageIndex = 8; }};
    BkButton b{nullptr, [](void*) { assert(stage++ == 1); }};
    BkDisplay* a[] = {&d};
    BkButton* c[] = {&b};
    menu.m_groups[0].displays = BkDisplayList{{nullptr, a, 1, 1}};
    menu.m_groups[8].buttons = BkButtonList{{nullptr, c, 1, 1}};
    menu.RefreshPage();
    menu.pageIndex = 9;
    menu.RefreshPage();
    assert(stage == 2);
}
''')


if __name__ == '__main__':
    run()
