#include <memory>
#include "TESRegionDataManager.h"
#include "NiTListItem.h"
#include "fnv_native_tes_array.inl"

template class NiTPrimitiveArray<TESObjectCELL*>;
template class NiTPrimitiveArray<BGSAddonNode*>;
template class NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>;
template class NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>;

// Keep both managers at their owning boundary; startup must not skip either.
namespace FnvStartup {
void CreateIdleAnimationManager();
void DestroyIdleAnimationManager();
void CreateCameraPathManager();
void DestroyCameraPathManager();
void ClearFormIDMap();
}

TESDataHandler::BadFormList::BadFormList()
{
    m_pkHead = m_pkTail = nullptr;
    m_kItemCount.m_uiCount = 0;
}

TESDataHandler::BadFormList::~BadFormList()
{
#if defined(_M_IX86)
    ReleaseNodes(); // 0054DA00 -> 00559810 -> 00559C30
#else
    while (auto* node = m_pkHead)
    {
        m_pkHead = node->m_pkNext;
        m_kItemCount.Deallocate(node);
    }
    m_pkTail = nullptr;
    m_kItemCount.m_uiCount = 0;
#endif
}

TESDataHandler* g_dataHandler = nullptr;
TESRegionList* TESDataHandler::GetRegionList() { return pRegionList; }
bool TESDataHandler::TESDataHandler_GetClearingData() { return bClearingData; }

// 0x0045d270. Only IDs, counts, and flags use fixed-size values here;
// the arrays and owned objects are constructed at their native sizes.
TESDataHandler::TESDataHandler()
    : cDLCFlags(0), _pad1{}, pObjectList(nullptr), pRegionList(nullptr),
      arrayInteriorCells{{0, 100}}, arrayAddonNodes{{0, 1}}, iNextID(0x800),
      pActiveFile(nullptr), iNumCompile(0), pFileIndex{},
      bMasterSave(false), bSaveLoadGame(false), bSaveLoad(false), bAutoSaving(false),
      bExportingPlugin(false), bClearingData(false), bHasDesiredFiles(true),
      bCheckingModels(false), bLoadingFiles(false), bDontRemoveIDs(false),
      ucGameSettingsLoadState(0), _pad623{}, pRegionDataManager(nullptr),
      pBarterContainer(nullptr), pRecipeContainer(nullptr), pSpotterShader(nullptr),
      pItemDetectedShader(nullptr), pCateyeMobileShader(nullptr)
{
    auto objects = std::make_unique<TESFormList>(1);
    auto regions = std::make_unique<TESRegionList>(1);
    auto regionData = std::make_unique<TESRegionDataManager>();
    FnvStartup::CreateIdleAnimationManager();
    try
    {
        FnvStartup::CreateCameraPathManager();
    }
    catch (...)
    {
        FnvStartup::DestroyIdleAnimationManager();
        throw;
    }
    pObjectList = objects.release();
    pRegionList = regions.release();
    pRegionDataManager = regionData.release();
}

// 0x0045dfa0, 0x00473270. Remove each owned TESFile before its list node.
void TESDataHandler::ClearFileList()
{
    auto* files = GetFileList();
    while (!files->IsEmpty())
    {
        delete files->GetItem();
        files->RemoveHead();
    }
    pActiveFile = nullptr;
    for (auto& file : pFileIndex)
        file = nullptr;
    iNumCompile = 0;
}

// 0x0045d970. The recipe container is cleared by a separate retail path.
TESDataHandler::~TESDataHandler()
{
    if (pBarterContainer)
        pBarterContainer->__vecDelDtor(1);
    ClearFileList();
    delete pObjectList;
    delete pRegionList;
    delete pRegionDataManager;
    FnvStartup::DestroyIdleAnimationManager();
    FnvStartup::DestroyCameraPathManager();
    FnvStartup::ClearFormIDMap();
}

namespace FnvStartup {
// TES publishes the handler before building the plugin list (0x0044ffb3).
bool CreateDataHandler(const char* directory)
{
    if (g_dataHandler)
        return false;
    auto owned = std::make_unique<TESDataHandler>();
    g_dataHandler = owned.get();
    try
    {
        if (owned->BuildFileList(directory))
        {
            owned.release();
            return true;
        }
    }
    catch (...)
    {
        owned.reset();
        g_dataHandler = nullptr;
        throw;
    }
    owned.reset();
    g_dataHandler = nullptr;
    return false;
}

void DestroyDataHandler()
{
    delete g_dataHandler;
    g_dataHandler = nullptr;
}
}
