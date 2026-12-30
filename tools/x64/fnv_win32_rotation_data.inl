// PC vtable 010984EC. Clone, registration and linking are inherited.
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_win32_key_ranges.h"
#include "fnv_key_equal.h"
#include "fnv_win32_key_release.h"
#include "fnv_win32_rotation_fill.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiRotData) == 0x18);
static_assert(offsetof(NiRotData, m_uiNumKeys) == 8 && offsetof(NiRotData, m_pkKeys) == 12);
static_assert(offsetof(NiRotData, m_eType) == 16 && offsetof(NiRotData, m_ucKeySize) == 20);
static_assert(NiAnimationKey::ROTKEY * FnvKeys::Modes == 12);

// 00FB4FA0 initializes 011F3F50; 00A48150 returns this descriptor.
const NiRTTI NiRotData::ms_RTTI("NiRotData", &NiObject::ms_RTTI);
const NiRTTI* NiRotData::GetRTTI() const { return &ms_RTTI; }

NiRotData::NiRotData()
    : m_uiNumKeys(0), m_pkKeys(nullptr), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0)
{}

// 00A48110
NiObject* __cdecl NiRotData_CreateObject() { return new NiRotData; }

namespace {
template<class Fn> Fn RotationOp(FnvKeys::Operation op, unsigned type)
{
    return FnvKeys::View<Fn>{op, 12}[type];
}

void ReleaseRotation(TimedRotationKey* keys, unsigned type)
{
    if (keys)
        RotationOp<decltype(&NiStepPosKey_DeleteArray)>(FnvKeys::Delete, type)(keys);
}
}

// 00A481E0
NiRotData::~NiRotData()
{
    ReleaseRotation(m_pkKeys, m_eType);
}

// 00A48220 owns the old array even when the replacement is empty.
void NiRotData::SetKeys(TimedRotationKey* keys, unsigned count, NiAnimationKey::KeyType type)
{
    ReleaseRotation(m_pkKeys, m_eType);
    bool present = keys && count;
    m_uiNumKeys = present ? count : 0;
    m_pkKeys = present ? keys : nullptr;
    m_eType = present ? type : NiAnimationKey::NOINTERP;
    m_ucKeySize = present ? FnvKeys::registry.sizes[12 + type] : 0;
}

// 00A48380: fill derived values before installing the new keys.
void NiRotData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    if (!count)
        return;
    NiAnimationKey::KeyType type;
    FnvStartup::ReadStreamValue(stream, type);
    using Read = decltype(&FnvRotationIO::Create<FnvRotationIO::Linear>);
    using Fill = decltype(&FnvRotation::Fill);
    if (static_cast<unsigned>(type) >= FnvKeys::Modes ||
        !RotationOp<Read>(FnvKeys::Create, type) || !RotationOp<Fill>(FnvKeys::Fill, type))
        throw std::runtime_error("Unsupported rotation key mode");
    const auto previous = m_ucKeySize;
    m_ucKeySize = FnvKeys::registry.sizes[12 + type];
    TimedRotationKey* keys = nullptr;
    try
    {
        keys = static_cast<TimedRotationKey*>(RotationOp<Read>(FnvKeys::Create, type)(stream, count));
        if (!keys)
            throw std::bad_alloc();
        RotationOp<Fill>(FnvKeys::Fill, type)(keys, count, m_ucKeySize);
    }
    catch (...)
    {
        m_ucKeySize = previous;
        ReleaseRotation(keys, type);
        throw;
    }
    SetKeys(keys, count, type);
}

// 00A48440
void NiRotData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiNumKeys);
    if (m_uiNumKeys)
    {
        FnvStartup::WriteStreamValue(stream, m_eType);
        using Write = decltype(&FnvRotationIO::Save<FnvRotationIO::Linear>);
        RotationOp<Write>(FnvKeys::Save, m_eType)(stream, m_pkKeys, m_uiNumKeys);
    }
}

// 00A48160 compares the stride even for empty tracks.
bool NiRotData::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<const NiRotData*>(object);
    if (m_uiNumKeys != other->m_uiNumKeys || m_eType != other->m_eType || m_ucKeySize != other->m_ucKeySize)
        return false;
    auto* left = reinterpret_cast<char*>(m_pkKeys);
    auto* right = reinterpret_cast<char*>(other->m_pkKeys);
    using namespace FnvRotationIO;
    for (unsigned i = 0; i < m_uiNumKeys; ++i, left += m_ucKeySize, right += m_ucKeySize)
    {
        bool same;
        if (m_eType == NiAnimationKey::TCBKEY)
            same = RotationOp<decltype(&BezRotKeyEqual)>(FnvKeys::Equal, m_eType)(
                *reinterpret_cast<const TCB*>(left), *reinterpret_cast<const TCB*>(right));
        else if (m_eType == NiAnimationKey::BEZKEY)
            same = RotationOp<decltype(&NiBezRotKey_Equal)>(FnvKeys::Equal, m_eType)(
                reinterpret_cast<Bezier*>(left), reinterpret_cast<Bezier*>(right));
        else if (m_eType == NiAnimationKey::EULERKEY)
            same = RotationOp<bool (__cdecl*)(const void*, const void*)>(FnvKeys::Equal, m_eType)(left, right);
        else
            same = RotationOp<decltype(&Object_ForwardCall_00a2d680)>(FnvKeys::Equal, m_eType)(
                reinterpret_cast<Linear*>(left), reinterpret_cast<Linear*>(right));
        if (!same)
            return false;
    }
    return true;
}

// 00A484C0
void NiRotData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumKeys", m_uiNumKeys));
}

// PC 00A48979 calls 00A48F70, which passes POSKEY even for this caller.
// Do not conflate this call with the ROTKEY range copy at 00A48280.
void NiRotData::GuaranteeKeysAtStartAndEnd(float first, float last)
{
    void* keys = m_pkKeys;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, m_eType, &keys, &m_uiNumKeys, first, last);
    m_pkKeys = static_cast<TimedRotationKey*>(keys);
}

// 00A48280: start with a streamed deep copy, then clip and rebase.
void NiRotData::GetSequenceData(float first, float last, NiPointer<NiRotData>& output)
{
    NiPointer<NiObject> copy;
    ResolveObjectPointer(copy);
    NiPointer<NiRotData> track(static_cast<NiRotData*>(copy.m_pObject));
    if (m_uiNumKeys)
    {
        void* keys = nullptr;
        unsigned count = 0;
        NiAnimationKey_CopySequence(NiAnimationKey::ROTKEY, m_eType, m_pkKeys, m_uiNumKeys,
                                    first, last, &keys, &count);
        track->SetKeys(static_cast<TimedRotationKey*>(keys), count, m_eType);
    }
    output = track;
}
