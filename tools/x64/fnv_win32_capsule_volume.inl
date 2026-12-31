#include "NiCapsuleBV.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_viewer_strings.inl"
#include "fnv_win32_volume_transform.h"
#include "fnv_win32_scene_basis.h"
#include "fnv_win32_collision_tables.h"
#include "NiViewerStrings.h"
#include <new>

static_assert(sizeof(NiCapsuleBV) == 0x3c);
static_assert(offsetof(NiCapsuleBV, m_kCenter) == 4 && offsetof(NiCapsuleBV, m_kAxis) == 0x10);
static_assert(offsetof(NiCapsuleBV, m_fExtent) == 0x1c && offsetof(NiCapsuleBV, m_kCapsule) == 0x20);

// E9F1B0: extent includes the end caps. Do not clamp the signed distance
// or normalize the supplied axis. Preserve the intermediate float product.
void NiCapsuleBV::UpdateSegment()
{
    const float half = m_fExtent - m_kCapsule.radius;
    auto& seg = m_kCapsule.segment;
    for (int i = 0; i < 3; ++i) {
        const float delta = m_kAxis.components[i] * half;
        seg.origin.components[i] = m_kCenter.components[i] - delta;
        seg.direction.components[i] = float(2.0 * delta);
    }
}

NiCapsuleBV::NiCapsuleBV()
    : m_kCenter(NiPoint3::ZERO), m_kAxis(FnvBasis::UnitX()), m_fExtent(1.0f)
{
    m_kCapsule.radius = 1.0f;
    UpdateSegment();
}

// EA0640 rebuilds the cached segment just like E9F280.
NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV& src)
    : m_kCenter(src.m_kCenter), m_kAxis(src.m_kAxis), m_fExtent(src.m_fExtent)
{
    m_kCapsule.radius = src.m_kCapsule.radius;
    UpdateSegment();
}

static NiCapsuleBV* CreateCapsule()
{
    void* mem = FnvMemory::Allocate(sizeof(NiCapsuleBV));
    return mem ? ::new (mem) NiCapsuleBV : nullptr;
}

// EA04B0 constructs the default segment before the load.
NiBoundingVolume* __cdecl FnvCollision::LoadCapsule(NiStream& stream)
{
    auto* result = CreateCapsule();
    result->LoadBinary(stream);
    return result;
}

void NiCapsuleBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    m_kCenter.LoadBinary(stream);
    m_kAxis.LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_fExtent);
    FnvStartup::ReadStreamValue(stream, m_kCapsule.radius);
    UpdateSegment();
}

void NiCapsuleBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    m_kCenter.SaveBinary(&stream);
    m_kAxis.SaveBinary(&stream);
    FnvStartup::WriteStreamValue(stream, m_fExtent);
    FnvStartup::WriteStreamValue(stream, m_kCapsule.radius);
}

int NiCapsuleBV::F3() const { return 2; }
NiBoundingVolume* NiCapsuleBV::v6() { return CreateCapsule(); }

NiBoundingVolume* NiCapsuleBV::Clone()
{
    void* mem = FnvMemory::Allocate(sizeof(NiCapsuleBV));
    return mem ? ::new (mem) NiCapsuleBV(*this) : nullptr;
}

void NiCapsuleBV::Copy(const NiBoundingVolume& other)
{
    const auto& src = static_cast<const NiCapsuleBV&>(other);
    m_kCenter = src.m_kCenter;
    m_kAxis = src.m_kAxis;
    m_fExtent = src.m_fExtent;
    m_kCapsule.radius = src.m_kCapsule.radius;
    UpdateSegment();
}

void NiCapsuleBV::TransformToWorld(const NiCapsuleBV& model, const NiTransform& world)
{
    m_kCenter = FnvCollision::WorldCenter(world, model.m_kCenter);
    m_kAxis = FnvCollision::Rotate(world, model.m_kAxis);
    m_fExtent = world.m_fScale * model.m_fExtent;
    m_kCapsule.radius = world.m_fScale * model.m_kCapsule.radius;
    UpdateSegment();
}

void NiCapsuleBV::v5(NiBoundingVolume* model, void* transform)
{
    TransformToWorld(*static_cast<NiCapsuleBV*>(model), *static_cast<NiTransform*>(transform));
}

int NiCapsuleBV::IsEqual(const NiBoundingVolume& other) const
{
    return other.F3() == 2 && static_cast<const NiCapsuleBV&>(other).m_kCapsule == m_kCapsule;
}

bool NiCapsuleBV::IsDifferent(NiBoundingVolume* other) { return !IsEqual(*other); }

void NiCapsuleBV::AddViewerStrings(char* prefix, NiTPrimitiveArray<char*>* out)
{
    AppendViewerString(*reinterpret_cast<NiViewerStringsArray*>(out),
                       FormatViewerText(prefix, 14, "%s = CAPSULE_BV"));
}
