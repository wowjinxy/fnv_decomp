#include "fnv_win32_hk_constraint_array.h"

namespace fnv_00d27ac0 {
// @fnv 0x00d27ec0
void InternalArray::Insert(int index, ConstraintInternal* src, int count)
{
    const int newSize = size + count;
    const int tail = size - index;
    const int cap = capacity & 0x3fff;
    if (newSize > cap)
        hkSmallArrayUtil__reserve(this, newSize < 2 * cap ? 2 * cap : newSize, sizeof(*data));
    CopyMemoryBackward(data + index + count, data + index, tail * sizeof(*data));
    CopyMemoryBackward(data + index, src, count * sizeof(*data));
    size = static_cast<unsigned short>(newSize);
}

// @fnv 0x00d27f50
void InternalArray::hkSmallArray_hkConstraintInternal_insertAt(int index, ConstraintInternal* element)
{
    Insert(index, element, 1);
}
}
