"""Win32 queued shadow references, real recursive locks and shared pointer pool."""

from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_shadow_queue import SHADER, INTERFACE


def run():
    scene = source(SHADER)
    proc = source(INTERFACE)
    magic = source('src/fallout_shared/extradatalist_o2_variant.cpp')
    header = source('include/ShadowSceneNode.h')
    for unit in (scene, proc, magic):
        for stale in ('DAT_011f9ea0', 'DAT_011f9ec0', 'DAT_011f9ec4', 'NewListItemB5D',
                      'g_kMultiBoundLockB5D', 'ReleaseBoundB5E', 'AddBound('):
            assert stale not in unit
    # Both lock A then C, but the portal path releases A before C.
    for unit, first in ((method(scene, 'void __fastcall SetPortalGraph('), 'Light'),
                        (method(proc, 'void Owner::ShadowSceneNode_ProcessQueuedLights()'), 'Object')):
        assert unit.index('g_shadowLightQueueLock.Lock(') < unit.index('g_shadowObjectQueueLock.Lock(')
        releases = [s.strip() for s in unit.splitlines() if 'QueueLock.Unlock()' in s]
        assert len(releases) == 2 and releases[0] == f'g_shadow{first}QueueLock.Unlock();'
    check('shadow_queue', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)), SETUP,
        header[header.index('struct ShadowListItem;'):header.index('// pdb: class BSCompoundFrustum')],
        scene[scene.index('inline ShadowList::ShadowList()'):scene.index('inline BSCompoundFrustum::~')],
        scene[scene.index('#include "fnv_win32_shadow_queue.h"'):scene.index('struct ShadowLightFlags\n')],
        '#include "fnv_win32_shadow_geometry.inl"', SCENE,
        '#include "fnv_win32_shadow_queue.inl"',
        scene[scene.index('template <class TAlloc, class T> inline T& NiTPointerListBase<TAlloc, T>::GetNext('):
              scene.index('inline ShadowList::ShadowList()')],
        method(scene, 'void __fastcall RemoveLightByOwner('),
        method(scene, 'void __fastcall RemoveLightObjects(ShadowSceneNode* self'),
        method(magic, 'void FnvRemoveMagicLight(ShadowSceneNode* shadow'), TEST]))


SETUP = r'''
#include "fnv_native_pointer_pool.inl"
#include "NiTListItem.h"
#include "NiTPointerList.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
struct NiRefObject {
    unsigned refs = 1, additions = 0, releases = 0;
    void IncRefCount() { ++additions; ++refs; }
    void DecRefCount() { assert(refs > 1); ++releases; --refs; }
};
class NiAVObject : public NiRefObject {};
class NiTriBasedGeom : public NiAVObject {};
class NiPointLight : public NiAVObject {};
class ShadowSceneLight : public NiRefObject {
public:
    struct { NiPointLight* m_pObject; } spLight;
    unsigned char pad[0x128 - sizeof(NiRefObject) - 4];
    struct { NiAVObject* m_pObject; } spShadowScene;
};
'''

SCENE = r'''
class ShadowSceneNode {
public:
    unsigned char prefix[0xb4];
    ShadowList lLightList, lShadowLightList;
    unsigned char gap[0xe4 - 0xcc];
    ShadowSceneList<ShadowSceneLight> lLightQueueAdd, lLightQueueRemove, lLightQueueUpdate;
    ShadowSceneList<NiAVObject> lObjectQueueUpdate, lObjectQueueUpdateActiveOnly;
    unsigned char rest[0x1fc - 0x120];
    bool bAllowLightRemoveQueues = false;
    void RemoveSceneObject(NiAVObject*, bool);
};
'''

TEST = r'''
int main() {
    ShadowSceneNode scene;
    NiPointLight key;
    NiAVObject owner, other;
    ShadowSceneLight light{}, duplicate{};
    light.spLight.m_pObject = duplicate.spLight.m_pObject = &key;
    light.spShadowScene.m_pObject = duplicate.spShadowScene.m_pObject = &owner;
    ShadowListItem tail{nullptr,nullptr,&duplicate}, match{&tail,nullptr,&light}, hole{&match,nullptr,nullptr};
    scene.lLightList.head = scene.lShadowLightList.head = &hole;
    FnvRemoveMagicLight(&scene, &key);
    RemoveLightByOwner(&scene, 0, &owner);
    assert(light.refs == 1 && !scene.lLightQueueRemove.m_pkHead);
    scene.bAllowLightRemoveQueues = true;
    QueueLightRemoval(&scene, 0, NiPointer<ShadowSceneLight>(nullptr));
    RemoveLightByOwner(&scene, 0, &other);
    FnvRemoveMagicLight(&scene, nullptr);
    auto& list = scene.lLightQueueRemove;
    assert(!list.m_kItemCount.m_uiCount);
    g_shadowLightQueueLock.Lock(nullptr);
    FnvRemoveMagicLight(&scene, &key);
    RemoveLightByOwner(&scene, 0, &owner);
    g_shadowLightQueueLock.Unlock();
    assert(light.refs == 3 && duplicate.refs == 1);
    assert(list.m_kItemCount.m_uiCount == 2 && list.m_pkHead != list.m_pkTail);
    assert(!list.m_pkHead->m_pkPrev && !list.m_pkTail->m_pkNext);
    assert(list.m_pkHead->m_pkNext == list.m_pkTail && list.m_pkTail->m_pkPrev == list.m_pkHead);
    scene.lLightList.head = scene.lShadowLightList.head = nullptr; // borrowed fixture
    list.RemoveAll();
    assert(light.refs == 1 && light.additions == light.releases);
    RemoveLightObjects(&scene, 0, nullptr);
    RemoveLightObjects(&scene, 0, &light);
    assert(scene.lLightQueueUpdate.m_kItemCount.m_uiCount == 1 && light.refs == 2);
    scene.lLightQueueUpdate.RemoveAll();
    assert(light.refs == 1);
    g_shadowObjectQueueLock.Lock(nullptr);
    scene.RemoveSceneObject(nullptr, false);
    scene.RemoveSceneObject(&owner, false);
    scene.RemoveSceneObject(&other, true);
    assert(g_shadowObjectQueueLock.m_uiRecursionCount == 1);
    assert(!g_shadowLightQueueLock.m_uiRecursionCount);
    g_shadowObjectQueueLock.Unlock();
    assert(scene.lObjectQueueUpdate.m_pkHead->m_element.m_pObject == &owner);
    assert(scene.lObjectQueueUpdateActiveOnly.m_pkHead->m_element.m_pObject == &other);
    assert(owner.additions == 2 && owner.releases == 1 && owner.refs == 2);
    scene.lObjectQueueUpdate.RemoveAll();
    scene.lObjectQueueUpdateActiveOnly.RemoveAll();
    assert(owner.refs == 1 && other.refs == 1);
    assert(!g_shadowObjectQueueLock.m_uiOwningThreadID && !g_shadowLightQueueLock.m_uiOwningThreadID);
}
'''


if __name__ == '__main__':
    run()
