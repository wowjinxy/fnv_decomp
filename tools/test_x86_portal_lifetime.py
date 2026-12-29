"""Win32 PC portal graph ownership and reference walk under the cell lock."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_portal_lifetime import GRAPH, WORLD


def run():
    graph = source(GRAPH)
    node = (ROOT / 'tools/x64/fnv_native_node.inl').read_text()
    child = node[node.index('template<> ChildArrayBase::NiTArray'):node.index('NiNode::NiNode')]
    geometry = (ROOT / 'tools/x64/fnv_win32_shadow_geometry.inl').read_text()
    queue = method(geometry, 'template<> void NiTPointerListBase<NiTPointerAllocator<unsigned>, NiPointer<NiAVObject>>::RemoveAll()')
    destroy = next(line for line in geometry.splitlines() if line.startswith('NiTPointerList<NiPointer<NiAVObject>>::~'))
    check('portal_lifetime', '\n'.join((
        TYPES, child, graph[graph.index('class BSPortal;'):],
        '#include "fnv_win32_portal_graph.inl"', queue, destroy, SCENE,
        method(source(WORLD), 'BSPortalGraph* TESWorldSpace::PeekPortalGraph()'),
        '#include "fnv_win32_clear_reference.inl"', TEST)),
        headers=('include/NiPointer.h', 'include/NiRefObject.h', 'include/NiTPointerList.h',
                 'include/NiTPointerListBase.h', 'include/NiTListItem.h', 'include/NiTObjectArray.h',
                 'include/NiTArray.h', 'include/BSSimpleArray.h'), native_allocator=True)


TYPES = r'''
#include <cassert>
#include <cstdlib>
#include <intrin.h>
#include <string>
#include "fnv_native_allocator.h"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_pointer_pool.inl"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "NiTPointerList.h"
#include "NiTObjectArray.h"
#include "BSSimpleArray.h"

void* __cdecl FormHeap_Allocate(unsigned n) { return FnvMemory::Allocate(n); }
void __cdecl FormHeapFreeAndLog_00401030(void* p) { FnvMemory::Free(p); }
void* __cdecl Reallocate(void* p, unsigned n) { return FnvMemory::Reallocate(p, n); }

static std::string events;
class BSFadeNode;
class NiAVObject : public NiRefObject {
public:
    char tag = 0;
    ~NiAVObject() override { if (tag) events += tag; }
    virtual BSFadeNode* IsFadeNode() const { return nullptr; }
};
class NiNode : public NiAVObject {};
class BSOcclusionPlane {};
using ChildPointer = NiPointer<NiAVObject>;
using ChildArrayBase = NiTArray<ChildPointer, NiTNewInterface<ChildPointer>>;
'''

SCENE = r'''
static bool locked;
class ShadowSceneNode {
public:
    char before[0x1e0];
    BSPortalGraph* pBSPortalGraph;
} scene;
ShadowSceneNode* DAT_011f91c8[]{&scene,nullptr,nullptr,nullptr};
namespace fnv_00b5ddf0 {
struct LocalContext;
void __fastcall SetPortalGraph(ShadowSceneNode* self, int, LocalContext* graph) {
    assert(locked && self == &scene && !graph && self->pBSPortalGraph->GetRefCount() == 1);
    events += 'G';
    self->pBSPortalGraph = nullptr;
}
}
class BSFadeNode : public NiNode {
public:
    char gap[0xb4 - sizeof(NiNode)];
    float fLastFade = 1, fCurrentFade = 2;
    unsigned flags = 0x4401;
    BSFadeNode* IsFadeNode() const override { return const_cast<BSFadeNode*>(this); }
    void SetBit(bool b, unsigned mask) {
        assert(!b && mask == 0x4000 && !fLastFade && !fCurrentFade);
        flags &= ~mask;
        events += 'F';
    }
};
class TESObjectREFR;
struct Entry { TESObjectREFR* m_item; Entry* m_pkNext; };
class TESObjectREFR {
public:
    NiAVObject* node;
    Entry* unlink;
    char id;
    NiAVObject* Get3D() { assert(locked); return node; }
    void Set3D(NiNode* value, bool test) {
        assert(locked && !value && !test);
        if (unlink) unlink->m_pkNext = nullptr;
        events += id;
    }
};
TESObjectREFR* _g_thePlayer;
class TESWorldSpace {
public:
    struct { void* node; } spPortalGraph;
    BSPortalGraph* PeekPortalGraph();
    void ClearPortalGraph();
};
class TESObjectCELL {
public:
    char prefix[0x6c];
    Entry references;
    char gap[0xa0-0x74];
    BSPortalGraph* portalGraph;
    TESWorldSpace* world;
    bool IsInterior() { return !world; }
    TESWorldSpace* GetParentWorldSpace() { return world; }
    void CellRefLockEnter() { assert(!locked); locked=true; events+='L'; }
    void CellRefLockLeave() { assert(locked); locked=false; events+='U'; }
    void ClearReference3D();
    void ClearPortalGraph();
};
'''

TEST = r'''
template<class T, class L, class V>
void entry(L& list, V* value) {
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    auto* p = ::new (NiTPointerAllocator<unsigned>().Allocate()) NiTListItem<T>{};
    p->m_element = value;
    list.m_pkHead = list.m_pkTail = p;
    list.m_kItemCount.m_uiCount = 1;
}
NiNode* tagged(char tag) {
    NiNode* p = new NiNode;
    p->tag = tag;
    return p;
}
struct Watch : BSPortalGraph {
    void** owner;
    ~Watch() override {
        assert(*owner == this && scene.pBSPortalGraph != this);
        events += 'D';
    }
};
int main() {
  {
    TESObjectCELL a{}, b{};
    TESWorldSpace world{};
    auto* g = new Watch;
    assert(g->alwaysRender.m_usGrowBy==1 && !g->alwaysRender.m_pBase);
    assert(!g->unbound.pBuffer && !g->unbound.iSize && !g->unbound.SimpleArrayStorage);
    assert(&g->GetOccluderList()==&g->occluders);
    entry<BSOcclusionPlane*>(g->occluders, reinterpret_cast<BSOcclusionPlane*>(1));
    entry<BSPortal*>(g->portals, reinterpret_cast<BSPortal*>(2));
    entry<NiPointer<NiRefObject>>(g->rooms, tagged('r'));
    entry<NiPointer<NiRefObject>>(g->accumulatedRooms, tagged('a'));
    g->roomRoot = tagged('t');
    g->portalRoot = tagged('p');
    g->alwaysRender.m_pBase = new ChildPointer[2];
    g->alwaysRender.m_usMaxSize = g->alwaysRender.m_usSize = 2;
    g->alwaysRender.m_usESize = 1;
    g->alwaysRender.m_pBase[1] = tagged('c');
    entry<ChildPointer>(g->attach, tagged('i'));
    entry<ChildPointer>(g->detach, tagged('o'));
    g->unbound.pBuffer = g->unbound._Allocate(3);
    g->unbound.SimpleArrayStorage=3;
    g->unbound.iSize=2;
    ::new (g->unbound.pBuffer) UnboundNode(tagged('1'));
    ::new (g->unbound.pBuffer+1) UnboundNode(tagged('2'));
    g->owner=&world.spPortalGraph.node;
    world.spPortalGraph.node=a.portalGraph=b.portalGraph=scene.pBSPortalGraph=g;
    g->IncRefCount(); g->IncRefCount(); g->IncRefCount();
    a.world=b.world=&world;
    a.ClearReference3D();
    assert(events=="LU" && !a.portalGraph && scene.pBSPortalGraph==g && g->GetRefCount()==2);
    events.clear();
    b.ClearReference3D();
    assert(events=="LGDrctp12oiaU" && !b.portalGraph && !scene.pBSPortalGraph && !world.PeekPortalGraph());
    assert(NiRefObject::ms_lObjectCount==0);
    TESObjectCELL interior{};
    BSFadeNode fade;
    NiNode plain;
    TESObjectREFR player{&fade,nullptr,'P'}, first{&fade,&interior.references,'A'},
        second{nullptr,nullptr,'B'}, third{&plain,nullptr,'C'};
    _g_thePlayer = &player;
    Entry end{&third,nullptr}, next{&second,&end}, skip{&player,&next}, hole{nullptr,&skip};
    interior.references={&first,&hole};
    auto* inside=new BSPortalGraph;
    inside->IncRefCount();
    scene.pBSPortalGraph=interior.portalGraph=inside;
    events.clear();
    interior.ClearReference3D();
    assert(events=="LGFABCU" && !locked && !interior.portalGraph && !scene.pBSPortalGraph);
    assert(fade.flags==0x401 && !fade.fLastFade && !fade.fCurrentFade);
    events.clear();
    TESObjectCELL unrelated{};
    unrelated.portalGraph=new BSPortalGraph;
    unrelated.portalGraph->IncRefCount();
    BSPortalGraph untouched;
    scene.pBSPortalGraph=&untouched;
    unrelated.ClearReference3D();
    assert(events=="LU" && scene.pBSPortalGraph==&untouched);
    scene.pBSPortalGraph=nullptr;
  }
  assert(!NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    run()
