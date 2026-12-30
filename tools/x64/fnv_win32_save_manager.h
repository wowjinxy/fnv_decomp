#pragma once
#include "BGSSaveLoadManager.h"
#include <cstddef>

static_assert(sizeof(BGSSaveLoadManager) == 0x38);
static_assert(offsetof(BGSSaveLoadManager, bhandledCorrupt) == 0x0e);
static_assert(offsetof(BGSSaveLoadManager, cQueuedAutosave) == 0x0f);
static_assert(offsetof(BGSSaveLoadManager, cQueuedForceSave) == 0x10);
static_assert(offsetof(BGSSaveLoadManager, bShouldSystemSave) == 0x11);
static_assert(offsetof(BGSSaveLoadManager, pMostRecentSaveGame) == 0x14);
static_assert(offsetof(BGSSaveLoadManager, iMostRecentSaveGameDeviceID) == 0x18);
static_assert(offsetof(BGSSaveLoadManager, bSysUtilHasSaveData) == 0x1c);
static_assert(offsetof(BGSSaveLoadManager, pSaveLoadFile) == 0x20);
static_assert(offsetof(BGSSaveLoadManager, bReturnedFromSysUtil) == 0x24);
static_assert(offsetof(BGSSaveLoadManager, pSysUtilSaveCompleteCallback) == 0x28);
static_assert(offsetof(BGSSaveLoadManager, pSysUtilLoadCompleteCallback) == 0x2c);
static_assert(offsetof(BGSSaveLoadManager, sSystemSaveName) == 0x30);

extern BGSSaveLoadManager* DAT_011de134;
void __cdecl SaveGameManager_Shutdown();
namespace FnvStartup {
void CreateSaveManager();
}
