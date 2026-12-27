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

// 00965620 borrows this position. Keep the const vector overloads.
inline const NiPoint3& WorldCenter(const void* node)
{
    return WorldBound(node)->m_kCenter;
}

// Local, by-value views copied by the PC actor and decal code.
template<class Out, class In>
inline void CopyCenter(Out& out, const In& in)
{
    static_assert(sizeof(Out) == 12 && sizeof(In) == 12);
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

template<class Point>
struct BoundSnapshot {
    Point center;
    float radius;
};

template<class Point = NiPoint3>
inline BoundSnapshot<Point> Snapshot(const void* node)
{
    static_assert(sizeof(Point) == 12 && offsetof(Point, x) == 0 &&
                  offsetof(Point, y) == 4 && offsetof(Point, z) == 8);
    BoundSnapshot<Point> result;
    CopySceneBound(result, WorldBound(node));
    return result;
}
}
