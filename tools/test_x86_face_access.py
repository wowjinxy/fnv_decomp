"""Run the generated FaceGen cache against real Gamebryo references and Win32 locks."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_face_access import APP, COUNT, FACE, GEOMETRY, GLOBALS, MODEL, RELEASE


def run():
    face = source(FACE)
    assert source(GLOBALS).count('FnvWin32CriticalSection g_011d5a9c;') == 1
    for unit in (source(APP), source(RELEASE)):
        assert 'BSFaceGenManager::GetModelMap()->HasCachedData()' in unit
        assert 'BSFaceGenManager::GetModelMap()->PurgeUnusedModels(false)' in unit
    check('face_access', '\n'.join([
        PREFIX, source(COUNT),
        'FnvWin32CriticalSection g_011d5a9c;',
        method(face, 'void BSFaceGenManager_LockFaceGenAccess()'),
        method(face, 'bool BSFaceGenManager_TryLockFaceGenAccess()'),
        method(face, 'void BSFaceGenManager_UnlockFaceGenAccess()'),
        method(source(GEOMETRY), 'bool BSFaceGenModel::UnloadEGMData()'),
        method(face, 'void BSFaceGenModelMap::PurgeUnusedModels('), TEST
    ]), [MODEL, 'include/BSFaceGenModel.h', 'include/NiPointer.h'], native_allocator=True)


PREFIX = r'''
#include <cassert>
#include <thread>
#include <intrin.h>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_native_nirefobject.inl"
#include "fnv_win32_face_cache.inl"

static int freed, cleared, depth;
struct Unk_006599d0 {
    void FUN_006599d0(unsigned flags) { assert(flags == 1); ++freed; }
};
class FaceGenGeometryModel {
public:
    unsigned prefix[2];
    Unk_006599d0* m_pModelData;
    unsigned other[5];
    int BackgroundTask;
};
'''


TEST = r'''
void BSFaceGenModel::ClearTextureData() {
    assert(depth == BSFaceGenModelMap_GetFaceGenLockCount());
    ++cleared;
}
static void insert(BSFaceGenModelMap& cache, const char* key, BSFaceGenModel* model) {
    FacePtr entry(new FaceEntry);
    entry->model = model;
    cache.kMap.SetAt(key, entry);
    assert(entry->GetRefCount() == 2);
    cache.bHasData = true;
}
int main() {
    assert(!BSFaceGenModelMap_GetFaceGenLockCount());
    assert(!NiRefObject::ms_lObjectCount);
    {
        BSFaceGenModelMap cache;
        assert(!cache.HasCachedData() && cache.kMap.m_uiHashSize == 37 && cache.kMap.m_bCopy);
        assert(cache.limits[0] == 0x10000000 && cache.limits[1] == 0x10000000);
        cache.PurgeUnusedModels(true);
        Unk_006599d0 data;
        FaceGenGeometryModel mesh{{}, &data, {}, 1};
        auto* model = new BSFaceGenModel();
        model->pMeshData = &mesh;
        NiPointer<BSFaceGenModel> held(model);
        char key[] = "Face.EGM";
        insert(cache, key, model);
        key[0] = 'X';
        FacePtr found(nullptr);
        assert(cache.kMap.GetAt("FACE.egm", found) && found->model.m_pObject == model);
        found = nullptr;
        auto bucket = cache.kMap.KeyToHashIndex("face.egm");
        unsigned index = 0;
        char collision[32];
        do { sprintf_s(collision, "key%u", ++index); } while (cache.kMap.KeyToHashIndex(collision) != bucket);
        insert(cache, collision, new BSFaceGenModel());
        insert(cache, "other", new BSFaceGenModel());
        assert(model->GetRefCount() == 2 && cache.kMap.m_kItemCount.m_uiCount == 3);
        BSFaceGenManager_LockFaceGenAccess();
        std::thread other([&] { cache.PurgeUnusedModels(false); });
        other.join();
        assert(BSFaceGenModelMap_GetFaceGenLockCount() == 1 && !cleared);
        depth = 2;
        cache.PurgeUnusedModels(false);
        assert(cleared == 1 && !freed && cache.HasCachedData());
        assert(cache.kMap.m_kItemCount.m_uiCount == 1 && mesh.m_pModelData == &data);
        assert(BSFaceGenModelMap_GetFaceGenLockCount() == 1 && NiRefObject::ms_lObjectCount == 2);
        BSFaceGenManager_UnlockFaceGenAccess();
        depth = 1;
        mesh.BackgroundTask = 0;
        cache.PurgeUnusedModels(true);
        assert(!cache.HasCachedData() && !mesh.m_pModelData && freed == 1 && cleared == 2);
        held = nullptr;
        cache.PurgeUnusedModels(false);
        assert(!cache.kMap.m_kItemCount.m_uiCount && !NiRefObject::ms_lObjectCount);
        assert(freed == 1 && cleared == 2 && !BSFaceGenModelMap_GetFaceGenLockCount());
        insert(cache, "destructor", new BSFaceGenModel());
    }
    assert(!NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    run()
