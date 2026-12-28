"""Win32 tree cache ownership and queued model dispatch, PC 00664940 / 0043DA00."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_tree_manager import MANAGER, LOADER


def run():
    manager = source(MANAGER)
    loader = source(LOADER)
    landscape = source('src/fallout_shared/region system/tesregiondatalandscape.cpp')
    check('tree_manager', r'''
#include <cassert>
#include <cstdlib>
#include <string>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "BSTreeManager.h"
#include "fnv_native_pointer_pool.inl"
#include "fnv_native_allocator.h"

static std::string order;
static unsigned maps, models, contexts;
static bool failManager;
void* FnvMemory::Allocate(size_t bytes, size_t) noexcept
{
    assert(bytes == 0x20);
    return failManager ? nullptr : malloc(bytes);
}
void FnvMemory::Free(void* p) noexcept { order += 'F'; free(p); }
void* _NiMalloc_00aa1070(unsigned bytes) { assert(bytes == 37*4); ++maps; return malloc(bytes); }
void _NiFree_00aa10f0(void* p) { --maps; free(p); }
enum { MEM_CONTEXT_MEM_CONTEXT_TREEART, MEM_CONTEXT_MEM_CONTEXT_TREESYSTEM };
struct AutoMemContext {
    AutoMemContext(int, bool, const char*, int) { ++contexts; }
    ~AutoMemContext() { --contexts; }
};
using AutoMemHelper = AutoMemContext;
class TESObjectREFR {};
class TESObjectTREE {};
class NiRefObject {
public:
    virtual ~NiRefObject() = default;
    unsigned count = 0;
    void IncRefCount() { ++count; }
    void DecRefCount() { assert(count); if (!--count) delete this; }
    unsigned GetRefCount() const { return count; }
};
class BSTreeModel : public NiRefObject {
public:
    unsigned pad[14], iSeed = 41, tail[3];
    BSTreeModel() { ++models; }
    ~BSTreeModel() override { --models; }
};
class NiAVObject : public NiRefObject { public: ~NiAVObject() override { order += 'N'; } };
class BSXFlags : public NiRefObject { public: ~BSXFlags() override { order += 'X'; } };
class NiAlphaProperty : public NiRefObject { public: ~NiAlphaProperty() override { order += 'A'; } };
class NiMaterialProperty : public NiRefObject { public: ~NiMaterialProperty() override { order += 'M'; } };
class NiTexture : public NiRefObject { public: ~NiTexture() override { order += 'T'; } };

template<class K, class T> class LockFreeMap {
public:
    K key = nullptr;
    T value = nullptr;
    ~LockFreeMap() { order += 'B'; }
    bool SetAtAlt(K k, const T& v, bool replace) {
        assert(!replace);
        if (key) return false;
        key = k; value = v; return true;
    }
    bool GetAt(K k, T& out) { order += 'G'; if (k != key) return false; out = value; return true; }
    bool RemoveAt(K k) { assert(k == key); order += 'R'; key = nullptr; return true; }
};
void BSShaderManager_SetProjectedShadowTexture(NiTexture* t) { assert(!t); order += '1'; }
void BSShaderManager_SetProjectedShadowMaskTexture(void* t) { assert(!t); order += '2'; }
void GridCellArray_SetRecreateCanopyShadowMaskTexture(unsigned char b) { assert(b == 1); order += '3'; }
class NiTexturingProperty : public NiRefObject {
public:
    ~NiTexturingProperty() override { assert(DAT_011d5c48); order += '4'; }
};
NiPointer<NiTexturingProperty> g_011c7f0c;
NiPointer<NiRefObject> g_011c7ef8;
static NiRefObject* garbage;
void NiObjectGarbage_Add(NiRefObject* n) { order += 'Q'; garbage = n; }
BSTreeManager* DAT_011d5c48;
BSTreeManager::BSTreeManager() : pModelMap(nullptr),
    pBackgroundLoadedTreeMap(new LockFreeMap<TESObjectREFR*, NiAVObject*>) {}
void BSTreeManager_Destroy();
void* BSTreeManager_GetInstance(bool);
#include "fnv_win32_tree_cache.inl"
#include "fnv_win32_tree_lifetime.inl"
FnvTreeLock g_011d5cc0;
enum BS_TASK_STATE { waiting = 3, running = 4 };
class QueuedFile {
public:
    void Cancel(BS_TASK_STATE, void* owner) { assert(owner == this); order += 'C'; }
};
class QueuedTreeModel : public QueuedFile {
public:
    TESObjectREFR* pRef;
    TESObjectTREE* pTree;
    void Run();
    void Cancel(BS_TASK_STATE, void*);
};
static TESObjectREFR ref;
static TESObjectTREE tree;
static NiAVObject* made;
NiAVObject* BSTreeManager::CreateTreeInstance(TESObjectREFR* r, TESObjectTREE* t)
{
    assert(r == &ref && t == &tree && contexts == 1);
    return made = new NiAVObject;
}
''' + '\n'.join([
        method(landscape, 'void __cdecl ClearGlobalObjects()'),
        method(manager, 'void BSTreeManager::Create('),
        method(manager, 'void* BSTreeManager_GetInstance(bool abCreateIfNotFound)'),
        method(manager, 'void BSTreeManager_Destroy()\n{'),
        method(loader, 'void QueuedTreeModel::Run()'),
        method(loader, 'void QueuedTreeModel::Cancel('),
    ]) + r'''
int main()
{
    assert(!BSTreeManager_GetInstance(false));
    failManager = true;
    assert(!BSTreeManager_GetInstance(true));
    failManager = false;
    auto* mgr = static_cast<BSTreeManager*>(BSTreeManager_GetInstance(true));
    BSTreeManager::Create(false);
    assert(mgr && mgr == DAT_011d5c48 && !mgr->GetEntry(nullptr) && !maps);
    TESObjectTREE keys[38];
    NiPointer<BSTreeModel> first, again;
    mgr->GetOrCreateModel(keys, 41, first);
    mgr->GetOrCreateModel(keys, 41, again);
    assert(first == again && first->count == 3);
    mgr->GetOrCreateModel(keys, 42, again);
    assert(first == again && models == 1);
    mgr->GetOrCreateModel(nullptr, 0, again);
    assert(!again && first->count == 2);
    mgr->GetOrCreateModel(&keys[37], 41, again);
    assert(again != first && models == 2 && maps == 1);
    again = nullptr;
    mgr->GetEntry(&keys[1]);
    BSTreeManager_ClearModelCache(true);
    assert(models == 1 && first->count == 2 && mgr->pModelMap->m_kItemCount.m_uiCount == 1);
    first = nullptr;
    BSTreeManager_ClearModelCache(true);
    assert(!models && !maps && !mgr->pModelMap);
    mgr->GetOrCreateModel(keys, 41, first);
    BSTreeManager_ClearModelCache(false);
    assert(!maps && !mgr->pModelMap && first->count == 1);
    first = nullptr;

    QueuedTreeModel task;
    task.pRef = &ref;
    task.pTree = &tree;
    task.Run();
    assert(!contexts && mgr->pBackgroundLoadedTreeMap->value == made);
    mgr->AddBackgroundLoadedTree(&ref, new NiAVObject);
    task.Cancel(waiting, &task);
    assert(order == "NC" && !garbage);
    task.Cancel(running, &task);
    assert(order == "NCCGRQ" && garbage == made);
    delete garbage;
    task.Cancel(running, &task);
    mgr->AddBackgroundLoadedTree(&ref, nullptr);
    task.Cancel(running, &task);
    assert(order == "NCCGRQNCGCGR");
    order.clear();
    g_011c7f0c = new NiTexturingProperty;
    g_011c7ef8 = new NiAVObject;
    mgr->spHavokFlags = new BSXFlags;
    mgr->spDistantAlphaProp = new NiAlphaProperty;
    mgr->spBillboardMatProp = new NiMaterialProperty;
    mgr->spCanopyShadow = new NiTexture;
    mgr->GetOrCreateModel(keys, 42, first);
    first = nullptr;
    BSTreeManager::Create(true);
    assert(!maps && !models && !contexts && DAT_011d5c48 && order == "1234NBXAMTF");
    assert(!g_011c7f0c && !g_011c7ef8);
    BSTreeManager_Destroy();
    BSTreeManager_Destroy();
    assert(!DAT_011d5c48 && order == "1234NBXAMTF123BF");
}
''', headers=('include/BSTreeManager.h', 'include/NiPointer.h'))


if __name__ == '__main__':
    run()
