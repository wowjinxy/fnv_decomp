#include "NiAVObjectPropertyLink.h"
#include "NiTPointerMap.h"
#include "fnv_win32_scene_lock.h"
#include <cstring>

// A5ABE0: tail to head, with the scene lock held across virtual calls.
// Only the seven searchable property types participate in this copy.
void NiAVObject::NiAVObject_CloneProperties(NiAVObject* dest, void* list, CloningProcess& process)
{
    using Properties = decltype(m_kPropertyList);
    static_assert(sizeof(Properties) == 12 && offsetof(Properties, m_pkTail) == 4);
    g_scenePropertyLock.Lock(nullptr);
    auto* link = static_cast<Properties*>(list)->m_pkTail;
    while (link) {
        NiProperty* property = link->m_element.m_pObject;
        link = link->m_pkPrev;
        if (!property || static_cast<int>(property->GetType()) >= 7)
            continue;

        // A5D3F0: respect an existing destination, otherwise use slot 18.
        NiTPointerMap<NiObject*, NiObject*>* map;
        std::memcpy(&map, &process, sizeof(map));
        NiObject* found;
        if (!map->GetAt(property, found))
            found = property->MakeClone(process);
        auto* clone = static_cast<NiProperty*>(found);
        if (static_cast<int>(clone->GetType()) >= 7)
            continue;

        NiPointer<NiProperty> hold(clone);
        AddPropertyLink(*dest, *clone);
    }
    g_scenePropertyLock.Unlock();
}
