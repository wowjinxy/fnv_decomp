// 01099004: both NiKeyframeData and NiTransformData use this vtable.
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_win32_key_ranges.h"
#include "fnv_win32_key_release.h"
#include "fnv_win32_track_ops.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <new>
#include <type_traits>

static_assert(sizeof(NiTransformData) == 0x2c);
static_assert(offsetof(NiTransformData, m_usNumRotKeys) == 8 &&
              offsetof(NiTransformData, m_usNumPosKeys) == 10 &&
              offsetof(NiTransformData, m_usNumScaleKeys) == 12);
static_assert(offsetof(NiTransformData, m_eRotationKeyType) == 16 &&
              offsetof(NiTransformData, m_ePosType) == 20 &&
              offsetof(NiTransformData, m_eScaleType) == 24);
static_assert(offsetof(NiTransformData, m_ucRotSize) == 28 &&
              offsetof(NiTransformData, m_ucPosSize) == 29 &&
              offsetof(NiTransformData, m_ucScaleSize) == 30);
static_assert(offsetof(NiTransformData, m_pkRotationKeys) == 32 &&
              offsetof(NiTransformData, m_pkPositionKeys) == 36 &&
              offsetof(NiTransformData, m_pkScaleKeyArray) == 40);

// 00FB5120 initializes 011F3FBC with 011F4418 as its base.
const NiRTTI NiTransformData::ms_RTTI("NiTransformData", &NiObject::ms_RTTI);
const NiRTTI* NiTransformData::GetRTTI() const { return &ms_RTTI; }

NiTransformData::NiTransformData()
    : m_usNumRotKeys(0), m_usNumPosKeys(0), m_usNumScaleKeys(0),
      m_eRotationKeyType(NiAnimationKey::NOINTERP), m_ePosType(NiAnimationKey::NOINTERP),
      m_eScaleType(NiAnimationKey::NOINTERP), m_ucRotSize(0), m_ucPosSize(0), m_ucScaleSize(0),
      m_pkRotationKeys(nullptr), m_pkPositionKeys(nullptr), m_pkScaleKeyArray(nullptr)
{}

// 00A4E040
NiObject* __cdecl CreateTransformData() { return new NiTransformData; }

namespace FnvTracks {
using Type = NiAnimationKey::KeyType;

template<class Fn> Fn Operation(unsigned row, FnvKeys::Operation op, unsigned type)
{
    return FnvKeys::View<Fn>{op, row}[type];
}

inline void Release(unsigned row, unsigned type, void* keys)
{
    if (!keys)
        return;
    if (row == 12 && type == NiAnimationKey::EULERKEY)
        static_cast<FnvKeys::EulerKey*>(keys)->ClearFloatKeys();
    Operation<decltype(&NiStepPosKey_DeleteArray)>(row, FnvKeys::Delete, type)(keys);
}

template<class T>
void Store(unsigned row, T*& dst, unsigned short& size, Type& mode, unsigned char& stride,
           T* keys, unsigned count, Type type)
{
    bool present = keys && count;
    size = present ? static_cast<unsigned short>(count) : 0;
    dst = present ? keys : nullptr;
    mode = present ? type : NiAnimationKey::NOINTERP;
    stride = present ? FnvKeys::registry.sizes[row + type] : 0;
}
}

// 00A4E270: nested Euler channels first, then the outer arrays in R/P/S order.
NiTransformData::~NiTransformData()
{
    FnvTracks::Release(12, m_eRotationKeyType, m_pkRotationKeys);
    FnvTracks::Release(6, m_ePosType, m_pkPositionKeys);
    FnvTracks::Release(0, m_eScaleType, m_pkScaleKeyArray);
}

// 00A4E0B0 / 00A4E0F0 transfer storage without releasing the old array.
void NiTransformData::SetPositionKeyStorage(PositionKeyInterpolator* keys, unsigned count, NiAnimationKey::KeyType type)
{
    FnvTracks::Store(6, m_pkPositionKeys, m_usNumPosKeys, m_ePosType, m_ucPosSize, keys, count, type);
}

