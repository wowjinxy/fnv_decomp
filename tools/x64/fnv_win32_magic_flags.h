#pragma once

// PC 0040E210: one byte at +40. The enchantment caller adjusts this by -24.
class FlaggedData
{
    unsigned char padding[0x40];
    unsigned char flags;
  public:
    int ContainsAnyFlag(unsigned int mask);
    int ContainsAnyFlag_Thunk();
    static int GetPlayerValue();
};
static_assert(sizeof(FlaggedData) == 0x41);
