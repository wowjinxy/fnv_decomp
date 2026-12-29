"""Unify the Win32 model cache and the CRT-owned FaceGen critical section."""
from x86_doors import block, edit
from x86_manager_slots import FACE
from x86_media_access import GLOBAL_HEADER, GLOBALS
from x86_memory_level import APP

HEADER = '#include "fnv_win32_face_access.h"\n'
MODEL = 'include/BSFaceGenModelMap.h'
LOADER = 'src/fallout_shared/modelloader.cpp'
RELEASE = 'src/fallout/misc/memorylevelmanager.cpp'
COUNT = 'src/fallout_shared/bsdiscerrorthread.cpp'
GEOMETRY = 'src/fallout_shared/facegen/bsfacegenmodel.cpp'


def face_access(text, path):
    if path == GLOBAL_HEADER:
        return HEADER + edit(text, 'extern GlobalObject_0044fae0 g_011d5a9c;\n', '')
    if path == GLOBALS:
        return edit(text, 'GlobalObject_0044fae0 g_011d5a9c;', 'FnvWin32CriticalSection g_011d5a9c;')
    if path == COUNT:
        return HEADER + edit(text, 'extern int DAT_011d59dc;', 'int DAT_011d59dc; // PC .bss')
    if path == 'src/fallout_shared/tesform_containers.h':
        return block(text, 'template <class V> class NiTStringMap :', '// These typedefs',
                     '#include "fnv_win32_string_map.h"\n\n')
    if path == MODEL:
        text = edit(text, '    virtual void vf00();', '    virtual ~BSFaceGenModelMap();')
        text = edit(text, '    char Map[0x20]; // src: XBOX_RETAIL_PDB +0x4 (old: pad)', '''    class Entry;
    BSTCaseInsensitiveStringMap<NiPointer<Entry>> kMap;
    unsigned int limits[2];
    bool bHasData;
    bool HasCachedData() const { return bHasData; }''')
        return '#include <stddef.h>\n#include "NiPointer.h"\n#include "fnv_win32_string_map.h"\n' + text + '''
static_assert(sizeof(BSFaceGenModelMap) == 0x24);
static_assert(offsetof(BSFaceGenModelMap, kMap) == 4);
static_assert(offsetof(BSFaceGenModelMap, limits) == 0x18);
static_assert(offsetof(BSFaceGenModelMap, bHasData) == 0x20);
'''
    if path == RELEASE:
        return edit(text, 'BSFaceGenManager::GetModelMap()->HasModels()', 'BSFaceGenManager::GetModelMap()->HasCachedData()')
    if path == 'include/BSFaceGenModel.h':
        return edit(text, '    void ClearTextureData();', '    bool UnloadEGMData();\n    void ClearTextureData();')
    if path == GEOMETRY:
        return block(text, 'struct FUN_0065c090_Inner\n', 'extern int DAT_01065af4;', '''static_assert(offsetof(BSFaceGenModel, pMeshData) == 8);
static_assert(offsetof(FaceGenGeometryModel, m_pModelData) == 8);
static_assert(offsetof(FaceGenGeometryModel, BackgroundTask) == 0x20);

// @fnv 0x0065c090
bool BSFaceGenModel::UnloadEGMData()
{
    if (pMeshData && pMeshData->m_pModelData)
    {
        if (pMeshData->BackgroundTask)
            return false;
        reinterpret_cast<Unk_006599d0*>(pMeshData->m_pModelData)->FUN_006599d0(1);
        pMeshData->m_pModelData = nullptr;
    }
    return true;
}

''')
    if path == APP:
        text = block(text, 'struct Worker\n', 'void SetTlsFlag(bool);', '')
        text = edit(text, 'FUN_00652110()->FUN_00529ea0()', 'BSFaceGenManager::GetModelMap()->HasCachedData()')
        text = edit(text, 'FUN_00652110()->PurgeUnusedModels(0)', 'BSFaceGenManager::GetModelMap()->PurgeUnusedModels(false)')
        text = edit(text, 'if (FUN_00652110() &&', 'if (BSFaceGenManager::GetModelMap() &&')
        return HEADER + '#include "BSFaceGenManager.h"\n#include "BSFaceGenModelMap.h"\n' + text
    if path not in (FACE, LOADER):
        return text
    # The PC callers in these namespaces all target 652140/652190.
    for verb in ('Lock', 'Unlock'):
        prefix = 'void ' if path == FACE else 'void __cdecl '
        text = edit(text, f'{prefix}BSFaceGenManager_{verb}FaceGenAccess();\n', '', 10 if path == FACE else 2)
    if path == LOADER:
        return HEADER + text
    text = block(text, 'struct GlobalObject_0044fae0\n{\n    void BSCriticalSection_Lock(int);',
                 'struct Sub_00aabdb0', '''// @fnv 0x00652140
void BSFaceGenManager_LockFaceGenAccess()
{
    g_011d5a9c.Lock();
    ++DAT_011d59dc;
}

// @fnv 0x00652160
bool BSFaceGenManager_TryLockFaceGenAccess()
{
    if (!g_011d5a9c.TryLock())
        return false;
    ++DAT_011d59dc;
    return true;
}

// @fnv 0x00652190
void BSFaceGenManager_UnlockFaceGenAccess()
{
    // Preserve the PC order: leave the section before decrementing.
    g_011d5a9c.Unlock();
    --DAT_011d59dc;
}

''')
    text = edit(text, 'bool BSFaceGenManager_TryLockFaceGenAccess();\n', '')
    text = block(text, 'extern int DAT_01065678;', '// Returns the string held by the BSStringT pointer',
                 '#include "fnv_win32_face_cache.inl"\n\n')
    text = block(text, 'struct FGCacheModel\n', '// @fnv 0x00650a30', '')
    text = edit(text, 'delete reinterpret_cast<fnv_006518e0::Cache*>(m_pModelCache);', 'delete m_pModelCache;')
    text = block(text, 'void FaceGenModelCache650::PurgeUnusedModels(', 'struct FGModel650\n',
                 '''void BSFaceGenModelMap::PurgeUnusedModels(bool force)
{
    FacePtr entry(nullptr);
    if (force)
        BSFaceGenManager_LockFaceGenAccess();
    else if (!BSFaceGenManager_TryLockFaceGenAccess())
        return;

    bool skipped = false;
    for (void* it = kMap.GetFirstPos(); it; )
    {
        const char* key;
        kMap.GetNext(it, key, entry);
        if (entry->model->GetRefCount() == 1)
            kMap.RemoveAt(key);
        else if (entry && entry->model)
        {
            if (!entry->model->UnloadEGMData())
                skipped = true;
            entry->model->ClearTextureData();
        }
    }
    if (!skipped)
        bHasData = false;
    BSFaceGenManager_UnlockFaceGenAccess();
}

''')
    return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + HEADER + text
