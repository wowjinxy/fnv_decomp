#include "fnv_win32_havok_identity.h"

// PC 00FBDE20 interleaves 01011D78 (0) and 01012068 (1).
// Constant initialization also makes the value available to other
// translation units' startup routines without a retail CRT dependency.
alignas(16) __m128 FnvHavok::identity = {0.f, 0.f, 0.f, 1.f};
