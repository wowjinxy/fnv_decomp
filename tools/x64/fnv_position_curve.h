#pragma once
#include "fnv_key_equal.h"

// Registry columns 8 and 9. The next key is passed by the sampler even
// though all six routines use the coefficients cached on the first key.
static_assert(offsetof(BezierPositionKey, second) == 0x1c &&
              offsetof(BezierPositionKey, derived) == 0x28);
static_assert(offsetof(TCBPositionKey, vectors) == 0x1c);
template<class Key>
using PositionCurve = void __cdecl(float, const Key*, const Key*, A27760Point3*);

PositionCurve<BezierPositionKey> EvaluateCubicKey;
PositionCurve<A27760Data> ZeroPosition;
PositionCurve<A27760Data> NiLinPosKey_Interpolate;
PositionCurve<A27760Data> NiLinPosKey_InterpolateD1;
PositionCurve<A27760Data> SelectKeyVec;
PositionCurve<A27760Data> NiStepPosKey_InterpolateD1;
PositionCurve<BezierPositionKey> NiBezPosKey_InterpolateD1;
PositionCurve<BezierPositionKey> NiBezPosKey_InterpolateD2;
PositionCurve<TCBPositionKey> NiTCBPosKey_Interpolate;
PositionCurve<TCBPositionKey> ComputeInterpolatedPosition;
PositionCurve<TCBPositionKey> NiTCBPosKey_InterpolateD2;
float __cdecl NiBezPosKey_ComputeMaxCurvature(const BezierPositionKey*, unsigned);
float __cdecl NiTCBPosKey_ComputeMaxCurvature(const TCBPositionKey*, unsigned);
void __cdecl NiTCBPosKey_FillDerivedVals(TCBPositionKey*, unsigned, unsigned char);
