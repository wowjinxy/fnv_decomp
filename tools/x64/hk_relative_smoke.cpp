#include <cmath>
#define FNV64_HKVECTOR4_OWN_SUB4_consthkVector4
#include "hkTransform.h"
#include "hkVector4.h"
#include "hkRotation.h"
#include "fnv_win32_quaternion_matrix.h"
#include "relative.inl"

static bool near3(__m128 v, float x, float y, float z) {
    alignas(16) float p[4];
    _mm_store_ps(p, v);
    return fabsf(p[0]-x) < .0001f && fabsf(p[1]-y) < .0001f && fabsf(p[2]-z) < .0001f;
}

int exercise_processor();

int main() {
    // Use the same raw 16-aligned scratch as the collision path.
    alignas(16) __m128 poses[13]{}, swept[5]{};
    auto& a = *reinterpret_cast<hkTransform*>(poses);
    auto& b = *reinterpret_cast<hkTransform*>(poses+4);
    auto& rel = *reinterpret_cast<hkTransform*>(poses+8);
    auto& motion = *reinterpret_cast<hkSweptTransform*>(swept);
    swept[0] = _mm_setr_ps(10, 2, 3, 4);
    swept[1] = _mm_setr_ps(18, 2, 3, .25f);
    swept[2] = _mm_setr_ps(0, 0, 0, 1);
    swept[3] = _mm_setr_ps(0, 0, 1, 0);
    swept[4] = _mm_setr_ps(1, 0, 0, 0);
    hkSweptTransformUtil_lerp2(motion, 4, a);
    hkSweptTransformUtil_lerp2(motion, 8, b);
    if (!near3(poses[3], 9,2,3) || !near3(poses[7], 19,2,3)) return 1;
    hkSweptTransformUtil_lerp2(motion, 6, a);
    if (!near3(poses[0],0,1,0) || !near3(poses[1],-1,0,0) || !near3(poses[3],14,1,3)) return 2;
    rel.hkTransform_setMulInverseMul(a,b);
    if (!near3(poses[8],0,1,0) || !near3(poses[9],-1,0,0) || !near3(poses[11],1,-5,0)) return 3;
    rel.hkTransform_setMulInverseMul(b,a);
    if (!near3(poses[8],0,-1,0) || !near3(poses[11],5,1,0)) return 4;
    if (!near3(poses[12],0,0,0)) return 5;
    return exercise_processor();
}
