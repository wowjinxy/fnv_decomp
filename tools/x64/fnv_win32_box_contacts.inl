#include "fnv_win32_box_queries.h"
#include "fnv_win32_pair_contact.h"
#include "fnv_win32_collision_pairs.h"
#include <cmath>
#include <float.h>

namespace FnvCollision
{
static float AxisDot(const NiPoint3& a, const NiPoint3& b)
{
    return float(double(a.x)*b.x + double(a.y)*b.y + double(a.z)*b.z);
}

// EA3A60: only unitize if the result is not a single signed axis.
NiPoint3 BoxFaceNormal(const NiBox& bounds, int x, int y, int z, NiPoint3 motion)
{
    NiPoint3 n = NiPoint3::ZERO;
    const bool stationary = motion.x == 0 && motion.y == 0 && motion.z == 0;
    const int side[] = {x, y, z};
    int count = 0;
    for (int i = 0; i < 3; ++i)
    {
        const auto& axis = bounds.axes[i];
        if (stationary || std::fabs(AxisDot(axis, motion)) > FLT_EPSILON)
        {
            if (side[i] == 1 || side[i] == -1)
            {
                n += side[i] == 1 ? axis : -axis;
                ++count;
            }
        }
    }
    if (count != 1)
        n.Unitize();
    return n;
}

// EA2030: an inside center short-circuits only the boolean test.
bool __cdecl BoxCapsule(float duration, void* a, void* v, void* b, void* w)
{
    const auto& box = *static_cast<const NiBoxBV*>(a);
    const auto& capsule = *static_cast<const NiCapsuleBV*>(b);
    const auto& bounds = box.m_kBox;
    const NiPoint3 delta = capsule.m_kCenter - bounds.center;
    if (std::fabs(AxisDot(bounds.axes[0], delta)) <= bounds.extents[0] &&
        std::fabs(AxisDot(bounds.axes[1], delta)) <= bounds.extents[1] &&
        std::fabs(AxisDot(bounds.axes[2], delta)) <= bounds.extents[2])
        return true;

    BoxCapsuleQuery query(box, capsule, duration, .001f, .0001f, 32);
    query.Test(*static_cast<const NiPoint3*>(v), *static_cast<const NiPoint3*>(w));
    return query.state == Intersector::Overlap || query.state == Intersector::Contact;
}

// EA3950 and EA3C50
bool __cdecl FindBoxSphere(float t, void* a, void* v, void* b, void* w,
    float* time, void* point, bool normals, void* n0, void* n1)
{
    return PairContact<BoxSphereQuery, NiBoxBV>(t, a, v, *static_cast<const NiSphereBV*>(b),
                                                w, time, point, normals, n0, n1);
}

bool __cdecl FindBoxCapsule(float t, void* a, void* v, void* b, void* w,
    float* time, void* point, bool normals, void* n0, void* n1)
{
    return PairContact<BoxCapsuleQuery, NiBoxBV>(t, a, v, *static_cast<const NiCapsuleBV*>(b),
                                                 w, time, point, normals, n0, n1);
}
}
