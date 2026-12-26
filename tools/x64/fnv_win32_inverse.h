#pragma once

namespace FnvHavok {
// 4B4AD0: three consecutive SIMD columns. No translation.
void inverseDirection(void* output, const void* rotation, const void* input);
// C7F690: four columns, including translation at +30h.
void inversePosition(void* output, const void* transform, const void* input);
}
