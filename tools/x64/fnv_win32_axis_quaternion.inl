#include <cstring>
#include "hkQuaternion.h"
#include "hkVector4.h"

void FnvHavok::axisQuaternion(void* output, const void* axis, float angle) {
    static_assert(sizeof(hkQuaternion) == 16 && sizeof(hkVector4) == 16);
    __m128 input;
    std::memcpy(&input, axis, sizeof(input));
    FUN_00cb2450_cls result;
    result.hkQuaternion_setAxisAngle(&input, angle);
    std::memcpy(output, &result.m_00, sizeof(result.m_00));
}

void hkQuaternion::hkQuaternion_setAxisAngle(const hkVector4& axis, float angle) {
    FnvHavok::setAxisQuaternion(*this, &axis, angle);
}

void hkQuaternion::hkQuaternion_setAxisAngle(void* axis, float angle) {
    FnvHavok::setAxisQuaternion(*this, axis, angle);
}

void hkQuaternion::hkQuaternion_setAxisAngle(const IkVector4& axis, float angle) {
    FnvHavok::setAxisQuaternion(*this, &axis, angle);
}
