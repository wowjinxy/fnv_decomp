#include <cassert>
#include <limits>
#include <initializer_list>
#include "fnv_win32_quat_check.h"
#include "fnv_win32_normalized.h"
#define FNV64_HKMATRIX3_TRIVIAL_DEFAULT
#include "hkMatrix3.h"
#include "mapper.inl"
#include "transform.inl"

int main() {
    const float inf = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    struct { unsigned char before; hkBool result; unsigned char after; } buffer = { 19, false, 31 };
    auto out = &buffer.result;
    hkVector4 v;
    v.m_vComponents = _mm_setr_ps(1, 0, 0, 1);
    assert(VectorIsNormalized3(&v, {out}, 0.0001f) == out && *out);
    assert(VectorIsNormalized4(&v, {out}, 1.0f) == out && !*out);
    assert(!FnvHavok::normalized3(v, 0.0f));
    assert(!FnvHavok::normalized3(v, nan));
    v.m_vComponents = _mm_setr_ps(0, 0, 0, 1);
    assert(*VectorIsNormalized4(&v, {out}, 0.0001f));
    assert(!FnvHavok::normalized3(v, 1.0f));
    assert(FnvHavok::normalized3(v, 1.001f));
    FnvSpawnedObject q;
    q.rotation.vector = v;
    q.translation.m_vComponents = _mm_setr_ps(0, 5, -5, nan);
    q.scale.m_vComponents = _mm_setr_ps(1, 1, 1, inf);
    assert(hkaSkeletonMapper_checkTransform(0, &q));
    hkMatrix3 matrix;
    matrix.m_kColumn0 = q.scale;
    matrix.m_kColumn1 = q.scale;
    matrix.m_kColumn2 = q.scale;
    assert(matrix.isOk_00cd4af0());
    S_cb2110_Foo transform;
    transform.translation = q.translation;
    transform.rotation.m_kColumn0 = q.scale;
    transform.rotation.m_kColumn1 = q.scale;
    transform.rotation.m_kColumn2 = q.scale;
    // A finite but non-orthonormal basis passes this check.
    bool ok = false;
    assert(transform.hkTransform_isOk(&ok) == &ok && ok);
    const float invalid[] = {nan, inf, -inf};
    for (float x : invalid) {
        for (int i = 0; i != 4; ++i) {
            float lane[4] = {1, 0, 0, 0};
            lane[i] = x;
            v.m_vComponents = _mm_loadu_ps(lane);
            assert(VectorCheckFinite3(&v, {out}) == out && bool(*out) == (i == 3));
            assert(VectorCheckFinite4(&v, {out}) == out && !*out);
            assert(FnvHavok::normalized3(lane, 0.0001f) == (i == 3));
            assert(!*VectorIsNormalized4(&v, {out}, 0.0001f));
            transform.translation = v;
            assert(*transform.hkTransform_isOk(&ok) == (i == 3));
            transform.translation = q.translation;
            for (auto column : {&transform.rotation.m_kColumn0, &transform.rotation.m_kColumn1,
                                &transform.rotation.m_kColumn2}) {
                *column = v;
                assert(bool(transform.rotation.isOk()) == (i == 3));
                assert(*transform.hkTransform_isOk(&ok) == (i == 3));
                *column = q.scale;
            }
            for (auto column : {&matrix.m_kColumn0, &matrix.m_kColumn1, &matrix.m_kColumn2}) {
                *column = v;
                assert(bool(matrix.isOk_00cd4af0()) == (i == 3));
                *column = q.scale;
            }
            auto test = q;
            test.rotation.vector = v;
            assert(!hkaSkeletonMapper_checkTransform(1, &test));
            test = q;
            test.translation = v;
            assert(hkaSkeletonMapper_checkTransform(0, &test) == (i == 3));
            test = q;
            test.scale = v;
            assert(hkaSkeletonMapper_checkTransform(0, &test) == (i == 3));
        }
    }
    assert(buffer.before == 19 && buffer.after == 31);
}
