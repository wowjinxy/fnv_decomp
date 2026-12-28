#pragma once
struct FUN_00484bf0_shell {
    unsigned short __thiscall GetFlaggedDataSize(unsigned int aiFlags);
};
inline unsigned mergeLegacyFormFlags(unsigned oldFlags, unsigned incoming, bool reference) {
    const unsigned mask = reference ? 0x00912860u : 0x40000c20u;
    return (oldFlags & ~mask) | (incoming & mask);
}
