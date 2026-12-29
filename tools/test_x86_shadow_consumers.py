"""PC B5EF90 / B5D040: owning light removal, plus portal queue order."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shadow_consumers import LIGHT, PORTAL, SHADER


def run():
    shader, light, portal = map(source, (SHADER, LIGHT, PORTAL))
    start = shader.index('namespace fnv_00b5d040 {')
    end = shader.index('}  // namespace fnv_00b5d040', start)
    check('shadow_unlink', '\n'.join([
        SETUP, LIGHT_TYPES, '#include "fnv_win32_shadow_unlink.inl"',
        shader[start:end + 1], method(light, 'void __fastcall RemoveQueuedShadowLight('), LIGHT_TEST]))
    part = portal.index('#include "fnv_win32_shadow_entries.inl"')
    body = portal.index('void __fastcall ProcessPortalQueues(', part)
    check('portal_queues', '\n'.join([
        SETUP, PORTAL_TYPES, portal[part:body], method(portal, 'void __fastcall ProcessPortalQueues('), PORTAL_TEST]))


SETUP = r'''
#include <cassert>
#include "fnv_native_pointer_pool.inl"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "fnv_win32_shadow_dispatch.h"
NiTPointerAllocator<unsigned> pool;
struct NiRefObject {
    unsigned refs = 1;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 1); --refs; }
};
'''

LIGHT_TYPES = r'''
#include "fnv_win32_shadow_queue.h"
struct ShadowList { ShadowListItem *head, *tail; unsigned count; };
class ShadowSceneNode {
public:
    char pad[0xb4];
    ShadowList lLightList, lShadowLightList;
    char pad2[0x1e0 - 0xcc];
    BSPortalGraph* pBSPortalGraph;
};
class BSPortalGraph { public: unsigned pad[10], count; };
class ShadowSceneLight : public NiRefObject {
public:
    char pad[0xec - 4];
    bool bCastShadow;
    char pad2[0x240 - 0xed - 16];
    struct { void* pBuffer; unsigned iSize; } kMultiboundRooms, kPortals;
    BSPortalGraph* pPortalGraph;
};
'''

LIGHT_TEST = r'''
using namespace fnv_00b5d040;
static int removed;
int __cdecl fnv_00b5d040::Object_ComputeValue_00b5a980(int*, int*) { assert(false); return 0; }
int Container_b5a::Find(void* value, int start, int(__cdecl*)(int*, int*)) {
    assert(start == 0 && count == 1);
    return data[0] == *static_cast<ShadowSceneLight**>(value) ? 0 : -1;
}
void Container_b5a::RemoveAt(unsigned i, bool release) {
    assert(!i && release && count == 1);
    --count;
    ++removed;
}
static ShadowListItem* add(ShadowList& list, ShadowSceneLight* light) {
    auto* n = ::new (pool.Allocate()) ShadowListItem{nullptr,list.tail,light};
    if (light) light->IncRefCount();
    if (list.tail) list.tail->next = n;
    else list.head = n;
    list.tail = n;
    ++list.count;
    return n;
}
int main() {
    ShadowSceneNode scene{};
    ShadowSceneLight a{}, b{}, c{}, shadow{};
    shadow.bCastShadow = true;
    BSPortalGraph graph{{},1};
    scene.pBSPortalGraph = &graph;
    auto& list = scene.lLightList;
    auto* head = add(list,&a);
    auto* second = add(list,&b);
    auto* third = add(list,&b);
    auto* tail = add(list,&c);
    auto* other = add(scene.lShadowLightList,&shadow);
    auto erase = [&](ShadowSceneLight* p) { RemoveQueuedShadowLight(&scene, 0, p); };
    erase(&b);
    assert(list.count == 3 && head->next == third && third->prev == head && b.refs == 2);
    assert(list.head == head && list.tail == tail && scene.lShadowLightList.head == other);
    assert(FormPointerPool().free == reinterpret_cast<PointerPool::Link*>(second));
    erase(&c);
    assert(list.tail == third && !third->next && c.refs == 1);
    erase(&c);
    assert(list.count == 2 && c.refs == 1);
    erase(&a);
    assert(list.head == third && !third->prev && a.refs == 1);
    erase(&b);
    assert(!list.head && !list.tail && !list.count && b.refs == 1 && !removed);

    shadow.pPortalGraph = &graph;
    Item1 room{};
    Item2 portal{};
    SubItem sub{};
    void* objects[] = {&shadow};
    room.container.data = sub.container.data = objects;
    room.container.count = sub.container.count = 1;
    portal.subItem = &sub;
    Item1* rooms[] = {nullptr, &room};
    Item2* portals[] = {&portal};
    shadow.kMultiboundRooms = {rooms,2};
    shadow.kPortals = {portals,1};
    erase(&shadow);
    assert(!scene.lShadowLightList.count && shadow.refs == 1 && removed == 2);
    erase(&shadow);
    assert(shadow.refs == 1 && removed == 2);
    auto* pos = add(list,&a);
    auto* next = add(list,&b);
    {
        auto result = UnlinkShadowEntry(list,pos);
        assert(pos == next && result.m_pObject == &a && a.refs == 2);
    }
    assert(a.refs == 1);
    UnlinkShadowEntry(list,pos);
    assert(!pos && !list.count && b.refs == 1);
}
'''

PORTAL_TYPES = r'''
#include <Windows.h>
#include "NiTListItem.h"
#include "NiTPointerList.h"
class NiAVObject : public NiRefObject {};
'''

PORTAL_TEST = r'''
CRITICAL_SECTION DAT_01203328;
NiTPointerList<NiPointer<NiAVObject>>::~NiTPointerList() { assert(!m_pkHead); }
NiAVObject child;
int step;
void SpawnedObject::BSPortalGraph_AttachQAlwaysRenderChild(void* p) {
    assert(DAT_01203328.RecursionCount == 1 && p == &child && ++step == 1 && child.refs == 3);
}
void SpawnedObject::BSPortalGraph_DetachQAlwaysRenderChild(void* p) {
    assert(DAT_01203328.RecursionCount == 1 && p == &child && ++step == 2 && child.refs == 2);
    assert(!m_50.m_pkHead && !m_50.m_pkTail && !m_50.m_kItemCount.m_uiCount);
}
int main() {
    InitializeCriticalSection(&DAT_01203328);
    SpawnedObject graph{};
    for (auto* list : {&graph.m_50, &graph.m_5c}) {
        auto* n = ::new (pool.Allocate()) SpawnNode{};
        auto* empty = ::new (pool.Allocate()) SpawnNode{};
        empty->m_pkNext = n;
        n->m_pkPrev = empty;
        n->m_element = &child;
        list->m_pkHead = empty;
        list->m_pkTail = n;
        list->m_kItemCount.m_uiCount = 2;
    }
    for (int i = 0; i < 2; ++i) {
        ProcessPortalQueues(reinterpret_cast<BSPortalGraph*>(&graph));
        assert(!graph.m_5c.m_pkHead && !graph.m_5c.m_pkTail && !graph.m_5c.m_kItemCount.m_uiCount);
        assert(!DAT_01203328.RecursionCount && step == 2 && child.refs == 1);
    }
    DeleteCriticalSection(&DAT_01203328);
}
'''


if __name__ == '__main__':
    run()
