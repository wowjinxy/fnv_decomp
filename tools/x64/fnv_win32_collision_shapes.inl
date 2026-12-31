#include "fnv_win32_collision_shapes.h"

// EB60E0, EAE690, EAE520: compare floats, not object representations.
static bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

bool NiSegment::operator==(const NiSegment& b) const
{
    return SamePoint(origin, b.origin) && SamePoint(direction, b.direction);
}

bool NiCapsule::operator==(const NiCapsule& b) const
{
    return segment == b.segment && radius == b.radius;
}

bool NiBox::operator==(const NiBox& b) const
{
    if (!SamePoint(center, b.center))
        return false;
    for (unsigned i = 0; i < 3; ++i)
        if (!SamePoint(axes[i], b.axes[i]) || extents[i] != b.extents[i])
            return false;
    return true;
}
