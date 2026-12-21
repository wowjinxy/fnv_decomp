#pragma once

// PC .rdata 01016248: binary32 0.5. Some SIMD callers need its address.
// BSShaderManager owns the storage for the Win32 game and module builds.
extern const float DAT_01016248;
