#pragma once

// 00CD5530: three aligned columns. Unlike hkMatrix3::_setMul (00CD5610),
// the right operand is used directly, without a transpose.
void __cdecl hkMatrix3_MultiplyMatrixColumns(float* out, const float* left, const float* right);

inline void FnvMultiplyColumns(void* out, const void* left, const void* right)
{
    hkMatrix3_MultiplyMatrixColumns(static_cast<float*>(out),
                                   static_cast<const float*>(left),
                                   static_cast<const float*>(right));
}
