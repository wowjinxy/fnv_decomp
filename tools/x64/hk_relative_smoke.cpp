#include <cmath>
#include <cstring>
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

static bool checkInputFlip() {
    alignas(16) unsigned char input[128]{}, output[128], original[128];
    std::memset(output, 0x5a, sizeof(output));
    auto& a = *reinterpret_cast<S00da4920_Blob*>(input);
    auto& b = *reinterpret_cast<S00da4920_Blob*>(output);
    a.bodyA = 1; a.bodyB = 2; a.additionalBody = 3; a.context = 4; a.manager = 5;
    a.velocity = _mm_setr_ps(3,-5,7,9);
    a.transform.m_kColumn0 = _mm_setr_ps(0,1,0,11);
    a.transform.m_kColumn1 = _mm_setr_ps(-1,0,0,12);
    a.transform.m_kColumn2 = _mm_setr_ps(0,0,1,13);
    a.transform.m_vTranslation = _mm_setr_ps(2,3,4,14);
    std::memcpy(original, input, sizeof(input));
    S00da4920_entry(&a, &b);
    if (std::memcmp(original, input, sizeof(input)) || b.bodyA != 2 || b.bodyB != 1 ||
        b.context != 4 || b.manager != 5 || !near3(b.velocity,-3,5,-7) || b.velocity.m128_f32[3] != 9)
        return false;
    for (int i=0; i<128; ++i)
        if (((i>=8 && i<12) || (i>=20 && i<32) || (i>=96 && i<112)) && output[i]!=0x5a)
            return false;
    const auto& t = b.transform;
    // The box query inverts the result again into a separate pose.
    alignas(16) __m128 restored[5]{};
    restored[4] = _mm_set1_ps(17);
    reinterpret_cast<hkTransform*>(restored)->SetConjugate(t);
    if (!near3(restored[0],0,1,0) || !near3(restored[1],-1,0,0) ||
        !near3(restored[2],0,0,1) || !near3(restored[3],2,3,4) ||
        _mm_movemask_ps(_mm_cmpeq_ps(restored[4], _mm_set1_ps(17))) != 15)
        return false;
    return near3(t.m_kColumn0,0,-1,0) && near3(t.m_kColumn1,1,0,0) &&
           near3(t.m_kColumn2,0,0,1) && near3(t.m_vTranslation,-3,2,-4) &&
           !t.m_kColumn0.m128_f32[3] && !t.m_kColumn1.m128_f32[3] && !t.m_kColumn2.m128_f32[3];
}

int main() {
    if (!checkInputFlip()) return 6;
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
