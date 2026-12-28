"""Win32 SpeedTree singleton, model cache and queued tree ownership."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS

MANAGER = 'src/fallout_shared/speedtree/bstreemanager.cpp'
VARIANT = MANAGER.replace('.cpp', '_o2_variant.cpp')
LOADER = 'src/fallout_shared/modelloader.cpp'
LOCK = '#include "fnv_win32_tree_lock.h"\n'
MASKS = '#include "fnv_win32_tree_masks.h"\n'


def tree_manager(text, path):
    if path in (GLOBAL_HEADER, GLOBALS):
        text = edit(text, 'GlobalObject_0044fae0 g_011d5cc0;', 'FnvTreeLock g_011d5cc0;')
        for address, target in [('011c7f0c', 'NiTexturingProperty'), ('011c7ef8', 'NiRefObject')]:
            suffix = ';' if path == GLOBAL_HEADER else '(0);'
            text = edit(text, f'GlobalObject_00633c90 g_{address}{suffix}',
                        f'NiPointer<{target}> g_{address}{suffix}')
        return LOCK + MASKS + text if path == GLOBAL_HEADER else text
    if path == 'src/fallout_shared/region system/tesregiondatalandscape.cpp':
        text = edit(text, 'extern GO g_011c7f0c;', MASKS)
        # Emit the smart-pointer operations used by the original CRT entries
        # where both pointees are complete, not in the generic initializer unit.
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + text + '''
template NiPointer<NiTexturingProperty>::NiPointer(NiTexturingProperty*);
template NiPointer<NiTexturingProperty>::~NiPointer();
template NiPointer<NiRefObject>::NiPointer(NiRefObject*);
template NiPointer<NiRefObject>::~NiPointer();

// @fnv 0x004f3310
void __cdecl ClearGlobalObjects()
{
    g_011c7f0c = nullptr;
    g_011c7ef8 = nullptr;
}
'''
    if path == 'src/staging/blk_004e0000_od.cpp':
        return block(text, 'struct GlobalObject_00633c90;\nextern GlobalObject_00633c90 g_011c7ef8;',
                     'struct FUN_004f3660_class', '')
    if path == 'include/BSTreeManager.h':
        text = edit(text, 'class LockFreeMap_TESObjectREFR___BSTreeNode___;',
                    'template <class K, class T> class LockFreeMap;\nclass TESObjectREFR;\nclass NiAVObject;')
        text = edit(text, 'LockFreeMap_TESObjectREFR___BSTreeNode___*',
                    'LockFreeMap<TESObjectREFR*, NiAVObject*>*')
        text = edit(text, '    BSTreeNode* CreateTreeInstance(int, int);', '''    ~BSTreeManager();
    static void* operator new(size_t size) noexcept;
    static void operator delete(void* memory) noexcept;
    NiPointer<BSTreeModel>* GetEntry(TESObjectTREE*);
    void GetOrCreateModel(TESObjectTREE*, int, NiPointer<BSTreeModel>&);
    NiAVObject* CreateTreeInstance(TESObjectREFR*, TESObjectTREE*);
    void AddBackgroundLoadedTree(TESObjectREFR*, NiAVObject*);
    void RemoveBackgroundLoadedTree(TESObjectREFR*);''')
        return '#include <stddef.h>\n' + text + '\nextern BSTreeManager* DAT_011d5c48;\n'
    if path == 'include/QueuedTreeModel.h':
        text = edit(text, '    void Run_0043da00();\n', '')
        return edit(text, '    TESObjectREFR* pRef;', '''    unsigned char padding[0x48 - sizeof(QueuedModel)];
    TESObjectREFR* pRef;''')
    if path == LOADER:
        return loader(text)
    if path == 'src/fallout_shared/tes.cpp':
        return 'void __cdecl BSTreeManager_ClearModelCache(bool);\n' + edit(
            text, 'void __cdecl BSTreeManager_ClearModelCache(unsigned int);\n', '')
    if path == 'src/staging/blk_00440000_od.cpp':
        return edit(text, 'BSTreeManager_ClearModelCache(int);', 'BSTreeManager_ClearModelCache(bool);')
    if path == VARIANT:
        # Only this unit has complete Gamebryo pointee types. The other
        # compiler variant also contains unrelated, incomplete local views.
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + text + '''
#include "BSTreeModel.h"
#include "BSXFlags.h"
#include "NiAlphaProperty.h"
#include "NiMaterialProperty.h"
#include "NiTexture.h"
#include "BSProjectedShadows.h"
#include "LockFreeMap.h"
#include "AutoMemContext.h"
#include "fnv_win32_tree_cache.inl"
#include "fnv_win32_tree_lifetime.inl"
'''
    if path == MANAGER:
        return manager(text)
    return text


def loader(text):
    text = block(text, 'namespace fnv_0043da00 {', 'namespace fnv_0043e8f0 {', '')
    text = block(text, '// UpdateStateAndNotify : save-game state update helper.', 'class B43E8B0Base',
                 '''static_assert(sizeof(QueuedTreeModel) == 0x50 && offsetof(QueuedTreeModel, pRef) == 0x48 &&
              offsetof(QueuedTreeModel, pTree) == 0x4c, "Win32 queued tree fields");

// @fnv 0x0043dac0
void QueuedTreeModel::Cancel(BS_TASK_STATE previous, void* owner)
{
    QueuedFile::Cancel(previous, owner);
    if (static_cast<int>(previous) >= 4)
        DAT_011d5c48->RemoveBackgroundLoadedTree(pRef);
}

''')
    text = edit(text, 'void QueuedTreeModel::Run_0043da00()', 'void QueuedTreeModel::Run()')
    text = edit(text, '    BSTreeNode* ptreeNode;\n    AutoMemHelper tempMemContext', '    AutoMemHelper tempMemContext')
    return block(text, '    ptreeNode = fnv_0043da00::', '\n}', '''    NiAVObject* node = DAT_011d5c48->CreateTreeInstance(pRef, pTree);
    DAT_011d5c48->AddBackgroundLoadedTree(pRef, node);''')


def manager(text):
    text = edit(text, 'class LockFreeMap_TESObjectREFR___BSTreeNode___;\nextern BSTreeManager* DAT_011d5c48;',
                '#include "LockFreeMap.h"\nBSTreeManager* DAT_011d5c48;')
    text = block(text, 'struct S664990\n', 'extern Setting DAT_011f9158;', '''// @fnv 0x00664940
void BSTreeManager_Destroy()
{
    if (DAT_011d5c48)
    {
        delete DAT_011d5c48;
        DAT_011d5c48 = nullptr;
    }
}

''')
    text = block(text, 'struct I2_665b80\n', 'struct NiStream;', '')
    text = block(text, 'struct TreeLockObj\n', '// @fnv 0x00664b50', '')
    text = block(text, 'struct FUN_00665be0_interface\n', '// @fnv 0x006c7610', '')
    text = block(text, 'void __cdecl SetMode664(', 'class TreeReference :', '')
    text = block(text, 'class LockFreeMap_TESObjectREFR___BSTreeNode___\n{', '// Validates the tree and reference,', '')
    text = edit(text, 'TreeManager::CreateTreeInstance(TreeReference* reference,',
                'BSTreeManager::CreateTreeInstance(TESObjectREFR* reference,')
    text = edit(text, '->Find(reference, &m_uiMemoryContext)', '->GetAt(reference, m_uiMemoryContext)')
    text = edit(text, '->Remove(reference)', '->RemoveAt(reference)')
    text = edit(text, 'reference->TESObjectREFR_Get', 'reinterpret_cast<TreeReference*>(reference)->TESObjectREFR_Get', 2)
    text = edit(text, '((TreeModelManager*)BSTreeManager_GetInstance(true))',
                'static_cast<BSTreeManager*>(BSTreeManager_GetInstance(true))')
    text = edit(text, '((BSTreeModel*)scale)->FUN_00726070()', '((BSTreeModel*)scale)->GetRefCount()')
    text = block(text, "// The compiler's array-deletion entry", 'extern "C" char DAT_011d5dec,', '')
    # 00667120 is emitted by MSVC for delete[] on the actual smart pointer.
    text = text[:text.index('// The array iterator needs the existing destructor entry')]
    return block(text, '// @fnv 0x00664b50', '// @fnv 0x006c7610', '')
