// Included after the original convertRotation implementation.
#include <cstring>
#include "hkQuaternion.h"
static_assert(sizeof(hkQuaternion) == 16 && sizeof(hkRotation) == 48);
static_assert(sizeof(RotationRows) == 48 && alignof(RotationRows) == 16);

void FnvHavok::writeRotation(void* columns, const void* quaternion) {
    __m128 input;
    std::memcpy(&input, quaternion, sizeof(input));
    RotationRows matrix;
    convertRotation(matrix, input);
    std::memcpy(columns, &matrix, sizeof(matrix));
}

void hkRotation::set(const hkQuaternion& q) {
    FnvHavok::writeRotation(this, &q);
}

void hkRotation::hkRotation_set(const hkQuaternion& q) {
    set(q);
}
