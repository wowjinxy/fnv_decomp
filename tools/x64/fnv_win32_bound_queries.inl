// PC virtual slots 38 and 41: sphere classification and world bound output.
#include <cmath>
#include "NiBound.h"

static_assert(sizeof(NiBound) == 16 && offsetof(NiBound, m_fRadius) == 12);
static_assert(offsetof(BSMultiBoundOBB, axis) == 0x24);

namespace {
// 00457990 and 004B6190 round the three-term sum to float before
// returning the dot product or taking the square root.
float BoundDot(const NiPoint3& p, float x, float y, float z)
{
    return static_cast<float>(double(p.x) * x + double(p.y) * y + double(p.z) * z);
}

float BoundLength(const NiPoint3& p)
{
    return static_cast<float>(std::sqrt(double(BoundDot(p, p.x, p.y, p.z))));
}

int TestBoxSphere(const BSMultiBoundAABB& box, const float (*axes)[3], const NiBound& target)
{
    const auto& p = target.m_kCenter;
    const auto& c = box.Center;
    const double r = target.m_fRadius;
    bool inside = true, intersects = true;
    for (unsigned i = 0; i < 3 && (inside || intersects); ++i) {
        float separation;
        if (axes) {
            // C365F0 projects each position separately onto a matrix column.
            const float x = axes[0][i], y = axes[1][i], z = axes[2][i];
            const float center = BoundDot(c, x, y, z);
            separation = BoundDot(p, x, y, z) - center;
        } else {
            separation = p.components[i] - c.components[i];
        }
        const double d = std::fabs(separation);
        const double e = box.HalfExtents.components[i];
        inside = inside && d - (e - r) <= 0;
        intersects &= d - (e + r) <= 0;
    }
    return inside ? 2 : intersects ? 1 : 0;
}
}

// @fnv 0x00c382b0
int BSMultiBoundAABB::CheckBound(const NiBound& target)
{
    return TestBoxSphere(*this, nullptr, target);
}

// @fnv 0x00c365f0
int BSMultiBoundOBB::CheckBound(const NiBound& target)
{
    return TestBoxSphere(*this, axis, target);
}

// @fnv 0x00c4fed0
int BSMultiBoundSphere::CheckBound(const NiBound& target)
{
    NiPoint3 delta;
    delta.x = Center.x - target.m_kCenter.x;
    delta.y = Center.y - target.m_kCenter.y;
    delta.z = Center.z - target.m_kCenter.z;
    const double d = BoundLength(delta);
    const double r = target.m_fRadius;
    if (d - (Radius - r) <= 0)
        return 2;
    return d - (Radius + r) <= 0 ? 1 : 0;
}

// @fnv 0x00c389e0
void BSMultiBoundAABB::GetNiBound(NiBound& result)
{
    const float radius = BoundLength(HalfExtents);
    result.m_kCenter = Center;
    result.m_fRadius = radius;
}

// @fnv 0x00c37110
void BSMultiBoundOBB::GetNiBound(NiBound& result)
{
    BSMultiBoundAABB::GetNiBound(result);
}

// @fnv 0x00c50330
void BSMultiBoundSphere::GetNiBound(NiBound& result)
{
    const float radius = Radius;
    result.m_kCenter = Center;
    result.m_fRadius = radius;
}

// The PC capsule table supplies distinct routines for these slots.
// C611E0 clears EAX; C61250 leaves the caller's bound unchanged.
// @fnv 0x00c611e0
int BSMultiBoundCapsule::CheckBound(const NiBound&) { return 0; }

// @fnv 0x00c61250
void BSMultiBoundCapsule::GetNiBound(NiBound&) {}
