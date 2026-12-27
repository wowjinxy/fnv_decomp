#include "fnv_position_curve.h"
#include <math.h>

namespace FnvPosition {
// 011A7ED4 and the reciprocal at 011F3658 initialized by 00FB49D0.
constexpr int intervals = 20;
constexpr float step = 1.0f / intervals;

inline float Squared(A27760Point3 v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// Requires at least one key. Preserve the PC's unsigned count-1
// range and ordered maximum test, including a stationary tangent.
template<class Key, PositionCurve<Key>* D1, PositionCurve<Key>* D2>
float MaxCurvature(const Key* keys, unsigned count)
{
    float maximum = 0;
    for (unsigned i = 0; i < count - 1; ++i) {
        const auto* current = keys + i;
        for (int j = 0; j <= intervals; ++j) {
            const float t = j * step;
            A27760Point3 a, b;
            D1(t, current, current + 1, &a);
            D2(t, current, current + 1, &b);
            const A27760Point3 cross{a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
            const float value = sqrtf(Squared(cross)) / Squared(a);
            if (value > maximum)
                maximum = value;
        }
    }
    return maximum;
}
}

// @fnv 0x00a28060
float __cdecl NiBezPosKey_ComputeMaxCurvature(const BezierPositionKey* keys, unsigned count)
{
    return FnvPosition::MaxCurvature<BezierPositionKey, NiBezPosKey_InterpolateD1, NiBezPosKey_InterpolateD2>(keys, count);
}

// @fnv 0x00a2b6d0
float __cdecl NiTCBPosKey_ComputeMaxCurvature(const TCBPositionKey* keys, unsigned count)
{
    return FnvPosition::MaxCurvature<TCBPositionKey, ComputeInterpolatedPosition, NiTCBPosKey_InterpolateD2>(keys, count);
}
