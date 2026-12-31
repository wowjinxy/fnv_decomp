// Win32 NiScreenLODData: stream registration A89FBF, vtable 010A051C.
#include "NiScreenLODData.h"
#include "NiLODNode.h"
#include "NiCamera.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_native_nistream.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_viewer_strings.inl"
#include <cmath>
#include <memory>
#include <new>
#include <stdexcept>

void AppendNativeViewerTitle(NiViewerStringsArray*, const NiRTTI&);

static_assert(sizeof(NiScreenLODData) == 0x30);
static_assert(offsetof(NiScreenLODData, m_kBound) == 8);
static_assert(offsetof(NiScreenLODData, m_kWorldBound) == 0x18);
static_assert(offsetof(NiScreenLODData, m_uiProportionCount) == 0x28);
static_assert(offsetof(NiScreenLODData, m_pfProportions) == 0x2C);
static_assert(offsetof(NiCamera, m_kViewFrustum) == 0xDC);
static_assert(offsetof(NiCamera, m_fLODAdjust) == 0x110);

// PC 011F5EE8, initialized at FB6390.
const NiRTTI NiScreenLODData::ms_RTTI("NiScreenLODData", &NiLODData::ms_RTTI);

// @fnv 0x00a95cb0
const NiRTTI* NiScreenLODData::GetRTTI() const { return &ms_RTTI; }

// @fnv 0x00a95f20
NiObject* __cdecl NiScreenLODData_CreateObject() { return new NiScreenLODData; }

// @fnv 0x00a95cc0
NiScreenLODData::NiScreenLODData() : m_uiProportionCount(0), m_pfProportions(nullptr)
{
    m_kBound.m_kCenter.x = m_kBound.m_kCenter.y = m_kBound.m_kCenter.z = 0;
    m_kBound.m_fRadius = 0;
    m_kWorldBound = m_kBound;
}

// @fnv 0x00a95d20
NiScreenLODData::~NiScreenLODData()
{
    _NiFree_00aa10f0(m_pfProportions);
}

// @fnv 0x00a95d60
void NiScreenLODData::SetProportionCount(unsigned count)
{
    if (count == m_uiProportionCount)
        return;
    float* values = nullptr;
    if (count)
    {
        if (count > UINT_MAX / sizeof(float))
            throw std::bad_alloc();
        values = static_cast<float*>(_NiMalloc_00aa1070(count * sizeof(float)));
        if (!values)
            throw std::bad_alloc();
        const unsigned keep = count < m_uiProportionCount ? count : m_uiProportionCount;
        if (keep)
            std::memcpy(values, m_pfProportions, keep * sizeof(float));
    }
    _NiFree_00aa10f0(m_pfProportions);
    m_pfProportions = values;
    m_uiProportionCount = count;
}

// Both paths leave the cached world bound at its constructor value.
NiScreenLODData* NiScreenLODData::CopyLocalData() const
{
    auto copy = std::make_unique<NiScreenLODData>();
    copy->m_kBound = m_kBound;
    copy->SetProportionCount(m_uiProportionCount);
    if (m_uiProportionCount)
        std::memcpy(copy->m_pfProportions, m_pfProportions, m_uiProportionCount * sizeof(float));
    return copy.release();
}

// @fnv 0x00a96030
NiObject* NiScreenLODData::MakeClone(CloningProcess&) { return CopyLocalData(); }

// @fnv 0x00a95f40
NiLODData* NiScreenLODData::Duplicate() { return CopyLocalData(); }

// @fnv 0x00a95c80
int NiScreenLODData::GetLODIndex(int index) const
{
    if (index < 0)
        return 0;
    const int count = static_cast<int>(m_uiProportionCount);
    return index < count ? index : count;
}

// @fnv 0x00a961a0
void NiScreenLODData::UpdateWorldData(NiLODNode* node)
{
    if (m_kBound.m_fRadius != 0)
    {
        m_kWorldBound.Update(m_kBound, node->m_kWorld);
        return;
    }

    // A95FB0: derive a local bound once from the updated children.
    node->UpdateChildrenWorldData();
    m_kWorldBound.m_fRadius = 0;
    for (unsigned i = 0; i < node->m_kChildren.m_usSize; ++i)
    {
        auto* child = node->m_kChildren.m_pBase[i].m_pObject;
        if (child)
            m_kWorldBound.Merge(static_cast<const NiBound*>(&child->GetBoundingVolume()));
    }
    NiTransform inverse;
    node->m_kWorld.CalculateInverse(inverse);
    m_kBound.Update(m_kWorldBound, inverse);
}

