#pragma once
#include "fnv_win32_vector_checks.h"
#include "hkVector4.h"

namespace FnvHavok {
// Several reconstructed packet types have only four-byte alignment.
// Copy their lanes to the aligned vector expected by the SSE arithmetic.
template<class Packet>
inline bool normalized3(const Packet& packet, float epsilon) {
    static_assert(sizeof(Packet) == 16 && sizeof(hkVector4) == 16);
    hkVector4 vector;
    memcpy(&vector.m_vComponents, &packet, 16);
    hkBool out;
    return *VectorIsNormalized3(&vector, {&out}, epsilon);
}
}
