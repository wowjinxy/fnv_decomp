#include "fnv_win32_save_manager.h"

BGSSaveLoadManager* DAT_011de134 = nullptr;
extern "C" BSSaveDataSystemUtility* BSSaveDataSystemUtility_GetSingleton();
static_assert(offsetof(BSSaveDataSystemUtility, pDeleteCompleteCallback) == 0x44);

// 0084FDA0: leave padding alone. The final BSStringT initializes itself.
BGSSaveLoadManager::BGSSaveLoadManager()
    : pSaveGameList(nullptr), iSaveGameCount(0), iCurrentSaveGameNumber(0),
      bSimulatedMode(false), bAutosaveDisabledForDiskspace(false), bhandledCorrupt(false),
      cQueuedAutosave(0), cQueuedForceSave(0), bShouldSystemSave(0),
      pMostRecentSaveGame(nullptr), iMostRecentSaveGameDeviceID(-1), bSysUtilHasSaveData(false),
      pSaveLoadFile(nullptr), bReturnedFromSysUtil(true), bSysUtilLoadDataComplete(false),
      bStartMenuLoading(false), pSysUtilSaveCompleteCallback(nullptr), pSysUtilLoadCompleteCallback(nullptr)
{}

// 0084FE50 releases the list, then the filename, then the string at +30.
BGSSaveLoadManager::~BGSSaveLoadManager()
{
    BGSSaveLoadManager_FreeSavesList();
    ::operator delete(pMostRecentSaveGame);
}

// 008527D0 ignores the result and rechecks the save utility.
static void __cdecl UpdateHasSaves(BSSaveDataSystemUtility::RESULT)
{
    DAT_011de134->bSysUtilHasSaveData =
        BSSaveDataSystemUtility_GetSingleton()->vf0C("-SAVE-", 0, 0) > 0;
}

// 0084FC70: publish before querying the utility or installing the callback.
void FnvStartup::CreateSaveManager()
{
    DAT_011de134 = new BGSSaveLoadManager;
    DAT_011de134->bSysUtilHasSaveData =
        BSSaveDataSystemUtility_GetSingleton()->vf0C("-SAVE-", 0, 0) > 0;
    BSSaveDataSystemUtility_GetSingleton()->SetResultCallback(&UpdateHasSaves);
}

// 0084FD30: clear only after the deleting destructor has returned.
void __cdecl SaveGameManager_Shutdown()
{
    delete DAT_011de134;
    DAT_011de134 = nullptr;
}
