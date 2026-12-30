#include "fnv_win32_save_manager.h"
#include "BSSimpleList.h"

// 008515F0 runs 00846690 and then deletes the entry storage. It does
// not call a NiPointer destructor for the apparent screenshot at +40.
void __fastcall Bgssaveloadfile_ReleaseStorage_00846690(BGSSaveLoadFileEntry* entry);

// 00851540: destroy the payloads before unlinking any nodes. A null
// payload does not end iteration, and the list owns its head as well.
void BGSSaveLoadManager::BGSSaveLoadManager_FreeSavesList()
{
    for (auto* node = pSaveGameList; node; node = node->m_pkNext)
    {
        auto* entry = node->m_item;
        if (entry)
        {
            Bgssaveloadfile_ReleaseStorage_00846690(entry);
            ::operator delete(entry);
        }
    }
    if (pSaveGameList)
    {
        pSaveGameList->RemoveAll();
        delete pSaveGameList;
        pSaveGameList = nullptr;
    }
    iSaveGameCount = 0;
}
