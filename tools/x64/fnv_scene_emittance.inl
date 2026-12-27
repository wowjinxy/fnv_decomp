#include "BSShaderProperty.h"

// 00569410: inspect the first attached shade property, not the cache.
static_assert(NiProperty::SHADE == 3);
bool __cdecl FindEmittanceProperty(NiAVObject* object)
{
    if (!object)
        return false;
    auto* property = static_cast<BSShaderProperty*>(object->GetProperty(NiProperty::SHADE));
    if (property && property->GetFlag(29))
        return true;
    if (auto* node = object->IsSceneNode()) {
        const auto count = FnvSceneSlots::Size(node);
        for (unsigned i = 0; i < count; ++i)
            if (FindEmittanceProperty(FnvSceneSlots::At(node, i)))
                return true;
    }
    return false;
}
