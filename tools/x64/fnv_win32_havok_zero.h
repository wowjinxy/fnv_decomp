#pragma once

// PC 00FBD560 initializes all four lanes; storage lives in the
// controller position unit. Keep the VC9 intrinsic view where present.
__if_not_exists(__m128)
{
#include <xmmintrin.h>
}
extern __m128 DAT_01267e30;
static_assert(sizeof(DAT_01267e30) == 16 && alignof(__m128) == 16);
