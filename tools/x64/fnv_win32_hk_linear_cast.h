#pragma once
#include <cstddef>

namespace fnv_00d34810 {
struct Input_d2e9;
void __cdecl hkpShapeCollectionAgent_staticLinearCast_UpdateState_00d34810(
    int, int, const Input_d2e9*, int, int);
}

// 00D36930 is a tail jump, not a second cast or a zero-argument call.
extern "C" void __cdecl hkpConvexListAgent_ForwardCall_00d36930(int, int, int, int, int);
