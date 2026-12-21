#pragma once

// PC .rdata 01016248: binary32 0.5. Some SIMD callers need its address.
// BSShaderManager owns the storage for the Win32 game and module builds.
extern const float DAT_01016248;

// PC .rdata 01012060: positive binary64 zero, also used in arithmetic.
// BSMenu owns the storage; do not narrow this to a float comparison.
extern const double DAT_01012060;
