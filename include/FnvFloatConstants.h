#pragma once

// PC .rdata 01016248: binary32 0.5. Some SIMD callers need its address.
// BSShaderManager owns the storage for the Win32 game and module builds.
extern const float DAT_01016248;

// PC .rdata 01012070: binary64 1.0, distinct from the float at 01012068.
// BSShaderManager owns this constant for the particle and water shaders.
extern const double DAT_01012070;

// PC .rdata 01012060: positive binary64 zero, also used in arithmetic.
// BSMenu owns the storage; do not narrow this to a float comparison.
extern const double DAT_01012060;

// PC .rdata 01012068: scalar binary32 1.0, including SIMD broadcast loads.
// Defined once outside the private Havok namespace in blk_00ca0000_o2_rtm_variant.cpp.
extern const float DAT_01012068;
