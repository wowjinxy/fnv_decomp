#pragma once
class hkSweptTransform;
class hkTransform;

// CF1510 accepts an aligned five-vector sweep and writes a four-vector pose.
void __cdecl hkSweptTransformUtil_lerp2(const hkSweptTransform&, float, hkTransform&);
