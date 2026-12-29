"""Run both PC 00E74D40 list layouts with the production shared pointer pool."""

from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    scene = source('src/bsshader/shadowscenenode.cpp')
    header = source('include/ShadowSceneNode.h')
    assert 'RemoveShadowList' not in scene
    assert scene.count('lShadowLightList.RemoveAll();') == 3
    for queue in ('lLightQueueAdd', 'lLightQueueRemove', 'lLightQueueUpdate',
                  'lObjectQueueUpdate', 'lObjectQueueUpdateActiveOnly'):
        assert f'self->{queue}.RemoveAll();' in scene
    check('shadow_lists', '\n'.join([
        SETUP, header[header.index('struct ShadowListItem;'):header.index('// pdb: class BSCompoundFrustum')],
        scene[scene.index('inline ShadowList::ShadowList()'):scene.index('inline BSCompoundFrustum::~')],
        scene[scene.index('#include "fnv_win32_shadow_queue.h"'):scene.index('struct ShadowLightFlags\n')],
        '#include "fnv_win32_shadow_geometry.inl"', TEST]))


SETUP = r'''
#include <cassert>
#include "fnv_native_pointer_pool.inl"
#include "NiTListItem.h"
#include "NiTPointerList.h"

NiTPointerAllocator<unsigned> pool;
static void* duringRelease;
struct NiRefObject {
    unsigned refs = 1;
    void* slot = nullptr;
    void DecRefCount() {
        assert(refs);
        if (!--refs) {
            // Reentrant allocation must not observe the node being released.
            assert(!duringRelease);
            duringRelease = pool.Allocate();
            assert(duringRelease != slot);
        }
    }
};
struct ShadowSceneLight : NiRefObject {};
struct NiAVObject : NiRefObject { void DecRefCount() = delete; };
struct NiTriBasedGeom : NiAVObject {};
template<class T> class NiPointer { public: T* m_pObject; };
'''

TEST = r'''
template<class T, class List> void destructorTest() {
    T shared;
    shared.refs = 2;
    using Node = NiTListItem<NiPointer<T>>;
    auto* entry = new(pool.Allocate()) Node{nullptr,nullptr,{&shared}};
    {
        List list;
        list.m_pkHead = list.m_pkTail = entry;
        list.m_kItemCount.m_uiCount = 1;
    }
    assert(shared.refs == 1);
    assert(pool.Allocate() == entry);
    auto* other = pool.Allocate();
    assert(other != entry);
    pool.Deallocate(other);
    pool.Deallocate(entry);
}

template<class T> void queueTest() {
    ShadowSceneList<T> queue;
    T shared;
    shared.refs = 2;
    using Node = NiTListItem<NiPointer<T>>;
    auto* entry = new(pool.Allocate()) Node{nullptr,nullptr,{&shared}};
    queue.m_pkHead = queue.m_pkTail = entry;
    queue.m_kItemCount.m_uiCount = 1;
    queue.RemoveAll();
    queue.RemoveAll();
    assert(shared.refs == 1 && !queue.m_pkHead && !queue.m_pkTail);
    assert(!queue.m_kItemCount.m_uiCount);
    assert(pool.Allocate() == entry);
    pool.Deallocate(entry);
}
int main() {
    ShadowList list;
    ShadowSceneLight last, shared;
    shared.refs = 2;
    auto* first = new(pool.Allocate()) ShadowListItem{nullptr,nullptr,&last};
    auto* hole = new(pool.Allocate()) ShadowListItem{nullptr,first,nullptr};
    auto* tail = new(pool.Allocate()) ShadowListItem{nullptr,hole,&shared};
    last.slot = first;
    first->next = hole;
    hole->next = tail;
    list.head = first;
    list.tail = tail;
    list.count = 3;
    list.RemoveAll();
    list.RemoveAll();
    assert(!last.refs && shared.refs == 1 && duringRelease);
    assert(!list.head && !list.tail && !list.count);
    assert(pool.Allocate() == tail);
    assert(pool.Allocate() == hole);
    assert(pool.Allocate() == first);
    pool.Deallocate(duringRelease);
    pool.Deallocate(first);
    pool.Deallocate(hole);
    pool.Deallocate(tail);
    queueTest<ShadowSceneLight>();
    queueTest<NiAVObject>();
    destructorTest<ShadowSceneLight, ShadowSceneList<ShadowSceneLight>>();
    destructorTest<NiAVObject, ShadowSceneList<NiAVObject>>();
    destructorTest<NiAVObject, NiTPointerList<NiPointer<NiAVObject>>>();
    destructorTest<NiTriBasedGeom, NiTPointerList<NiPointer<NiTriBasedGeom>>>();
}
'''


if __name__ == '__main__':
    run()
