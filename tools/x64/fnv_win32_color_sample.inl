// A296C0 uses a by-value NiColorA return (including the hidden x86 result).
#include "NiColorA.h"
#include "NiAnimationKey.h"
#include "fnv_animation_keys.h"
#include "fnv_win32_color_keys.h"
#include "fnv_win32_key_release.h"
#include <cstring>

static NiColorA ReadColor(const char* key)
{
    NiColorA value;
    std::memcpy(&value, key + 4, sizeof(value));
    return value;
}

// A2A200 is linear RGBA, not a quaternion interpolation.
void __cdecl InterpolateLinearColor(float t, const char* first, const char* second, void* result)
{
    float a[4], b[4];
    std::memcpy(a, first + 4, sizeof(a));
    std::memcpy(b, second + 4, sizeof(b));
    const float u = 1.f - t;
    for (unsigned i = 0; i < 4; ++i)
    {
        a[i] *= u;
        b[i] *= t;
        b[i] += a[i];
    }
    std::memcpy(result, b, sizeof(b));
}

// A2CF20: step rotation and step color copy the same 16-byte payload.
void __cdecl SelectPayloadByThreshold(float t, const char* first, const char* second, void* result)
{
    std::memmove(result, (t < 1.f ? first : second) + 4, 16);
}

// 00A298F0: only the insertion path clamps outside the sampled range.
// 00FB4A50 initializes the empty-track color from 011A9BD0 (opaque black).
static NiColorA ColorAt(float time, const ColorKeyA299* keys, unsigned type, unsigned count)
{
    if (!count)
        return NiColorA(0.f, 0.f, 0.f, 1.f);
    if (time < keys[0].time)
        return ReadColor(reinterpret_cast<const char*>(keys));
    if (time > keys[count - 1].time)
        return ReadColor(reinterpret_cast<const char*>(keys + count - 1));
    unsigned last = 0;
    return NiColorKey_GenInterp(time, reinterpret_cast<const char*>(keys), type, count, &last, sizeof(*keys));
}

static bool InsertColor(float time, void** storage, unsigned* count, unsigned type)
{
    auto* old = static_cast<ColorKeyA299*>(*storage);
    unsigned index;
    if (!NiAnimationKey::FindKeyIndex(time, reinterpret_cast<NiAnimationKey*>(old), *count, index, sizeof(*old)))
        return false;
    auto allocate = type == NiAnimationKey::LINKEY ? AllocateLinearColors : AllocateStepColors;
    auto* keys = static_cast<ColorKeyA299*>(allocate(*count + 1));
    if (!keys)
        return false;
    if (index)
        std::memmove(keys, old, index * sizeof(*keys));
    if (index < *count)
        std::memmove(keys + index + 1, old + index, (*count - index) * sizeof(*keys));
    const auto value = ColorAt(time, old, type, *count);
    keys[index].time = time;
    std::memcpy(keys[index].rgba, &value, sizeof(value));
    ++*count;
    NiStepPosKey_DeleteArray(old);
    *storage = keys;
    return true;
}

// 00A2A390 / 00A2D000
bool __cdecl InsertLinearColor(float t, void** keys, unsigned* n)
{
    return InsertColor(t, keys, n, NiAnimationKey::LINKEY);
}

bool __cdecl InsertStepColor(float t, void** keys, unsigned* n)
{
    return InsertColor(t, keys, n, NiAnimationKey::STEPKEY);
}
