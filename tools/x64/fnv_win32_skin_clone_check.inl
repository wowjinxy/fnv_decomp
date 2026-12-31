#include <cstring>
// A86830 calls A862D0 with an instance, not the NiSkinData itself.
// A53C30 tests object keys in the first map; a null mapped value is a hit.
bool NiSkinInstance::IsCloneable(CloningProcess& process)
{
    NiTPointerMap<NiObject*, NiObject*>* map;
    std::memcpy(&map, &process, sizeof(map));
    NiObject* mapped;
    if (map->GetAt(m_pRootParent, mapped))
        return true;
    const auto count = static_cast<NiSkinData*>(m_pSkinData.m_pObject)->m_uiBoneCount;
    for (unsigned i = 0; i < count; ++i) {
        std::memcpy(&map, &process, sizeof(map));
        if (map->GetAt(m_ppBones[i], mapped))
            return true;
    }
    return false;
}
