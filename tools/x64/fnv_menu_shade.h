#pragma once
#include "NiAVObject.h"
#include "NiShadeProperty.h"

// Both menus repeat the attached-property lookup at each decision.
// 00441110 reads a signed int; the result of the last search is borrowed.
static_assert(offsetof(NiShadeProperty, iShaderPropertyType) == 0x1C);
static_assert(NiProperty::SHADE == 3);
inline NiProperty* FnvMenuShade(void* scene)
{
    auto* object = static_cast<NiAVObject*>(scene);
    if (!object->GetProperty(NiProperty::SHADE))
        return nullptr;
    if (static_cast<NiShadeProperty*>(object->GetProperty(NiProperty::SHADE))->iShaderPropertyType < 8)
        return nullptr;
    if (static_cast<NiShadeProperty*>(object->GetProperty(NiProperty::SHADE))->iShaderPropertyType > 12)
        return nullptr;
    return object->GetProperty(NiProperty::SHADE);
}
