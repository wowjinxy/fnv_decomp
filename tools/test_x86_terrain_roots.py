"""Win32 LOD root allocation, borrowed reads and distinct shutdown slots."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_terrain_roots import MAIN, TERRAIN


def run():
    main = source(MAIN)
    terrain = source(TERRAIN)
    check('terrain_roots', r'''
#include <cassert>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_terrain_roots.h"
static unsigned count, released;
class NiAVObject {};
class NiNode : public NiAVObject {
public:
    unsigned refs = 0, id = ++count, children = 0;
    NiAVObject* attached[2] = {};
    char pad[0xac - 20];
    NiNode(unsigned short capacity) { assert(capacity == 0); }
    void IncRefCount() { ++refs; }
    void DecRefCount() {
        assert(refs);
        if (!--refs) {
            released = released * 10 + id;
            delete this;
        }
    }
    void AttachChildInAvailableSlot(NiAVObject* child, bool first) {
        assert(first && child && children < 2);
        attached[children++] = child;
    }
};
NiPointer<NiNode> g_011d86bc, g_011d86a8, g_011d8690;
struct BGSTerrainManager {
    NiNode* GetTreeNode();
    NiNode* GetLODLandRoot();
    NiNode* GetLODObjectRoot();
};
#include "fnv_win32_terrain_roots.inl"
''' + '\n'.join([
        method(main, 'void BGSTerrainManager_SetTreeNode(NiNode* apTreeNode)'),
        method(main, 'void BGSTerrainManager_FreeLODNodes()'),
        terrain[terrain.index('// 004EA9A0/C0/E0'):],
    ]) + r'''
int main()
{
    BGSTerrainManager mgr;
    NiPointer<NiNode> parent;
    AttachTerrainRoots(parent);
    assert(!count && !mgr.GetTreeNode() && !mgr.GetLODLandRoot() && !mgr.GetLODObjectRoot());
    parent = new NiNode(0);
    AttachTerrainRoots(parent);
    AttachTerrainRoots(parent);
    assert(count == 3 && parent->children == 2);
    assert(mgr.GetLODLandRoot() == parent->attached[0]);
    assert(mgr.GetLODObjectRoot() == parent->attached[1]);
    BGSTerrainManager_SetTreeNode(new NiNode(0));
    assert(mgr.GetTreeNode()->id == 4 && mgr.GetTreeNode()->refs == 1);
    assert(mgr.GetLODLandRoot()->refs == 1 && mgr.GetLODObjectRoot()->refs == 1);
    BGSTerrainManager_FreeLODNodes();
    BGSTerrainManager_FreeLODNodes();
    assert(released == 423 && !mgr.GetLODLandRoot() && !mgr.GetLODObjectRoot() && !mgr.GetTreeNode());
    g_011d86a8 = parent;
    g_011d8690 = parent;
    BGSTerrainManager_SetTreeNode(parent);
    assert(parent->refs == 4);
    BGSTerrainManager_FreeLODNodes();
    assert(parent->refs == 1 && released == 423);
    parent = nullptr;
    assert(released == 4231);
}
''', headers=('include/NiPointer.h',))


if __name__ == '__main__':
    run()
