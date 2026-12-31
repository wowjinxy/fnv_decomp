#pragma once
#include "fnv_win32_intersector.h"

namespace FnvCollision
{
// E9F400, E9F510, EA3950 and EA3C50 have the same output contract.
template<class Query, class First, class Other>
inline bool PairContact(float duration, void* first, void* v, const Other& second, void* w,
                           float* time, void* point, bool normals, void* n0, void* n1)
{
    Query query(*static_cast<const First*>(first), second, duration, 0.001f, 0.0001f, 32);
    query.Find(*static_cast<const NiPoint3*>(v), *static_cast<const NiPoint3*>(w));
    *time = query.time;
    if (query.state != Intersector::Overlap && query.state != Intersector::Contact)
        return false;
    *static_cast<NiPoint3*>(point) = query.point;
    if (normals)
    {
        *static_cast<NiPoint3*>(n0) = query.normal;
        *static_cast<NiPoint3*>(n1) = -query.normal;
    }
    return true;
}
}
