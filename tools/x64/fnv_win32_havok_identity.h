#pragma once
#include <xmmintrin.h>

// All views of PC 012683B0 use the same aligned quaternion storage.
class hkQuaternion;
namespace FnvHavok {
extern __m128 identity;
const hkQuaternion& __cdecl identityRotation();
}
