// 004A2020: index, not a bit mask. The PC code reads a 32-bit word.
static_assert(offsetof(BSShaderProperty, ulFlags) == 0x20);
static_assert(sizeof(BSShaderProperty::ulFlags) == 8);

bool BSShaderProperty::GetFlag(unsigned int index)
{
    return (ulFlags[index >> 5] & (1u << (index & 31))) != 0;
}
