#pragma once
#include "fnv_scene_bounds.h"
#include "NiAVObject.h"

namespace FnvScene {
// The matching units use partial views for these scene objects.
// The PC call receives the original node, without a base adjustment.
inline NiBound* WorldBound(void* node)
{
    return &static_cast<NiAVObject*>(node)->GetBoundingVolume();
}
inline const NiBound* WorldBound(const void* node)
{
    return &static_cast<const NiAVObject*>(node)->NiAVObject_GetWorldBound();
}
}
