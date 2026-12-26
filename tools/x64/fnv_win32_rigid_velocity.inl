#include "fnv_win32_rigid_velocity.h"
#include "fnv_win32_havok_object.h"
#include "fnv_win32_havok_zero.h"

namespace FnvHavok {
// @fnv 0x00560dc0
const void* __fastcall nativeLinearVelocity(const void* body)
{
    return static_cast<const unsigned char*>(body) + 0xe0 + 0xd0;
}

// @fnv 0x00560e50
const void* __fastcall nativeAngularVelocity(const void* body)
{
    return static_cast<const unsigned char*>(body) + 0xe0 + 0xe0;
}

// @fnv 0x00560d80
const void* __fastcall linearVelocity(const void* wrapper)
{
    const auto* body = wrapper ? borrowed(wrapper) : nullptr;
    return body ? nativeLinearVelocity(body) : &DAT_01267e30;
}

// @fnv 0x00560e10
const void* __fastcall angularVelocity(const void* wrapper)
{
    const auto* body = wrapper ? borrowed(wrapper) : nullptr;
    return body ? nativeAngularVelocity(body) : &DAT_01267e30;
}

static inline int closeMask(const void* value, const void* current, float epsilon)
{
    __m128 a, b;
    std::memcpy(&a, value, sizeof(a));
    std::memcpy(&b, current, sizeof(b));
    const __m128 absolute = _mm_andnot_ps(_mm_set1_ps(-0.0f), _mm_sub_ps(a, b));
    return _mm_movemask_ps(_mm_cmple_ps(absolute, _mm_set1_ps(epsilon)));
}

// @fnv 0x00561730
// ECX = requested velocity, stack = current velocity and tolerance.
int __fastcall equalLanes(const void* value, int, const void* current, float epsilon)
{
    return closeMask(value, current, epsilon) == 15;
}

// @fnv 0x00458900
int __fastcall equalXYZ(const void* value, int, const void* current, float epsilon)
{
    return (closeMask(value, current, epsilon) & 7) == 7;
}
}