void NiTransformData::SetScaleKeyStorage(TimedAnimationKey* keys, unsigned count, NiAnimationKey::KeyType type)
{
    FnvTracks::Store(0, m_pkScaleKeyArray, m_usNumScaleKeys, m_eScaleType, m_ucScaleSize, keys, count, type);
}

// 00A4E2E0 / 00A4E350 / 00A4E3B0 own the previous storage.
void NiTransformData::ReplaceRotAnim(TimedRotationKey* keys, unsigned count, NiAnimationKey::KeyType type)
{
    FnvTracks::Release(12, m_eRotationKeyType, m_pkRotationKeys);
    FnvTracks::Store(12, m_pkRotationKeys, m_usNumRotKeys, m_eRotationKeyType, m_ucRotSize, keys, count, type);
}

void NiTransformData::ReplacePosAnim(PositionKeyInterpolator* keys, unsigned count, NiAnimationKey::KeyType type)
{
    FnvTracks::Release(6, m_ePosType, m_pkPositionKeys);
    SetPositionKeyStorage(keys, count, type);
}

void NiTransformData::ReplaceScaleAnim(TimedAnimationKey* keys, unsigned count, NiAnimationKey::KeyType type)
{
    FnvTracks::Release(0, m_eScaleType, m_pkScaleKeyArray);
    SetScaleKeyStorage(keys, count, type);
}

// 00A4E5D0: all three counts are DWORDs on disk. The PC fills derived
// quantities using the full count before saturating the in-memory WORD.
void NiTransformData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    auto load = [&](unsigned row, auto replace) {
        unsigned count;
        FnvStartup::ReadStreamValue(stream, count);
        if (!count)
            return;
        NiAnimationKey::KeyType type;
        FnvStartup::ReadStreamValue(stream, type);
        using namespace FnvTracks;
        if (static_cast<unsigned>(type) >= FnvKeys::Modes ||
            !Operation<FnvKeys::Callback>(row, FnvKeys::Create, type) ||
            !Operation<FnvKeys::Callback>(row, FnvKeys::Fill, type) ||
            !Operation<FnvKeys::Callback>(row, FnvKeys::Delete, type))
            throw std::runtime_error("Unsupported transform key mode");
        const auto stride = FnvKeys::registry.sizes[row + type];
        using Read = void* (__cdecl*)(NiStream&, unsigned);
        using PosRead = decltype(&FnvPositionIO::Create<A27760Data>);
        void* keys = row == 6 ? Operation<PosRead>(row, FnvKeys::Create, type)(stream, count)
                              : Operation<Read>(row, FnvKeys::Create, type)(stream, count);
        if (!keys)
            throw std::bad_alloc();
        try
        {
            if (row == 6)
                FillPosition(type, static_cast<PositionKeyInterpolator*>(keys), count, stride);
            else
                Operation<void (__cdecl*)(void*, unsigned, unsigned char)>(
                    row, FnvKeys::Fill, type)(keys, count, stride);
        }
        catch (...)
        {
            Release(row, type, keys);
            throw;
        }
        replace(keys, count > 65535u ? 65535u : count, type);
    };
    load(12, [&](void* keys, unsigned n, auto t) { ReplaceRotAnim(static_cast<TimedRotationKey*>(keys), n, t); });
    load(6, [&](void* keys, unsigned n, auto t) { ReplacePosAnim(static_cast<PositionKeyInterpolator*>(keys), n, t); });
    load(0, [&](void* keys, unsigned n, auto t) { ReplaceScaleAnim(static_cast<TimedAnimationKey*>(keys), n, t); });
}

// 00A4E810
void NiTransformData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    auto save = [&](unsigned row, unsigned count, NiAnimationKey::KeyType type, void* keys) {
        FnvStartup::WriteStreamValue(stream, count);
        if (!count)
            return;
        FnvStartup::WriteStreamValue(stream, type);
        if (row == 6)
        {
            using Write = decltype(&FnvPositionIO::Save<A27760Data>);
            FnvTracks::PositionOp<Write>(FnvKeys::Save, type)(
                stream, static_cast<PositionKeyInterpolator*>(keys), count);
        }
        else
        {
            using Write = void (__cdecl*)(NiStream&, const void*, unsigned);
            FnvTracks::Operation<Write>(row, FnvKeys::Save, type)(stream, keys, count);
        }
    };
    save(12, m_usNumRotKeys, m_eRotationKeyType, m_pkRotationKeys);
    save(6, m_usNumPosKeys, m_ePosType, m_pkPositionKeys);
    save(0, m_usNumScaleKeys, m_eScaleType, m_pkScaleKeyArray);
}

