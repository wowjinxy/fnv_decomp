#pragma once
#include <xmmintrin.h>

// PC 011B3770 and 011B3790. One aligned vector each across sweep units.
// Adding the bias after clipping leaves the endpoint in bits 7..22.
namespace fnv_sweep {
extern const __m128 bias;
extern const __m128 clip;
static_assert(alignof(__m128) == 16);
}
