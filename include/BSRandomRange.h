#pragma once

// PC 00944460. The upper bound is passed unchanged to BSCore's range
// calculation. Callers that interpret the result as signed do so locally.
unsigned int __cdecl GetRandomNumberInRange(int minimum, int maximum);

// PC 005A00A0. Uses the same BSCore generator, with one unsigned bound.
unsigned int __cdecl RandomUnsignedInt(unsigned int maximum);
