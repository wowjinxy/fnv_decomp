// PC 00A27C80 / 00A2AF70 and their derivatives. The PC writes each
// intermediate vector to float storage. 01011590, 01021928 and
// 01034208 are the double constants 2, 3 and 6 respectively.
namespace FnvPosition {
using Point = A27760Point3;

inline Point Scale(Point p, float t)
{
    return {p.x * t, p.y * t, p.z * t};
}

inline Point Add(Point a, Point b)
{
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Point Value(float t, Point p, Point b, Point c, Point d)
{
    return Add(p, Scale(Add(b, Scale(Add(c, Scale(d, t)), t)), t));
}

inline Point First(float t, Point b, Point c, Point d)
{
    const float scaled = static_cast<float>(3.0 * t);
    return Add(b, Scale(Add(Scale(c, 2.0f), Scale(d, scaled)), t));
}

inline Point Second(float t, Point c, Point d)
{
    const float scaled = static_cast<float>(6.0 * t);
    return Add(Scale(c, 2.0f), Scale(d, scaled));
}
}

// @fnv 0x00a27c80
void __cdecl EvaluateCubicKey(float t, const BezierPositionKey* k, const BezierPositionKey*, A27760Point3* out)
{
    *out = FnvPosition::Value(t, k->base.m_kValue, k->second, k->derived[0], k->derived[1]);
}

// @fnv 0x00a27d60
void __cdecl NiBezPosKey_InterpolateD1(float t, const BezierPositionKey* k, const BezierPositionKey*, A27760Point3* out)
{
    *out = FnvPosition::First(t, k->second, k->derived[0], k->derived[1]);
}

// @fnv 0x00a27e40
void __cdecl NiBezPosKey_InterpolateD2(float t, const BezierPositionKey* k, const BezierPositionKey*, A27760Point3* out)
{
    *out = FnvPosition::Second(t, k->derived[0], k->derived[1]);
}

// @fnv 0x00a2af70
void __cdecl NiTCBPosKey_Interpolate(float t, const TCBPositionKey* k, const TCBPositionKey*, A27760Point3* out)
{
    *out = FnvPosition::Value(t, k->base.m_kValue, k->vectors[1], k->vectors[2], k->vectors[3]);
}

// @fnv 0x00a2b050
void __cdecl ComputeInterpolatedPosition(float t, const TCBPositionKey* k, const TCBPositionKey*, A27760Point3* out)
{
    *out = FnvPosition::First(t, k->vectors[1], k->vectors[2], k->vectors[3]);
}

// @fnv 0x00a2b130
void __cdecl NiTCBPosKey_InterpolateD2(float t, const TCBPositionKey* k, const TCBPositionKey*, A27760Point3* out)
{
    *out = FnvPosition::Second(t, k->vectors[2], k->vectors[3]);
}


// PC 00A2B1D0. This is a member of the complete 76-byte key; its last
// two vectors are coefficients filled only after all tangents are known.
namespace FnvPosition {
inline Point Subtract(Point a, Point b)
{
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
}

// @fnv 0x00a2b1d0
void TCBPositionKey::CalculateDVals(const A27760Point3& before, const A27760Point3& after,
                                    float previousTime, float nextTime)
{
    using namespace FnvPosition;
    const auto left = Subtract(base.m_kValue, before);
    const auto right = Subtract(after, base.m_kValue);
    const float half = (1.0f - tension) * 0.5f;
    const float a = half * (1.0f + continuity);
    const float b = half * (1.0f - continuity);
    const float plus = 1.0f + bias, minus = 1.0f - bias;
    const auto incoming = Add(Scale(left, b * plus), Scale(right, a * minus));
    const auto outgoing = Add(Scale(left, a * plus), Scale(right, b * minus));
    const float adjust = static_cast<float>(2.0 / (previousTime + nextTime));
    vectors[0] = Scale(incoming, previousTime * adjust);
    vectors[1] = Scale(outgoing, nextTime * adjust);
}

// @fnv 0x00a2b410
void __cdecl NiTCBPosKey_FillDerivedVals(TCBPositionKey* keys, unsigned count, unsigned char)
{
    using namespace FnvPosition;
    const unsigned last = count - 1;
    if (count >= 2) {
        const auto next = keys[1].base.m_kValue;
        keys[0].CalculateDVals(Subtract(Scale(keys[0].base.m_kValue, 2), next), next, 1, 1);
        for (unsigned i = 1; i < last; ++i) {
            const auto& before = keys[i - 1].base;
            const auto& after = keys[i + 1].base;
            keys[i].CalculateDVals(before.m_kValue, after.m_kValue, keys[i].base.time - before.time,
                                   after.time - keys[i].base.time);
        }
        const auto prev = keys[last - 1].base.m_kValue;
        keys[last].CalculateDVals(prev, Subtract(Scale(keys[last].base.m_kValue, 2), prev), 1, 1);
    }

    for (unsigned i = 0; i < last; ++i) {
        auto& v = keys[i].vectors;
        const auto delta = Subtract(keys[i + 1].base.m_kValue, keys[i].base.m_kValue);
        const auto incoming = keys[i + 1].vectors[0];
        v[2] = Subtract(Scale(delta, 3), Add(Scale(v[1], 2), incoming));
        v[3] = Subtract(Add(v[1], incoming), Scale(delta, 2));
    }
}

// PC 00A27AA0 registers the same zero vector for value and both
// derivatives. Linear and step reuse it for the second derivative.
#include "fnv_point_zero.h"

// @fnv 0x00a27470
void __cdecl ZeroPosition(float, const A27760Data*, const A27760Data*, A27760Point3* out)
{
    FnvPoint::CopyZero(out);
}

// @fnv 0x00a2a7f0
void __cdecl NiLinPosKey_Interpolate(float t, const A27760Data* a, const A27760Data* b,
                                    A27760Point3* out)
{
    using namespace FnvPosition;
    *out = Add(Scale(b->m_kValue, t), Scale(a->m_kValue, 1.0f - t));
}

// @fnv 0x00a2a890
void __cdecl NiLinPosKey_InterpolateD1(float, const A27760Data* a, const A27760Data* b,
                                      A27760Point3* out)
{
    *out = FnvPosition::Subtract(b->m_kValue, a->m_kValue);
}

// @fnv 0x00a2d3f0
void __cdecl SelectKeyVec(float t, const A27760Data* a, const A27760Data* b, A27760Point3* out)
{
    *out = (t < 1.0f ? a : b)->m_kValue;
}

// @fnv 0x00a2d420
void __cdecl NiStepPosKey_InterpolateD1(float, const A27760Data* a, const A27760Data* b,
                                       A27760Point3* out)
{
    // The PC routine subtracts in the opposite order to linear D1.
    *out = FnvPosition::Subtract(a->m_kValue, b->m_kValue);
}
