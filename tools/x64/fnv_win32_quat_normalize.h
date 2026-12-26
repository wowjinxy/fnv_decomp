#pragma once

namespace FnvHavok {
// 5611C0/5611E0 operate on all four lanes, including W.
void normalizeQuaternion(void* packet);
template<class Packet> void normalizePacket(Packet& packet) {
    static_assert(sizeof(Packet) == 16, "expected a quaternion");
    normalizeQuaternion(&packet);
}

// CB2830 and CB2FC0 use the first three SIMD columns of a transform.
void matrixQuaternion(void* output, const void* columns);
void renormalizeRotation(void* columns);
template<class Matrix> void repairRotation(Matrix& matrix) {
    static_assert(sizeof(Matrix) >= 48, "expected three complete columns");
    renormalizeRotation(&matrix);
}
}
