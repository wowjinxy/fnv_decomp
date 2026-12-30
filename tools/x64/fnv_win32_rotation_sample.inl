// Rotation sampling and insertion, Win32 PC 00A286E0 through 00A2D7F9.
#include "fnv_win32_rotation_sample.h"
#include "fnv_win32_rotation_io.h"
#include "fnv_win32_rotation_fill.h"
#include "fnv_win32_key_release.h"
#include <cstring>
#include <new>
#include <type_traits>

namespace FnvRotation {
namespace {
NiQuaternion At(const char* key, unsigned offset)
{
    float q[4];
    std::memcpy(q, key + offset, sizeof(q));
    return NiQuaternion(q[0], q[1], q[2], q[3]);
}

void Output(void* dest, const NiQuaternion& q)
{
    const float wxyz[] = {q.m_fW, q.m_fX, q.m_fY, q.m_fZ};
    std::memcpy(dest, wxyz, sizeof(wxyz));
}
}

// 00A286E0 and the empty track at 00A28A56 return the identity.
// 00FB4A20 copies 011A9EA4 to 011F366C before the first sample.
void __cdecl Identity(float, const char*, const char*, void* result)
{
    Output(result, NiQuaternion(1.f, 0.f, 0.f, 0.f));
}

// 00A2AB90
void __cdecl SampleLinear(float t, const char* a, const char* b, void* result)
{
    NiQuaternion q;
    q.Slerp(t, At(a, 4), At(b, 4));
    Output(result, q);
}

// 00A28D90: both keys have a single intermediate quaternion.
void __cdecl SampleBezier(float t, const char* a, const char* b, void* result)
{
    NiQuaternion q;
    NiQuaternion_Squad(&q, 0, t, At(a, 4), At(a, 20), At(b, 20), At(b, 4));
    Output(result, q);
}

// 00A2BC60: outgoing from the first key, incoming from the second.
void __cdecl SampleTCB(float t, const char* a, const char* b, void* result)
{
    NiQuaternion q;
    NiQuaternion_Squad(&q, 0, t, At(a, 4), At(a, 32), At(b, 48), At(b, 4));
    Output(result, q);
}

// 00A289B0: clamp outside the track only for insertion. At an endpoint
// (including exact equality), PC still delegates to 00A28740.
static NiQuaternion DefaultSample(float t, void* keys, NiAnimationKey::KeyType type, unsigned count, unsigned char stride)
{
    if (!count)
        return NiQuaternion(1.f, 0.f, 0.f, 0.f);
    const auto* first = static_cast<const char*>(keys);
    const auto* last = first + (count - 1) * stride;
    if (t < *reinterpret_cast<const float*>(first))
        return At(first, 4);
    if (t > *reinterpret_cast<const float*>(last))
        return At(last, 4);
    unsigned index = 0;
    return TimedRotationKey::InterpolatePosition(t, static_cast<TimedRotationKey*>(keys), type, count, index, stride);
}

template<class Key, NiAnimationKey::KeyType type>
static bool InsertKey(float time, void** storage, unsigned* count)
{
    auto* old = static_cast<Key*>(*storage);
    unsigned index;
    if (!NiAnimationKey::FindKeyIndex(time, reinterpret_cast<NiAnimationKey*>(old), *count, index, sizeof(Key)))
        return false;
    auto* keys = static_cast<Key*>(FnvRotationIO::Allocate<Key>(*count + 1));
    if (!keys)
        throw std::bad_alloc();
    if (index)
        std::memcpy(keys, old, index * sizeof(Key));
    if (*count > index)
        std::memcpy(keys + index + 1, old + index, (*count - index) * sizeof(Key));
    auto q = DefaultSample(time, old, type, *count, sizeof(Key));
    auto& base = FnvRotationIO::Base(keys[index]);
    base.time = time;
    Output(base.rotation, q);
    if constexpr (type == NiAnimationKey::TCBKEY)
        keys[index].tension = keys[index].continuity = keys[index].bias = 0.f;
    ++*count;
    if (old)
        NiStepPosKey_DeleteArray(old);
    *storage = keys;
    if constexpr (type == NiAnimationKey::BEZKEY)
        FillBezier(keys, *count, sizeof(Key));
    else if constexpr (type == NiAnimationKey::TCBKEY)
        FillTCB(keys, *count, sizeof(Key));
    else
        Fill(keys, *count, sizeof(Key));
    return true;
}

// 00A2AC30
bool __cdecl InsertLinear(float t, void** keys, unsigned* count)
{
    return InsertKey<FnvRotationIO::Linear, NiAnimationKey::LINKEY>(t, keys, count);
}

// 00A28F50
bool __cdecl InsertBezier(float t, void** keys, unsigned* count)
{
    return InsertKey<FnvRotationIO::Bezier, NiAnimationKey::BEZKEY>(t, keys, count);
}

// 00A2C1B0
bool __cdecl InsertTCB(float t, void** keys, unsigned* count)
{
    return InsertKey<FnvRotationIO::TCB, NiAnimationKey::TCBKEY>(t, keys, count);
}

// 00A2D6C0
bool __cdecl InsertStep(float t, void** keys, unsigned* count)
{
    return InsertKey<FnvRotationIO::Linear, NiAnimationKey::STEPKEY>(t, keys, count);
}
}
