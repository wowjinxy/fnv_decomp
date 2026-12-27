#include "BGSTerrainManager.h"
#include <cstddef>

static_assert(offsetof(BGSTerrainManager, pRootNode) == 4);

// 00454B70 on the terrain manager, independent of the two LOD scene nodes.
bool BGSTerrainManager::GetHasLOD()
{
    return pRootNode != nullptr;
}
