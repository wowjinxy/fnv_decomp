#pragma once
#include <cstddef>

class hkpMotion;
class hkTransform;
class hkSweptTransform;

// C91020, distinct from the PSI time at C91030.
struct CpuScalar {
    unsigned int unk00, unk04, unk08, unk0c, unk10;
    float value;
};
struct CpuObject {
    unsigned int unk00, unk04;
    CpuScalar* value;
    float hkpWorld_getCurrentTime();
};
static_assert(offsetof(CpuObject, value) == 8 && offsetof(CpuScalar, value) == 0x14);

// C86490: ECX = motion, time/output on the stack. CF22D0 consumes
// all five SIMD vectors and produces the four columns of hkTransform.
void __fastcall ApproximateMotionTransform(hkpMotion*, void*, float, hkTransform*);
namespace FnvPhysics {
void evaluateSwept(const hkSweptTransform&, float, hkTransform&);
}
