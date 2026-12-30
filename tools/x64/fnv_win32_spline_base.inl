// PC 0109AE8C. Spline data is shared, the mutable basis is cloned via the map.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiBSplineInterpolator.h"
#include "NiRTTI.h"
#include "NiTPointerMap.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiBSplineInterpolator) == 0x1c);
static_assert(offsetof(NiBSplineInterpolator, m_fStartTime) == 0xc &&
              offsetof(NiBSplineInterpolator, m_fEndTime) == 0x10 &&
              offsetof(NiBSplineInterpolator, m_spData) == 0x14 &&
              offsetof(NiBSplineInterpolator, m_spBasisData) == 0x18);

const NiRTTI NiBSplineInterpolator::ms_RTTI("NiBSplineInterpolator", &NiInterpolator::ms_RTTI);
const NiRTTI* NiBSplineInterpolator::GetRTTI() const { return &ms_RTTI; }

NiBSplineInterpolator::NiBSplineInterpolator(NiBSplineData* data, NiBSplineBasisData* basis)
    : m_fStartTime(FLT_MAX), m_fEndTime(-FLT_MAX), m_spData(data), m_spBasisData(basis) {}
NiBSplineInterpolator::~NiBSplineInterpolator() = default;

void NiBSplineInterpolator::GetInterpolatorTimeRange(float& begin, float& end) const
{
    // A57D60 checks the incoming arguments, not the stored range.
    if (begin == FLT_MAX && end == -FLT_MAX)
        begin = end = 0.f;
    else
    {
        begin = m_fStartTime;
        end = m_fEndTime;
    }
}

NiInterpolator* NiBSplineInterpolator::CloneForTimeRange(float, float) { return nullptr; } // A8F410

unsigned NiBSplineInterpolator::GetControlPointCount(unsigned short channel) const
{
    if (channel >= GetChannelCount() || !m_spData.m_pObject || GetControlPointHandle(channel) == 0xffff)
        return 0;
    return m_spBasisData.m_pObject->GetBSplineBasis().m_iNumControlPoints;
}

unsigned NiBSplineInterpolator::GetAllocatedSize(unsigned short channel) const
{
    const unsigned width = IsCompressed() ? 2 : 4;
    const unsigned components = GetDimension(channel);
    return width * components * GetControlPointCount(channel);
}

// A5D3F0 checks the first map (A53C30) before dispatching slot 18.
// This isn't A5D2C0, which also processes a completed clone.
static NiObject* CloneSplineBasis(NiBSplineBasisData* source, CloningProcess& process)
{
    using Map = NiTPointerMap<NiObject*, NiObject*>;
    static_assert(sizeof(Map) == 16 && sizeof(Map::EntryType) == 12);
    Map* map;
    std::memcpy(&map, &process, sizeof(map));
    const unsigned bucket = map->KeyToHashIndex(source);
    for (auto* item = map->m_ppkHashTable[bucket]; item; item = item->m_pkNext)
        if (map->IsKeysEqual(source, item->m_key))
            return item->m_val;
    return source->MakeClone(process);
}

void NiBSplineInterpolator::NiBSplineInterpolator_CopyMembers(NiBSplineInterpolator* dest, CloningProcess& process)
{
    NiObject::CopyMemberData(dest, process);
    dest->m_fEndTime = m_fEndTime;
    dest->m_fStartTime = m_fStartTime;
    dest->m_spData = m_spData.m_pObject;
    if (auto* basis = m_spBasisData.m_pObject)
        dest->m_spBasisData = static_cast<NiBSplineBasisData*>(CloneSplineBasis(basis, process));
}

void NiBSplineInterpolator::LoadBinary(NiStream& stream)
{
    NiInterpolator::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_fStartTime);
    FnvStartup::ReadStreamValue(stream, m_fEndTime);
    m_spData = static_cast<NiBSplineData*>(stream.DeserializeObject());
    m_spBasisData = static_cast<NiBSplineBasisData*>(stream.DeserializeObject());
}

bool NiBSplineInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (auto* data = m_spData.m_pObject)
        data->RegisterStreamables(stream);
    if (auto* basis = m_spBasisData.m_pObject)
        basis->RegisterStreamables(stream);
    return true;
}

void NiBSplineInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_fStartTime);
    FnvStartup::WriteStreamValue(stream, m_fEndTime);
    stream.SaveLinkID(m_spData.m_pObject);
    stream.SaveLinkID(m_spBasisData.m_pObject);
}

bool NiBSplineInterpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineInterpolator*>(object);
    // PC A57EC0 returns true immediately for matching times. On the other
    // path the comparisons still execute but A57F17 always clears AL.
    if (m_fStartTime == other->m_fStartTime && m_fEndTime == other->m_fEndTime)
        return true;
    auto* data = m_spData.m_pObject;
    auto* rhs = other->m_spData.m_pObject;
    if ((data == nullptr) != (rhs == nullptr) || (data && !data->IsEqual(rhs)))
        return false;
    if (m_spBasisData.m_pObject && other->m_spBasisData.m_pObject)
        m_spBasisData.m_pObject->IsEqual(other->m_spBasisData.m_pObject);
    return false;
}

void NiBSplineInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fStartTime", m_fStartTime));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fEndTime", m_fEndTime));
    if (auto* data = m_spData.m_pObject)
        data->GetViewerStrings(strings);
    if (auto* basis = m_spBasisData.m_pObject)
        basis->GetViewerStrings(strings);
}
