"""Win32 menu shadow release, with controlled texture manager and list boundaries."""

from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    scene = source('src/bsshader/shadowscenenode.cpp')
    for name in ('lShadowLightList', 'kShadowLightActiveFence',
                 'kShadowLightFadingInFence', 'spDynamicShadowMap'):
        assert f', {name}) ==' in scene
    check('shadow_cleanup', '\n'.join([
        SETUP, method(scene, 'void ShadowSceneNode::UpdateShadowLights()'),
        method(scene, 'void ShadowSceneNode::RemoveAllLights()'), TEST]))


SETUP = r'''
#include <cassert>
#include <string>
#include <intrin.h>
static std::string trace;
struct NiRefObject {
    long m_uiRefCount = 1;
    void DeleteThis() { assert(!m_uiRefCount); trace += 'D'; }
};
struct BSRenderedTexture : NiRefObject {};
long FnvWin32InterlockedDecrement(volatile long* n) { return _InterlockedDecrement(n); }
struct TextureManager {
    void RemoveRenderedTexture(BSRenderedTexture* tex) {
        if (tex) assert(tex->m_uiRefCount > 0);
        trace += tex ? 'T' : 'N';
    }
} manager, *DAT_011f91a8 = &manager;
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer(T* p = nullptr) : m_pObject(p) {}
};
struct ShadowSceneLight { NiPointer<BSRenderedTexture> spDynamicShadowMap; };
struct ShadowListItem { ShadowListItem* next; ShadowSceneLight* light; };
struct LockBoundary {
    void Lock(int) { assert(false); }
    void Unlock() { assert(false); }
} g_kMultiBoundLockB5D;
template<class T> struct NiTPointerList {
    void* m_pkHead = nullptr; // Empty primary lights: no queue operations permitted.
    T GetNext(void*&) { assert(false); return {}; }
    void AddTail(T) { assert(false); }
    void RemoveAll() { assert(!m_pkHead); trace += 'M'; }
};
using LightList = NiTPointerList<NiPointer<ShadowSceneLight>>;
struct ShadowList : LightList {
    ShadowListItem* head = nullptr;
    void RemoveAll() { head = nullptr; trace += 'S'; }
};
struct ShadowSceneNode {
    LightList lLightList, lLightQueueRemove;
    ShadowList lShadowLightList;
    bool bAllowLightRemoveQueues = true;
    void* kShadowLightActiveFence = this;
    void* kShadowLightFadingInFence = this;
    void UpdateShadowLights();
    void RemoveAllLights();
};
'''

TEST = r'''
int main() {
    BSRenderedTexture last, shared;
    shared.m_uiRefCount = 2;
    ShadowSceneLight a{&last}, b{&shared}, empty{};
    ShadowListItem end{nullptr, &empty}, second{&end, &b}, hole{&second, nullptr}, first{&hole, &a};
    ShadowSceneNode scene;
    scene.lShadowLightList.head = &first;
    scene.RemoveAllLights();
    assert(trace == "TDTNSMS");
    assert(!a.spDynamicShadowMap.m_pObject && !b.spDynamicShadowMap.m_pObject);
    assert(!last.m_uiRefCount && shared.m_uiRefCount == 1);
    assert(!scene.lShadowLightList.head && !scene.kShadowLightActiveFence);
    assert(!scene.kShadowLightFadingInFence);
    scene.RemoveAllLights();
    assert(trace == "TDTNSMSSMS" && shared.m_uiRefCount == 1);
}
'''


if __name__ == '__main__':
    run()
