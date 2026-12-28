"""Regular and 3D scene graph lifetime across recreate and shutdown."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_menu_roots import MAIN, MAIN_HEADER


def run():
    main = source(MAIN)
    check('menu_roots', r'''
#include <cassert>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_menu_roots.h"
static unsigned live;
class SceneGraph {
public:
    unsigned refs = 0;
    bool menu;
    SceneGraph(const char* name, bool isMenu, void* camera) : menu(isMenu)
    {
        assert(!camera && !strcmp(name, menu ? "Menu" : "3DMenu"));
        ++live;
    }
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); if (!--refs) { --live; delete this; } }
};
struct Main { static void CreateMenuRootNode3D(); };
NiPointer<SceneGraph> g_011dee84(0), g_011deca4(0);
#include "fnv_win32_menu_roots.inl"
''' + '\n'.join([
        method(main, 'void TESMain_CreateMenuRootNode()'),
        method(source(MAIN_HEADER), 'void Main::CreateMenuRootNode3D()'),
        next(l for l in main.splitlines() if l.startswith('void CreateMenuRootNode3D() {')),
    ]) + r'''
int main()
{
    for (int i = 0; i != 3; ++i)
    {
        assert(!TESMain_GetMenuRoot() && !TESMain_Get3DMenuRoot());
        TESMain_CreateMenuRootNode();
        CreateMenuRootNode3D();
        SceneGraph* regular = TESMain_GetMenuRoot();
        SceneGraph* other = TESMain_Get3DMenuRoot();
        assert(live == 2 && regular != other && regular->menu && !other->menu);
        assert(regular->refs == 1 && other->refs == 1);
        NiPointer<SceneGraph> retained(regular);
        InterfaceSceneGraph_Destroy();
        assert(!TESMain_GetMenuRoot() && other == TESMain_Get3DMenuRoot());
        assert(regular->refs == 1 && live == 2);
        Interface3DSceneGraph_Destroy();
        Interface3DSceneGraph_Destroy();
        assert(!TESMain_Get3DMenuRoot() && live == 1);
    }
    assert(!live);
    Main::CreateMenuRootNode3D();
    g_011dee84 = g_011deca4;
    assert(live == 1 && TESMain_GetMenuRoot()->refs == 2);
    Interface3DSceneGraph_Destroy();
    assert(live == 1 && TESMain_GetMenuRoot()->refs == 1);
    InterfaceSceneGraph_Destroy();
    assert(!live);
}
''', headers=('include/NiPointer.h',))


if __name__ == '__main__':
    run()
