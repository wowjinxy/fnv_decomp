"""Exercise B60040 through B5FD60, including lock scope and list ownership."""
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_shadow_dispatch import DISPATCH, INTERFACE, PROCESS


def run():
    proc = source(INTERFACE)
    assert proc.count(PROCESS + '\n{') == 1
    dispatch = method(source(DISPATCH), 'void ShadowSceneNode_ProcessAllQueuedLights()')
    check('shadow_dispatch', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)), SETUP,
        proc[proc.index('struct Item : NiRefObject'):proc.index('#include "../../../include/BSTextureManager.h"')],
        proc[proc.index('#include "fnv_win32_shadow_queue.h"'):], dispatch, TEST]))


SETUP = r'''
#include "fnv_win32_shadow_dispatch.h"
#include "fnv_win32_shadow_radius.h"
#include "fnv_native_pointer_pool.inl"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
struct NiRefObject {
    virtual ~NiRefObject() {}
    virtual void DeleteThis() { assert(false); }
    unsigned refs = 1;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 1); --refs; }
};
struct NiBound { float center[3], m_fRadius; };
class BSTextureManager {
public:
    void BSTextureManager_ReturnFrustumShadowTexture(NiRefObject*);
};
'''

TEST = r'''
void Item::Unused2() { assert(false); }
int Item::IsVisibleThing() { return u08; }
RecursiveSpinLock g_shadowLightQueueLock, g_shadowObjectQueueLock;
ShadowSceneNode* DAT_011f91c8[4]{};
NiBound DAT_011f4288{{}, 2.f};
static_assert(DAT_010231d0 == 150.f);
BSTextureManager manager;
BSTextureManager* DAT_011f91a8 = &manager;
NiRefObject texture;
Owner first{}, skip{}, last{};
class BSPortalGraph {} portal;
Item shadow{}, plain{}, object{};
unsigned step, visits;
static ShadowSceneNode* scene(Owner& o) { return reinterpret_cast<ShadowSceneNode*>(&o); }

static void event(unsigned expected, bool objects = false) {
    assert(++step == expected);
    assert(g_shadowLightQueueLock.m_uiRecursionCount == 1);
    assert(g_shadowObjectQueueLock.m_uiRecursionCount == unsigned(objects));
}
ShadowSceneLight* __fastcall ShadowSceneNode_AddQueuedShadowLight(ShadowSceneNode* s, int, ShadowSceneLight* l) {
    event(1);
    assert(s == scene(first) && (Item*)l == &shadow);
    DAT_011f91c8[3] = scene(last);
    return l;
}
ShadowSceneLight* __fastcall ShadowSceneNode_AddQueuedLight(ShadowSceneNode* s, int, ShadowSceneLight* l) {
    event(2);
    assert(s == scene(first) && (Item*)l == &plain);
    return l;
}
void __fastcall ShadowSceneNode_UpdateQueuedDynamicLight(ShadowSceneNode* s, int, ShadowSceneLight* l) {
    event(3);
    assert(s == scene(first) && (Item*)l == &plain);
}
void __fastcall fnv_00b5d300::ProcessPortalLight(ShadowSceneNode* s, int, ShadowSceneLight* l) {
    event(4);
    assert(s == scene(first) && (Item*)l == &shadow);
}
void BSTextureManager::BSTextureManager_ReturnFrustumShadowTexture(NiRefObject* p) {
    event(5);
    assert(this == &manager && p == &texture && texture.refs == 2);
}
void __fastcall RemoveQueuedShadowLight(ShadowSceneNode* s, int, ShadowSceneLight* const& ref) {
    auto* p = reinterpret_cast<Item*>(ref);
    event(p == &shadow ? 6 : 7);
    assert(s == scene(first) && texture.refs == 1 && !p->field_10c.m_pObject);
    assert(p->refs == 5);
}
bool __cdecl ShadowSceneNode_UpdateQueuedObjectLightingStart(Obj5* p, ShadowSceneNode* s, bool active, bool single) {
    event(active ? 8 : 9, true);
    assert((Item*)p == &object && s == scene(first) && single == active);
    static NiBound equal{{}, 150.f};
    object.bound = &equal;
    return true;
}
void __fastcall ProcessPortalQueues(BSPortalGraph* graph) {
    event(10 + visits, true);
    assert(graph == &portal && shadow.refs == (visits ? 1u : 4u));
    ++visits;
}

static void append(TPtrList<Item*>& list, Item* p) {
    using Node = TListItem<Item*>;
    auto* n = ::new (NiTPointerAllocator<unsigned>().Allocate()) Node{nullptr, list.m_pkTail, p};
    if (p) p->IncRefCount();
    if (list.m_pkTail) list.m_pkTail->m_pkNext = n;
    else list.m_pkHead = n;
    list.m_pkTail = n;
    ++list.m_uiCount;
}

int main() {
    ShadowSceneNode_ProcessAllQueuedLights();
    shadow.flag_ec = plain.flag_fc = true;
    shadow.field_10c = &texture;
    object.u08 = 1;
    append(first.list0e4, &shadow);
    append(first.list0e4, nullptr);
    append(first.list0e4, &plain);
    append(first.list0fc, &plain);
    append(first.list0fc, &shadow);
    append(first.list0f0, &shadow);
    append(first.list0f0, &plain);
    append(first.list114, &object);
    append(first.list108, &object);
    first.field_1e0 = last.field_1e0 = &portal;
    DAT_011f91c8[0] = DAT_011f91c8[2] = scene(first);
    DAT_011f91c8[3] = scene(skip);
    ShadowSceneNode_ProcessAllQueuedLights();
    assert(step == 12 && visits == 3);
    assert(first.flag_1fc && last.flag_1fc && !skip.flag_1fc);
    assert(plain.refs == 1 && object.refs == 1 && shadow.refs == 1 && texture.refs == 1);
    for (auto* q : {&first.list0e4, &first.list0f0, &first.list0fc, &first.list108, &first.list114})
        assert(!q->m_pkHead && !q->m_pkTail && !q->m_uiCount);
    assert(!g_shadowLightQueueLock.m_uiRecursionCount && !g_shadowObjectQueueLock.m_uiRecursionCount);
}
'''


if __name__ == '__main__':
    run()
