#pragma once

class NiPoint3;

// Signed comparison of squared lengths: -1 inside, 0 on, +1 outside.
int __cdecl LengthCheck_004b5470(const NiPoint3& vector, float length);
int __cdecl LengthCheck(const NiPoint3& first, const NiPoint3& second, float length);
