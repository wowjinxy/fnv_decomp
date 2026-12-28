// PC virtual slots +08 (RTTI) and +60 (viewer strings).
#include "NiMatrix3.h"
#include "NiViewerStrings.h"
#include <cstddef>
#include <cstring>

static_assert(offsetof(BSMultiBoundAABB, Center) == 0x0c);
static_assert(offsetof(BSMultiBoundAABB, HalfExtents) == 0x18);
static_assert(offsetof(BSMultiBoundOBB, axis) == 0x24);
static_assert(offsetof(BSMultiBoundSphere, Center) == 0x0c);
static_assert(offsetof(BSMultiBoundSphere, Radius) == 0x18);
static_assert(offsetof(BSMultiBoundCapsule, PointA) == 0x0c);
static_assert(offsetof(BSMultiBoundCapsule, PointB) == 0x18);
static_assert(offsetof(BSMultiBoundCapsule, Radius) == 0x24);

const NiRTTI* BSMultiBoundShape::GetRTTI() const { return &cellShapeType; } // 00C4FB00

// 00C4FAB0 forwards without adding a separate shape title.
void BSMultiBoundShape::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
}

// 00C38220. The PC array helper 0096A610 inserts at size, not in a hole.
void BSMultiBoundAABB::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSMultiBoundShape::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, cellBoxType);
    AppendViewerString(*strings, Center.GetViewerString_00a59af0("Center"));
    AppendViewerString(*strings, HalfExtents.GetViewerString_00a59af0("Half Extents"));
}

// 00C36580
void BSMultiBoundOBB::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSMultiBoundAABB::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, cellOrientedBoxType);
    NiMatrix3 axes;
    static_assert(sizeof(axes.m_pEntry) == sizeof(axis));
    std::memcpy(axes.m_pEntry, axis, sizeof(axis));
    AppendViewerString(*strings, axes.GetViewerString("Axis"));
}

// 00C4FE30
void BSMultiBoundSphere::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSMultiBoundShape::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, cellSphereType);
    AppendViewerString(*strings, Center.GetViewerString_00a59af0("Center"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("Radius", Radius));
}

// 00C61120
void BSMultiBoundCapsule::GetViewerStrings(NiViewerStringsArray* strings)
{
    BSMultiBoundShape::GetViewerStrings(strings);
    AppendNativeViewerTitle(strings, cellCapsuleType);
    AppendViewerString(*strings, PointA.GetViewerString_00a59af0("PointA"));
    AppendViewerString(*strings, PointB.GetViewerString_00a59af0("PointB"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("Radius", Radius));
}
