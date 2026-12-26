#pragma once
#include <cstddef>

namespace FnvHavok {
// PC CB2450 and CB2E30. Caller-owned packets may have private SIMD types.
void axisQuaternion(void* output, const void* axis, float angle);
void axisRotation(void* columns, const void* axis, float angle);

template<class Out>
void setAxisQuaternion(Out& result, const void* axis, float angle) {
    static_assert(sizeof(Out) == 16, "expected one quaternion");
    axisQuaternion(&result, axis, angle);
}
template<class Out>
void setAxisRotation(Out& result, const void* axis, float angle) {
    static_assert(sizeof(Out) == 48, "expected three rotation columns");
    axisRotation(&result, axis, angle);
}
}
