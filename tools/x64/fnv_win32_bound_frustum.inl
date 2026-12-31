// PC multibound slots 39 (not culled) and 40 (fully inside).
#include "NiFrustumPlanes.h"
#include "fnv_marker_overlap.h"

static_assert(sizeof(NiFrustumPlanes) == 0x64 && offsetof(NiFrustumPlanes, m_uiActivePlanes) == 0x60);
static_assert(sizeof(NiPlane) == 0x10 && offsetof(NiPlane, m_fConstant) == 0x0c);

// 004B6100. The dot product rounds to float *before* subtracting the
// constant. At radius zero the negative-side test takes priority.
int NiBound::WhichSide(const NiPlane& plane)
{
    const float distance = BoundDot(m_kCenter, plane.m_kNormal, plane.y, plane.z) - plane.m_fConstant;
    if (distance <= -m_fRadius)
        return 2;
    return distance >= m_fRadius ? 1 : 0;
}

namespace {
bool TestSpherePlanes(const BSMultiBoundSphere& sphere, const NiFrustumPlanes& planes, bool complete)
{
    NiBound bound;
    bound.m_kCenter = sphere.Center;
    bound.m_fRadius = sphere.Radius;
    for (unsigned i = 0; i < 6; ++i) {
        if (!(planes.m_uiActivePlanes & (1u << i)))
            continue;
        const int side = bound.WhichSide(planes.m_akCullingPlanes[i]);
        if (complete ? side != 1 : side == 2)
            return false;
    }
    return true;
}

bool TestBoxPlanes(const FnvCellScene::Box& box, const NiFrustumPlanes& planes, bool complete)
{
    NiPoint3 corners[8];
    for (unsigned i = 0; i < 8; ++i)
        box.Vertex(i, corners[i]);
    const bool flat = !complete && box.extent[2] == 0;
    for (unsigned i = 0; i < 6; ++i) {
        if (!(planes.m_uiActivePlanes & (1u << i)))
            continue;
        const auto& plane = planes.m_akCullingPlanes[i];
        bool outside = true;
        for (unsigned j = flat ? 1 : 0; j < 8; j += flat ? 2 : 1) {
            const auto& p = corners[j];
            // 0049DA80 subtracts the constant before rounding, unlike WhichSide.
            const float d = static_cast<float>(double(plane.m_kNormal) * p.x +
                double(plane.y) * p.y + double(plane.z) * p.z - plane.m_fConstant);
            if (d < 0) {
                if (complete)
                    return false;
            } else {
                outside = false;
            }
        }
        if (outside)
            return false;
    }
    return true;
}
}

// @fnv 0x00c50210
bool BSMultiBoundSphere::WithinFrustum(const NiFrustumPlanes& planes)
{
    return TestSpherePlanes(*this, planes, false);
}

// @fnv 0x00c502a0
bool BSMultiBoundSphere::CompletelyWithinFrustum(const NiFrustumPlanes& planes)
{
    return TestSpherePlanes(*this, planes, true);
}

// @fnv 0x00c387f0
bool BSMultiBoundAABB::WithinFrustum(const NiFrustumPlanes& planes)
{
    return TestBoxPlanes({Center, HalfExtents}, planes, false);
}

// @fnv 0x00c38920
bool BSMultiBoundAABB::CompletelyWithinFrustum(const NiFrustumPlanes& planes)
{
    return TestBoxPlanes({Center, HalfExtents}, planes, true);
}

// @fnv 0x00c36f20
bool BSMultiBoundOBB::WithinFrustum(const NiFrustumPlanes& planes)
{
    return TestBoxPlanes({Center, HalfExtents, axis}, planes, false);
}

// @fnv 0x00c37050
bool BSMultiBoundOBB::CompletelyWithinFrustum(const NiFrustumPlanes& planes)
{
    return TestBoxPlanes({Center, HalfExtents, axis}, planes, true);
}

// @fnv 0x00c61230
bool BSMultiBoundCapsule::WithinFrustum(const NiFrustumPlanes&)
{
    return false;
}

// @fnv 0x00c61240
bool BSMultiBoundCapsule::CompletelyWithinFrustum(const NiFrustumPlanes&)
{
    return false;
}
