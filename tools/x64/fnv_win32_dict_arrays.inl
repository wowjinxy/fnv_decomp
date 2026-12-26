#include "fnv_win32_dict_arrays.h"

// @fnv 0x00dc9b20
void fnv_00dc9b20::VecArrayImplementation::reserve_00dc9b20(int count)
{
    ensure(width * count);
}

// @fnv 0x00dc9b60
void fnv_00dc9b60::VecArrayImplementation::Resize(int count)
{
    const int size = width * count;
    ensure(size);
    for (int i = values.m_iElementCount; i < size; ++i)
        values.m_data[i] = 0.0f;
    values.m_iElementCount = size;
}

// @fnv 0x00dc9cd0
void fnv_00dc9cd0::FUN_00dc9cd0_Class::BasicArrayImplementation_unsigned_char_1_reserve(int count)
{
    ensure(count);
}

// @fnv 0x00dc9d70
void fnv_00dc9d70::FUN_00dc9d70_Class::BasicArrayImplementation_int64_2_reserve(int count)
{
    ensure(count);
}

// @fnv 0x00dca4e0
void fnv_00dca4e0::FUN_00dca4e0_Class::AssignIntArray(int* input, int count)
{
    ensure(count);
    values.m_iElementCount = count;
    for (int i = 0; i < count; ++i)
        values.m_data[i] = input[i];
}

// @fnv 0x00dca5f0
void fnv_00dca5f0::DCA5F0Owner::AssignElements(const void* input, int count)
{
    ensure(count);
    values.m_iElementCount = count;
    // CB1260 jumps to the overlap-aware CRT routine at EC44D0.
    if (count)
        std::memmove(values.m_data, input, count * sizeof(float));
}
