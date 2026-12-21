#pragma once

// Both PC entry points take two floats. Only the inner routine promotes
// them to double for the CRT and rounds the result back to a float.
float __cdecl pow_004dd130(float base, float exponent);
float __cdecl powf_004dd150(float base, float exponent);
