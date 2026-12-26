#pragma once
#include <xmmintrin.h>

// Shared definitions from the C7F640 implementation in hkvector4.cpp.
struct alignas(16) SpawnedMatrix {
    __m128 m_row0, m_row1, m_row2, m_row3;
};
struct alignas(16) FUN_00c7f640_cls {
    __m128 m_vResult;
    void setTransformedPos_00c7f640(const SpawnedMatrix*, const __m128*);
};
static_assert(sizeof(SpawnedMatrix) == 64 && sizeof(FUN_00c7f640_cls) == 16);

namespace FnvHavok {
// FBDDE0 initializes 01268370 from the four columns at 011B1C50.
// In particular the last vector is not zero in the fourth lane.
extern const SpawnedMatrix identityTransform;
}
