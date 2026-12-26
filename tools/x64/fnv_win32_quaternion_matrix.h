#pragma once

namespace FnvHavok {
// CB2D90 reads a full quaternion before writing three SIMD columns.
// Partial declarations in other units have incompatible vector types;
// the destination may also be the start of a larger transform.
void writeRotation(void* columns, const void* quaternion);
}
