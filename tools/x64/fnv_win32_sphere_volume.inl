#include "fnv_win32_collision_tables.h"
#include "fnv_native_viewer_strings.inl"
#include "fnv_native_stream_bytes.h"
#include "NiViewerStrings.h"
#include <new>

static_assert(sizeof(NiSphereBV) == 20 && offsetof(NiSphereBV, m_kSphere) == 4);
static_assert(sizeof(NiSphere) == 16 && offsetof(NiSphere, m_fRadius) == 12);

// EAB8A0. This entry also initializes caller-owned and static storage.
NiSphereBV* __fastcall InitSphereFromParams(NiSphereBV* self, void*, float radius, const int* center)
{
    auto* sphere = ::new (self) NiSphereBV;
    memcpy(&sphere->m_kSphere, center, sizeof(NiPoint3));
    sphere->m_kSphere.m_fRadius = radius;
    return sphere;
}

namespace fnv_00eac1d0 {
void* __fastcall InitAndMaybeFree(NiBoundingVolume* self, void*, bool release)
{
    if (release)
        delete self;
    else
        self->~NiBoundingVolume();
    return self;
}
}

namespace fnv_00eac200 {
NiSphereBV* CreateNiBoundingVolume()
{
    auto* mem = static_cast<NiSphereBV*>(FnvMemory::Allocate(sizeof(NiSphereBV)));
    return mem ? InitSphereFromParams(mem, nullptr, 1.0f,
                        reinterpret_cast<const int*>(&NiPoint3::ZERO)) : nullptr;
}
}

// EAC170: unlike the legacy converter, allocate before reading the payload.
NiBoundingVolume* __cdecl FnvCollision::LoadSphere(NiStream& stream)
{
    auto* sphere = fnv_00eac200::CreateNiBoundingVolume();
    sphere->LoadBinary(stream);
    return sphere;
}

// EACB00: lozenge (center, two axes, two extents, radius) becomes a sphere.
NiBoundingVolume* __cdecl FnvCollision::LoadLozenge(NiStream& stream)
{
    NiPoint3 center, axis0, axis1;
    center.LoadBinary(stream);
    axis0.LoadBinary(stream);
    axis1.LoadBinary(stream);
    float extent0, extent1, radius;
    FnvStartup::ReadStreamValue(stream, extent0);
    FnvStartup::ReadStreamValue(stream, extent1);
    FnvStartup::ReadStreamValue(stream, radius);
    auto* mem = static_cast<NiSphereBV*>(FnvMemory::Allocate(sizeof(NiSphereBV)));
    return mem ? InitSphereFromParams(mem, nullptr, radius,
                        reinterpret_cast<const int*>(&center)) : nullptr;
}

void NiSphereBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    m_kSphere.LoadBinary(stream);
}

void NiSphereBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    m_kSphere.SaveBinary(stream);
}

int NiSphereBV::F3() const { return 0; }

void NiSphereBV::v5(NiBoundingVolume* model, void* world)
{
    TransformBound(this, nullptr, *model, *static_cast<SphereBVTransform*>(world));
}

NiBoundingVolume* NiSphereBV::v6() { return fnv_00eac200::CreateNiBoundingVolume(); }

NiBoundingVolume* NiSphereBV::Clone()
{
    void* mem = FnvMemory::Allocate(sizeof(NiSphereBV));
    return mem ? ::new (mem) NiSphereBV(*this) : nullptr;
}

void NiSphereBV::Copy(const NiBoundingVolume& other)
{
    m_kSphere = static_cast<const NiSphereBV&>(other).m_kSphere;
}

// EAB820 / A92660: check the type before accessing the other payload.
int NiSphereBV::IsEqual(const NiBoundingVolume& other) const
{
    if (other.F3() != 0)
        return 0;
    const auto& s = static_cast<const NiSphereBV&>(other).m_kSphere;
    return s.m_kCenter == m_kSphere.m_kCenter && s.y == m_kSphere.y &&
           s.z == m_kSphere.z && s.m_fRadius == m_kSphere.m_fRadius;
}

bool NiSphereBV::IsDifferent(NiBoundingVolume* other)
{
    return !IsEqual(*other);
}

// EACBE0. The radius is truncated to hundredths, not rounded.
void NiSphereBV::AddViewerStrings(char* prefix, NiTPrimitiveArray<char*>* output)
{
    auto& strings = *reinterpret_cast<NiViewerStringsArray*>(output);
    AppendViewerString(strings, FormatViewerText(prefix, 13, "%s = SPHERE_BV"));
    NiPoint3 center;
    memcpy(&center, &m_kSphere, sizeof(center));
    AppendViewerString(strings, center.GetViewerString_00a59af0("     center"));
    const int scaled = int(double(m_kSphere.m_fRadius) * 100.0);
    AppendViewerString(strings, FormatViewerLine(prefix, 30, "     radius = %g", scaled / 100.0));
}
