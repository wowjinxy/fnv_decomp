// PC vtable 0109717C. Clone, registration and linking are inherited.
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_win32_key_ranges.h"
#include "fnv_win32_position_io.h"
#include "fnv_win32_key_release.h"
#include "fnv_position_curve.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiPosData) == 0x18);
static_assert(offsetof(NiPosData, m_uiNumKeys) == 8 && offsetof(NiPosData, m_pkKeys) == 12);
static_assert(offsetof(NiPosData, m_eType) == 16 && offsetof(NiPosData, m_ucKeySize) == 20);
static_assert(NiAnimationKey::POSKEY * FnvKeys::Modes == 6);

// 00FB5000 initializes 011F3F68; 00A3DAB0 returns this descriptor.
const NiRTTI NiPosData::ms_RTTI("NiPosData", &NiObject::ms_RTTI);
const NiRTTI* NiPosData::GetRTTI() const { return &ms_RTTI; }

NiPosData::NiPosData()
    : m_uiNumKeys(0), m_pkKeys(nullptr), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0)
{}

// 00A49020
NiObject* __cdecl NiPosData_CreateObject() { return new NiPosData; }

namespace {
template<class Fn> Fn PositionOp(FnvKeys::Operation op, unsigned type)
{
    return FnvKeys::View<Fn>{op, 6}[type];
}

void ReleasePosition(PositionKeyInterpolator* keys, unsigned type)
{
    if (keys)
        PositionOp<decltype(&NiStepPosKey_DeleteArray)>(FnvKeys::Delete, type)(keys);
}
}

// 00A48FB0 / 00A3DAC0
NiPosData::~NiPosData()
{
    ReleasePosition(m_pkKeys, m_eType);
}

// 00A48FE0 does not release the old array. The animation converter uses
// this to detach keys on transfer. 00A490E0 instead owns the previous array.
void NiPosData::SetAnim(PositionKeyInterpolator* keys, unsigned count, NiAnimationKey::KeyType type)
{
    bool present = keys && count;
    m_uiNumKeys = present ? count : 0;
    m_pkKeys = present ? keys : nullptr;
    m_eType = present ? type : NiAnimationKey::NOINTERP;
    m_ucKeySize = present ? FnvKeys::registry.sizes[6 + type] : 0;
}

void NiPosData::ReplaceAnim(PositionKeyInterpolator* keys, unsigned count, NiAnimationKey::KeyType type)
{
    ReleasePosition(m_pkKeys, m_eType);
    SetAnim(keys, count, type);
}

// 00A49240 initializes the byte stride before the stream callback and
// fills the derived vectors before handing ownership to ReplaceAnim.
void NiPosData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    unsigned count;
    FnvStartup::ReadStreamValue(stream, count);
    if (!count)
        return;
    NiAnimationKey::KeyType type;
    FnvStartup::ReadStreamValue(stream, type);
    using Read = decltype(&FnvPositionIO::Create<A27760Data>);
    if (static_cast<unsigned>(type) >= FnvKeys::Modes ||
        !PositionOp<Read>(FnvKeys::Create, type) || !PositionOp<FnvKeys::Callback>(FnvKeys::Fill, type))
        throw std::runtime_error("Unsupported position key mode");
    const auto previous = m_ucKeySize;
    m_ucKeySize = FnvKeys::registry.sizes[6 + type];
    PositionKeyInterpolator* keys = nullptr;
    try
    {
        keys = PositionOp<Read>(FnvKeys::Create, type)(stream, count);
        if (!keys)
            throw std::bad_alloc();
        if (type == NiAnimationKey::BEZKEY)
            PositionOp<void (__cdecl*)(BezierPositionKey*, unsigned, unsigned char)>(FnvKeys::Fill, type)(
                reinterpret_cast<BezierPositionKey*>(keys), count, m_ucKeySize);
        else if (type == NiAnimationKey::TCBKEY)
            PositionOp<decltype(&NiTCBPosKey_FillDerivedVals)>(FnvKeys::Fill, type)(
                reinterpret_cast<TCBPositionKey*>(keys), count, m_ucKeySize);
        else
            PositionOp<FnvKeys::Callback>(FnvKeys::Fill, type)(); // 00A29680
    }
    catch (...)
    {
        m_ucKeySize = previous;
        ReleasePosition(keys, type);
        throw;
    }
    ReplaceAnim(keys, count, type);
}

// 00A49300
void NiPosData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uiNumKeys);
    if (m_uiNumKeys)
    {
        FnvStartup::WriteStreamValue(stream, m_eType);
        using Write = decltype(&FnvPositionIO::Save<A27760Data>);
        PositionOp<Write>(FnvKeys::Save, m_eType)(stream, m_pkKeys, m_uiNumKeys);
    }
}

// 00A49060 compares the stride even for empty tracks.
bool NiPosData::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<const NiPosData*>(object);
    if (m_uiNumKeys != other->m_uiNumKeys || m_eType != other->m_eType || m_ucKeySize != other->m_ucKeySize)
        return false;
    auto compare = [&](auto prototype) {
        using Key = decltype(prototype);
        auto equal = PositionOp<bool (__cdecl*)(Key, Key)>(FnvKeys::Equal, m_eType);
        auto* left = reinterpret_cast<char*>(m_pkKeys);
        auto* right = reinterpret_cast<char*>(other->m_pkKeys);
        for (unsigned i = 0; i < m_uiNumKeys; ++i)
            if (!equal(reinterpret_cast<Key>(left + i * m_ucKeySize),
                       reinterpret_cast<Key>(right + i * m_ucKeySize)))
                return false;
        return true;
    };
    if (m_eType == NiAnimationKey::BEZKEY)
        return compare(static_cast<const BezierPositionKey*>(nullptr));
    if (m_eType == NiAnimationKey::TCBKEY)
        return compare(static_cast<const TCBPositionKey*>(nullptr));
    return compare(static_cast<void*>(nullptr));
}

// 00A49380
void NiPosData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_uiNumKeys", m_uiNumKeys));
}

// 00A48F70
void NiPosData::GuaranteeKeysAtStartAndEnd(float first, float last)
{
    void* keys = m_pkKeys;
    NiAnimationKey_GuaranteeKeyAtStartAndEnd(NiAnimationKey::POSKEY, m_eType, &keys, &m_uiNumKeys, first, last);
    m_pkKeys = static_cast<PositionKeyInterpolator*>(keys);
}

// 00A49140: start with a streamed deep copy, then clip and rebase.
void NiPosData::GetSequenceData(float first, float last, NiPointer<NiPosData>& output)
{
    NiPointer<NiObject> copy;
    ResolveObjectPointer(copy);
    NiPointer<NiPosData> track(static_cast<NiPosData*>(copy.m_pObject));
    if (m_uiNumKeys)
    {
        void* keys = nullptr;
        unsigned count = 0;
        NiAnimationKey_CopySequence(NiAnimationKey::POSKEY, m_eType, m_pkKeys, m_uiNumKeys,
                                    first, last, &keys, &count);
        track->ReplaceAnim(static_cast<PositionKeyInterpolator*>(keys), count, m_eType);
    }
    output = track;
}
