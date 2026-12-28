static_assert(sizeof(BSTreeManager) == 0x20 && offsetof(BSTreeManager, spCanopyShadow) == 4 &&
              offsetof(BSTreeManager, spHavokFlags) == 0x10 &&
              offsetof(BSTreeManager, pBackgroundLoadedTreeMap) == 0x1c, "Win32 tree manager");
static_assert(sizeof(BSTreeModel) == 0x50 && offsetof(BSTreeModel, iSeed) == 0x40, "Win32 tree model");

void GridCellArray_SetRecreateCanopyShadowMaskTexture(unsigned char);
#include "fnv_win32_tree_masks.h"
void __cdecl NiObjectGarbage_Add(NiRefObject*);

void* BSTreeManager::operator new(size_t size) noexcept { return FnvMemory::Allocate(size); }
void BSTreeManager::operator delete(void* memory) noexcept { FnvMemory::Free(memory); }

// @fnv 0x00664740
BSTreeManager::~BSTreeManager()
{
    BSTreeManager_ClearModelCache(false);
    BSShaderManager_SetProjectedShadowTexture(nullptr);
    BSShaderManager_SetProjectedShadowMaskTexture(nullptr);
    GridCellArray_SetRecreateCanopyShadowMaskTexture(1);
    ClearGlobalObjects();
    delete pBackgroundLoadedTreeMap;
    // The four member NiPointers release in reverse order after this.
}

// @fnv 0x00664b50
void BSTreeManager::GetOrCreateModel(TESObjectTREE* tree, int seed, NiPointer<BSTreeModel>& out)
{
    g_011d5cc0.Enter();
    NiPointer<BSTreeModel> selected;
    if (tree)
    {
        TreeSlots slots = GetEntry(tree);
        BSTreeModel* model = slots[0];
        if (!model)
        {
            selected = new BSTreeModel;
            slots[0] = selected;
        }
        else if (model->iSeed == static_cast<unsigned>(seed))
            selected = model;
        else
            // Only one slot: a miss on a full array falls back to its first model.
            selected = slots[0];
    }
    g_011d5cc0.Leave();
    out = selected;
}

// @fnv 0x00665b80
void BSTreeManager::AddBackgroundLoadedTree(TESObjectREFR* ref, NiAVObject* node)
{
    if (!pBackgroundLoadedTreeMap->SetAtAlt(ref, node, false))
        delete node;
}

// @fnv 0x00665be0
void BSTreeManager::RemoveBackgroundLoadedTree(TESObjectREFR* ref)
{
    NiAVObject* node = nullptr;
    if (pBackgroundLoadedTreeMap->GetAt(ref, node))
    {
        pBackgroundLoadedTreeMap->RemoveAt(ref);
        if (node)
            NiObjectGarbage_Add(node);
    }
}
