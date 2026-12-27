#pragma once

// 00561240: input in this, separate destination returned by address.
struct S00561240_Vector
{
    __m128 m_vComponents;
    S00561240_Vector* hkSimdReal_broadcast(S00561240_Vector* pOut) const;
};
static_assert(sizeof(S00561240_Vector) == 16);
