
#include "../../include/BSSceneLookup.h"
#include "../../include/NiControllerManager.h"
#include "../../include/NiSceneTypes.h"
#include <stddef.h>

static_assert(sizeof(void*) != 4 || offsetof(NiControllerManager, m_spControllerManager) == 0x78,
              "PC controller palette offset");

// @fnv 0x00c4b310
// pdb: BSUtilities::GetObjectByName | BSUtilities.obj
NiAVObject* __cdecl BSUtilities_GetObjectByName_00c4b310(NiAVObject* apScene, const char* apName, bool bTestScenegraph)
{
    if (!apScene || !apName)
        return nullptr;

    auto* manager = static_cast<NiControllerManager*>(apScene->GetController(&DAT_011f36ac));
    // The const name selects the virtual palette lookup at +0x8C.
    const NiFixedString name(apName);
    if (manager)
    {
        if (auto* object = manager->m_spControllerManager.m_pObject->FindAVObject(name))
            return object;
    }
    return bTestScenegraph ? apScene->GetObjectByName(name) : nullptr;
}
