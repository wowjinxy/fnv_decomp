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
