#include "fnv_scene_controllers.h"
#include "NiNode.h"
#include "NiProperty.h"
#include "NiTListItem.h"

// 00565580: query controller *presence*, independent of update flags.
// 00430830 on an AV object returns the property list, not a rotation.
static_assert(offsetof(NiObjectNET, m_spControllers) == 0x0C);
static_assert(offsetof(NiAVObject, m_kPropertyList) == 0x24);
static_assert(offsetof(NiNode, m_kChildren) == 0x9C);
static_assert(offsetof(decltype(NiNode::m_kChildren), m_usSize) == 0x0A);
static_assert(offsetof(NiTListItem<NiPointer<NiProperty>>, m_element) == 8);

bool __cdecl TESObjectREFR_HasTimeControllers(NiAVObject* object)
{
    if (!object)
        return false;
    if (object->m_spControllers)
        return true;
    for (auto* item = object->m_kPropertyList.m_pkHead; item; item = item->m_pkNext) {
        const auto* property = item->m_element.m_pObject;
        if (property && property->m_spControllers)
            return true;
    }
    if (auto* node = object->IsSceneNode()) {
        // 0043B480 snapshots the slot count, not the occupied count.
        const unsigned count = node->m_kChildren.m_usSize;
        for (unsigned i = 0; i < count; ++i)
            if (TESObjectREFR_HasTimeControllers(node->m_kChildren.m_pBase[i].m_pObject))
                return true;
    }
    return false;
}
