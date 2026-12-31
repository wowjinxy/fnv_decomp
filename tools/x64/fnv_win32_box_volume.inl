#include "NiBoxBV.h"
#include "fnv_native_viewer_strings.inl"
#include "fnv_win32_volume_transform.h"
#include "fnv_win32_scene_basis.h"
#include "fnv_win32_collision_tables.h"
#include "NiViewerStrings.h"
#include <new>

static_assert(sizeof(NiBoxBV) == 0x40 && offsetof(NiBoxBV, m_kBox) == 4);

// EA0820 takes extents first. The four points precede them in memory.
NiBoxBV::NiBoxBV(const NiPoint3& extents, const NiPoint3& center,
                 const NiPoint3& x, const NiPoint3& y, const NiPoint3& z)
    : m_kBox{center, {x, y, z}, {extents.x, extents.y, extents.z}}
{
}

NiBoxBV::NiBoxBV()
    : NiBoxBV(FnvBasis::Point(FnvBasis::Ones), NiPoint3::ZERO,
              FnvBasis::UnitX(), FnvBasis::UnitY(), FnvBasis::UnitZ())
{
}

static NiBoxBV* CreateBox()
{
    void* mem = FnvMemory::Allocate(sizeof(NiBoxBV));
    return mem ? ::new (mem) NiBoxBV : nullptr;
}

// EA7490 (formerly the untyped NiRegisterBVStream).
NiBoundingVolume* __cdecl FnvCollision::LoadBox(NiStream& stream)
{
    auto* result = CreateBox();
    result->LoadBinary(stream);
    return result;
}

void NiBoxBV::LoadBinary(NiStream& stream)
{
    NiBoundingVolume::LoadBinary(stream);
    m_kBox.LoadBinary(stream);
}

void NiBoxBV::SaveBinary(NiStream& stream)
{
    NiBoundingVolume::SaveBinary(stream);
    m_kBox.SaveBinary(stream);
}

int NiBoxBV::F3() const { return 1; }
NiBoundingVolume* NiBoxBV::v6() { return CreateBox(); }

NiBoundingVolume* NiBoxBV::Clone()
{
    void* mem = FnvMemory::Allocate(sizeof(NiBoxBV));
    return mem ? ::new (mem) NiBoxBV(*this) : nullptr;
}

void NiBoxBV::Copy(const NiBoundingVolume& other)
{
    m_kBox = static_cast<const NiBoxBV&>(other).m_kBox;
}

void NiBoxBV::v5(NiBoundingVolume* model, void* transform)
{
    const auto& box = static_cast<NiBoxBV*>(model)->m_kBox;
    const auto& world = *static_cast<const NiTransform*>(transform);
    m_kBox.center = FnvCollision::WorldCenter(world, box.center);
    for (unsigned i = 0; i < 3; ++i) {
        m_kBox.axes[i] = FnvCollision::Rotate(world, box.axes[i]);
        m_kBox.extents[i] = world.m_fScale * box.extents[i];
    }
}

int NiBoxBV::IsEqual(const NiBoundingVolume& other) const
{
    return other.F3() == 1 && static_cast<const NiBoxBV&>(other).m_kBox == m_kBox;
}

bool NiBoxBV::IsDifferent(NiBoundingVolume* other) { return !IsEqual(*other); }

void NiBoxBV::AddViewerStrings(char* prefix, NiTPrimitiveArray<char*>* out)
{
    AppendViewerString(*reinterpret_cast<NiViewerStringsArray*>(out),
                       FormatViewerText(prefix, 10, "%s = BOX_BV"));
}
