#include "fnv_win32_inverse.h"
#include "hkRotation.h"
#include "hkTransform.h"
#include <cstring>

static_assert(sizeof(hkRotation) == 48 && sizeof(hkTransform) == 64);
static_assert(offsetof(hkTransform, m_vTranslation) == 48);

namespace FnvHavok {
// 4B4CF0 addresses a column at index * 16. Snapshot the columns
// and vector before writing: several callers transform in place.
static __m128 inverseProduct(const void* rotation, __m128 v, bool position) {
    __m128 columns[3];
    std::memcpy(columns, rotation, sizeof(columns));
    const __m128 low = _mm_unpacklo_ps(columns[0], columns[1]);
    const __m128 high = _mm_unpackhi_ps(columns[0], columns[1]);
    const __m128 cx = _mm_movelh_ps(low, columns[2]);
    const __m128 cy = _mm_shuffle_ps(_mm_movehl_ps(cx, low), columns[2], 0xd4);
    const __m128 cz = _mm_shuffle_ps(high, columns[2], 0xe4);
    // Preserve PC operand order and the shuffled fourth lane.
    if (position) {
        const __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), cx);
        const __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), cy);
        const __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), cz);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }
    const __m128 x = _mm_mul_ps(cx, _mm_shuffle_ps(v, v, 0));
    const __m128 y = _mm_mul_ps(cy, _mm_shuffle_ps(v, v, 0x55));
    const __m128 z = _mm_mul_ps(cz, _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// @fnv 0x004b4ad0
void inverseDirection(void* output, const void* rotation, const void* input) {
    __m128 v;
    std::memcpy(&v, input, sizeof(v));
    const __m128 result = inverseProduct(rotation, v, false);
    std::memcpy(output, &result, sizeof(result));
}

// @fnv 0x00c7f690
void inversePosition(void* output, const void* transform, const void* input) {
    __m128 v, offset;
    std::memcpy(&v, input, sizeof(v));
    std::memcpy(&offset, static_cast<const char*>(transform) + 48, sizeof(offset));
    const __m128 result = inverseProduct(transform, _mm_sub_ps(v, offset), true);
    std::memcpy(output, &result, sizeof(result));
}
}

// @fnv 0x004b4ab0
void hkVector4::hkVector4_setRotatedInverseDir(const hkRotation& r, const hkVector4& v) {
    FnvHavok::inverseDirection(this, &r, &v);
}
void hkVector4::hkVector4_setTransformedInversePos(const hkTransform& m, const hkVector4& v) {
    FnvHavok::inversePosition(this, &m, &v);
}
void hkVector4::hkVector4_setTransformedInversePos(const hkTransform* m, const hkVector4* v) {
    FnvHavok::inversePosition(this, m, v);
}