// 00A4E130
bool NiTransformData::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<const NiTransformData*>(object);
    if (m_usNumRotKeys != other->m_usNumRotKeys || m_eRotationKeyType != other->m_eRotationKeyType ||
        m_usNumPosKeys != other->m_usNumPosKeys || m_ePosType != other->m_ePosType ||
        m_usNumScaleKeys != other->m_usNumScaleKeys || m_eScaleType != other->m_eScaleType ||
        m_ucRotSize != other->m_ucRotSize || m_ucPosSize != other->m_ucPosSize ||
        m_ucScaleSize != other->m_ucScaleSize)
        return false;
    if (!FnvTracks::EqualRotation(m_eRotationKeyType, m_usNumRotKeys, m_ucRotSize,
                                  m_pkRotationKeys, other->m_pkRotationKeys) ||
        !FnvTracks::EqualPosition(m_ePosType, m_usNumPosKeys, m_ucPosSize,
                                  m_pkPositionKeys, other->m_pkPositionKeys))
        return false;
    using Compare = bool (__cdecl*)(const void*, const void*);
    auto equal = FnvTracks::Operation<Compare>(0, FnvKeys::Equal, m_eScaleType);
    auto* a = reinterpret_cast<const char*>(m_pkScaleKeyArray);
    auto* b = reinterpret_cast<const char*>(other->m_pkScaleKeyArray);
    for (unsigned i = 0; i < m_usNumScaleKeys; ++i, a += m_ucScaleSize, b += m_ucScaleSize)
        if (!equal(a, b))
            return false;
    return true;
}

// 00A4E990
void NiTransformData::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usNumRotKeys", m_usNumRotKeys));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usNumPosKeys", m_usNumPosKeys));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("m_usNumScaleKeys", m_usNumScaleKeys));
}

// 00A4DF40
void NiTransformData::GuaranteeTimeRange(float first, float last)
{
    auto extend = [&](int content, int type, auto*& array, unsigned short& size) {
        if (!size)
            return;
        void* keys = array;
        unsigned count = size;
        NiAnimationKey_GuaranteeKeyAtStartAndEnd(content, type, &keys, &count, first, last);
        array = static_cast<std::remove_reference_t<decltype(array)>>(keys);
        size = static_cast<unsigned short>(count);
    };
    extend(NiAnimationKey::ROTKEY, m_eRotationKeyType, m_pkRotationKeys, m_usNumRotKeys);
    extend(NiAnimationKey::POSKEY, m_ePosType, m_pkPositionKeys, m_usNumPosKeys);
    extend(NiAnimationKey::FLOATKEY, m_eScaleType, m_pkScaleKeyArray, m_usNumScaleKeys);
}

// 00A4E410
void NiTransformData::GetSequenceData(float first, float last, NiPointer<NiTransformData>& output)
{
    NiPointer<NiObject> copy;
    ResolveObjectPointer(copy);
    NiPointer<NiTransformData> track(static_cast<NiTransformData*>(copy.m_pObject));
    auto clip = [&](int content, NiAnimationKey::KeyType type, auto* array, unsigned size, auto replace) {
        if (!size)
            return;
        void* keys = nullptr;
        unsigned count = 0;
        NiAnimationKey_CopySequence(content, type, array, size, first, last, &keys, &count);
        (track.m_pObject->*replace)(static_cast<decltype(array)>(keys), count, type);
    };
    clip(NiAnimationKey::ROTKEY, m_eRotationKeyType, m_pkRotationKeys, m_usNumRotKeys, &NiTransformData::ReplaceRotAnim);
    clip(NiAnimationKey::POSKEY, m_ePosType, m_pkPositionKeys, m_usNumPosKeys, &NiTransformData::ReplacePosAnim);
    clip(NiAnimationKey::FLOATKEY, m_eScaleType, m_pkScaleKeyArray, m_usNumScaleKeys, &NiTransformData::ReplaceScaleAnim);
    output = track;
}