// @fnv 0x00a95de0
int NiScreenLODData::GetLODLevel(const NiCamera* camera, NiLODNode*) const
{
    const auto& eye = camera->m_kWorld.m_Translate;
    const auto& center = m_kWorldBound.m_kCenter;
    const float dx = center.x - eye.x, dy = center.y - eye.y, dz = center.z - eye.z;
    const float squared = float(double(dx) * dx + double(dy) * dy + double(dz) * dz);
    const float distance = std::sqrt(squared);
    const float radius = m_kWorldBound.m_fRadius;
    if (distance < radius || distance <= 1.e-6f)
        return 0;
    const auto& view = camera->m_kViewFrustum;
    const float ratio = view.ortho ? radius : radius / distance;
    const float width = float(2.0 / (double(view.right) - view.left));
    const float height = float(2.0 / (double(view.top) - view.bottom));
    const float projected = float(double(width > height ? width : height) * ratio * camera->m_fLODAdjust);
    for (unsigned i = 0; i < m_uiProportionCount; ++i)
        if (m_pfProportions[i] <= projected)
            return i;
    return m_uiProportionCount;
}

// @fnv 0x00a961d0
void NiScreenLODData::LoadBinary(NiStream& stream)
{
    NiLODData::LoadBinary(stream);
    const auto read = [&stream](NiBound& bound) {
        FnvStartup::ReadStreamValue(stream, bound.m_kCenter.x);
        FnvStartup::ReadStreamValue(stream, bound.m_kCenter.y);
        FnvStartup::ReadStreamValue(stream, bound.m_kCenter.z);
        FnvStartup::ReadStreamValue(stream, bound.m_fRadius);
    };
    read(m_kBound);
    read(m_kWorldBound);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    if (count > 0x10000000u / sizeof(float) ||
        count > FnvNif::RemainingBlockBytes(stream) / sizeof(float))
        throw std::length_error("Invalid NIF screen LOD proportion count");
    SetProportionCount(count);
    for (unsigned i = 0; i < count; ++i)
        FnvStartup::ReadStreamValue(stream, m_pfProportions[i]);
}

// @fnv 0x00a960a0
void NiScreenLODData::SaveBinary(NiStream& stream)
{
    NiLODData::SaveBinary(stream);
    const auto write = [&stream](const NiBound& bound) {
        FnvStartup::WriteStreamValue(stream, bound.m_kCenter.x);
        FnvStartup::WriteStreamValue(stream, bound.m_kCenter.y);
        FnvStartup::WriteStreamValue(stream, bound.m_kCenter.z);
        FnvStartup::WriteStreamValue(stream, bound.m_fRadius);
    };
    write(m_kBound);
    write(m_kWorldBound);
    FnvStartup::WriteStreamValue(stream, m_uiProportionCount);
    for (unsigned i = 0; i < m_uiProportionCount; ++i)
        FnvStartup::WriteStreamValue(stream, m_pfProportions[i]);
}

// @fnv 0x00a96130
bool NiScreenLODData::IsEqual(NiObject* object) const
{
    const auto* other = static_cast<const NiScreenLODData*>(object);
    if (!(m_kBound == other->m_kBound) || !(m_kWorldBound == other->m_kWorldBound) ||
        m_uiProportionCount != other->m_uiProportionCount)
        return false;
    for (unsigned i = 0; i < m_uiProportionCount; ++i)
        if (m_pfProportions[i] != other->m_pfProportions[i])
            return false;
    return true;
}

// @fnv 0x00a96270
void NiScreenLODData::GetViewerStrings(NiViewerStringsArray* strings)
{
    AppendNativeViewerTitle(strings, ms_RTTI);
    AppendViewerString(*strings, m_kBound.GetViewerString_00a7fb20("Bound"));
    AppendViewerString(*strings, m_kWorldBound.GetViewerString_00a7fb20("World Bound"));
    for (unsigned i = 0; i < m_uiProportionCount; ++i)
        AppendViewerString(*strings, FormatViewerLine("", 128, "Proportion[%d] = %g", int(i), m_pfProportions[i]));
}
