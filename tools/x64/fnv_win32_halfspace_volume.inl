#include "fnv_native_stream_bytes.h"
#include "fnv_native_viewer_strings.inl"
#include "fnv_win32_collision_tables.h"
#include "NiViewerStrings.h"
#include <new>

static_assert(sizeof(NiHalfSpaceBV) == 0x20);
static_assert(offsetof(NiHalfSpaceBV, m_kHalfSpacePlane) == 4);
static_assert(offsetof(NiHalfSpaceBV, m_kCenter) == 0x14);
static_assert(sizeof(AffineMatrix) == 0x34 && offsetof(AffineMatrix, scale) == 0x30);

// E9E680 sets both the center and the normalized plane. E9E730 clones the
// stored plane instead of recomputing the constant from the center.
NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3& center, const NiPoint3& normal)
    : m_kCenter(center)
{
    NiPlane plane;
    plane.m_kNormal = normal.x;
    plane.y = normal.y;
    plane.z = normal.z;
    plane.m_fConstant = center.x * normal.x + center.y * normal.y + center.z * normal.z;
    SetFromPlane(&plane);
}

NiHalfSpaceBV::NiHalfSpaceBV(const NiHalfSpaceBV& other)
{
    SetFromPlane(&other.m_kHalfSpacePlane);
    m_kCenter = other.m_kCenter;
}

NiHalfSpaceBV::~NiHalfSpaceBV() = default;
int NiHalfSpaceBV::F3() const { return 5; } // E9E670

// E9E700 / E9E780: 011A9478 = positive Y, not the X axis used by capsules.
static NiHalfSpaceBV* CreateHalfSpace()
{
    void* mem = FnvMemory::Allocate(sizeof(NiHalfSpaceBV));
    NiPoint3 up;
    up.x = up.z = 0.0f;
    up.y = 1.0f;
    return mem ? ::new (mem) NiHalfSpaceBV(NiPoint3::ZERO, up) : nullptr;
}

NiBoundingVolume* __cdecl FnvCollision::LoadHalfSpace(NiStream& stream)
{
    auto* result = CreateHalfSpace();
    result->LoadBinary(stream);
    return result;
}

NiBoundingVolume* NiHalfSpaceBV::v6() { return CreateHalfSpace(); }

NiBoundingVolume* NiHalfSpaceBV::Clone()
{
    void* mem = FnvMemory::Allocate(sizeof(NiHalfSpaceBV));
    return mem ? ::new (mem) NiHalfSpaceBV(*this) : nullptr;
}

// E9CC10 is a tail call to E9CBB0. Like E9CC60 it leaves the center alone.
void NiHalfSpaceBV::Copy(const NiBoundingVolume& other)
{
    SetFromPlane(&static_cast<const NiHalfSpaceBV&>(other).m_kHalfSpacePlane);
}

void NiHalfSpaceBV::v5(NiBoundingVolume* model, void* transform)
{
    TransformPlane(*static_cast<NiHalfSpaceBV*>(model), *static_cast<AffineMatrix*>(transform));
}

// E9CC20 compares the four plane coefficients only.
int NiHalfSpaceBV::IsEqual(const NiBoundingVolume& other) const
{
    return other.F3() == 5 &&
           static_cast<const NiHalfSpaceBV&>(other).m_kHalfSpacePlane == m_kHalfSpacePlane;
}

bool NiHalfSpaceBV::IsDifferent(NiBoundingVolume* other)
{
    return !IsEqual(*other);
}

// A69AC0 also handles NiSphere. Do not normalize on input.
void NiPlane::LoadBinary(NiStream& stream)
{
    FnvStartup::ReadStreamValue(stream, m_kNormal);
    FnvStartup::ReadStreamValue(stream, y);
    FnvStartup::ReadStreamValue(stream, z);
    FnvStartup::ReadStreamValue(stream, m_fConstant);
}

void NiHalfSpaceBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    m_kHalfSpacePlane.LoadBinary(stream);
    m_kCenter.LoadBinary(stream);
}

void NiHalfSpaceBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_kHalfSpacePlane.m_kNormal);
    FnvStartup::WriteStreamValue(stream, m_kHalfSpacePlane.y);
    FnvStartup::WriteStreamValue(stream, m_kHalfSpacePlane.z);
    FnvStartup::WriteStreamValue(stream, m_kHalfSpacePlane.m_fConstant);
    m_kCenter.SaveBinary(&stream);
}

void NiHalfSpaceBV::AddViewerStrings(char* prefix, NiTPrimitiveArray<char*>* output)
{
    AppendViewerString(*reinterpret_cast<NiViewerStringsArray*>(output),
                       FormatViewerText(prefix, 16, "%s = HALFSPACE_BV"));
}
