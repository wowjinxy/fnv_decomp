"""Win32 disabled navmesh portals and 00480DB0 embedded equipment models."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    nav = source('src/fallout_shared/pathfinding/navmesh.cpp')
    assert 'ProxyX' not in nav and 'NavMeshInfoProxy' not in nav
    check('nav_portals', '\n'.join([
        '#include <cassert>\n#include "NavMeshInfo.h"\n#include "fnv_combat_array.inl"',
        method(nav, 'bool NavMeshInfo::NavMeshInfo_GetDisabled() const'),
        method(nav, 'bool NavMeshInfo::BorrowNavMesh('),
        method(nav, 'struct EInfoX\n') + ';', GRAPH,
        method(nav, 'bool NavMesh::FindAdjacentEdge('), PORTALS,
    ]), headers=['include/NavMeshInfo.h', 'include/BSSimpleArray.h'], native_allocator=True)
    model = source('src/fallout_shared/modelloader.cpp')
    check('biped_models', '\n'.join([
        MODELS,
        method(source('src/fallout_shared/tesform.cpp'), 'ENUM_FORM_ID TESForm::GetFormType() const'),
        *(method(model, 'TESBipedModelForm* TESBipedModelForm::GetFormAsBipedModel(' + arg)
          for arg in ('const TESForm*', 'TESForm*', 'TESBoundObject*')),
        MODEL_TEST,
    ]))


GRAPH = r'''
NavMeshInfo::NavMeshInfo() = default;
NavMeshInfo::~NavMeshInfo() = default;
struct NavMeshTriangle {
    bool IsEdgeConnected(int) { return true; }
    bool IsEdgeFlagSet(int i) { return i == flag; }
    unsigned short GetEdgeExtraInfo_0068f2c0(int) { assert(false); return 0; }
    int flag;
};
class NavMesh {
public:
    NavMeshInfo info;
    EInfoX portal;
    NavMeshTriangle triangle;
    int reads = 0;
    unsigned NavMesh_GetTriangleCount() { return 1; }
    NavMeshTriangle* GetTriangle(unsigned i) { assert(i == 0); ++reads; return &triangle; }
    EInfoX* GetEdgeInfo(unsigned i, int edge) { assert(!i && triangle.flag == edge); return &portal; }
    const NavMeshInfo* GetNavMeshInfo_0068efb0() { return &info; }
    bool FindAdjacentEdge(unsigned short, int, NavMesh**, unsigned short*, int*);
};
'''

PORTALS = r'''
int main() {
    static_assert(offsetof(NavMeshInfo, pNavMesh) == 0x54 && offsetof(NavMeshInfo, uiFlags) == 8);
    NavMesh a, b;
    a.triangle.flag = 1;
    b.triangle.flag = 2;
    a.portal = {0, &b.info, 0, 0};
    b.portal = {0, &a.info, 0, 0};
    b.info.NavMeshID = b.info.ParentSpaceID = ~0u;
    b.info.iCellKey = -1;
    for (unsigned i = 0; i < 256; ++i) {
        b.info.uiFlags = 0xffffff00u | i;
        bool disabled = (i & 16) != 0;
        assert(b.info.NavMeshInfo_GetDisabled() == disabled);
        for (int loaded = 0; loaded != 2; ++loaded) {
            b.info.pNavMesh = loaded ? &b : nullptr;
            NavMesh* out = &a;
            bool found = loaded && !disabled;
            assert(b.info.BorrowNavMesh(&out) == found);
            assert(out == (found ? &b : nullptr));
            out = &a;
            unsigned short tri = 77;
            int edge = 88;
            b.reads = 0;
            assert(a.FindAdjacentEdge(0, 1, &out, &tri, &edge) == found);
            if (found) assert(out == &b && tri == 0 && edge == 2 && b.reads == 1);
            else assert(out == &a && tri == 77 && edge == 88 && !b.reads);
            assert(b.info.pNavMesh == (loaded ? &b : nullptr));
        }
    }
}
'''


MODELS = r'''
#include <cassert>
#include "ENUM_FORM_ID.h"
struct TESForm {
    unsigned marker;
    unsigned char cFormType;
    ENUM_FORM_ID GetFormType() const;
};
struct TESBoundObject : TESForm {};
struct TESBipedModelForm {
    unsigned guard;
    static TESBipedModelForm* GetFormAsBipedModel(const TESForm*);
    static TESBipedModelForm* GetFormAsBipedModel(TESForm*);
    static TESBipedModelForm* GetFormAsBipedModel(TESBoundObject*);
};
// Check the two base adjustments using distinct, correctly typed objects.
struct ArmorBase : TESBoundObject { char pad[0x70 - sizeof(TESBoundObject)]; };
struct ClothesBase : TESBoundObject { char pad[0x68 - sizeof(TESBoundObject)]; };
struct TESObjectARMO : ArmorBase, TESBipedModelForm {};
struct TESObjectARMA : TESObjectARMO {};
struct TESObjectCLOT : ClothesBase, TESBipedModelForm {};
'''

MODEL_TEST = r'''
int main() {
    using B = TESBipedModelForm;
    assert(!B::GetFormAsBipedModel(static_cast<TESForm*>(nullptr)));
    assert(!B::GetFormAsBipedModel(static_cast<TESBoundObject*>(nullptr)));
    TESObjectARMO armor{};
    TESObjectARMA addon{};
    TESObjectCLOT clothes{};
    TESBoundObject other{};
    for (int id = 0; id != 256; ++id) {
        TESBoundObject* item = &other;
        B* biped = nullptr;
        switch (id) {
        case 0x18: item = &armor; biped = &armor; break;
        case 0x1a: item = &clothes; biped = &clothes; break;
        case 0x60: item = &addon; biped = &addon; break;
        }
        item->cFormType = static_cast<unsigned char>(id);
        assert(B::GetFormAsBipedModel(item) == biped);
        assert(B::GetFormAsBipedModel(static_cast<TESForm*>(item)) == biped);
        if (biped)
            assert(reinterpret_cast<char*>(biped) - reinterpret_cast<char*>(item) == (id == 26 ? 0x68 : 0x70));
    }
}
'''


if __name__ == '__main__':
    run()
