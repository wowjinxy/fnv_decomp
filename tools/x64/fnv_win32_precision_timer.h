#pragma once

// 00AA4D80 returns the counter bits in EDX:EAX. Elapsed comparisons at
// 00448E70, 00C7C8AC, 00C7BAE0 and 00CA14CD use a signed high word.
unsigned __int64 __cdecl BSPrecisionTimer_GetTimer();
extern float DAT_011ac39c;

namespace FnvPrecision {
inline __int64 Elapsed(unsigned __int64 now, __int64 start)
{
    return static_cast<__int64>(now - static_cast<unsigned __int64>(start));
}

inline __int64 Ticks(float milliseconds)
{
    // The x87 product is truncated directly, without a single-precision
    // store. Double retains the exact product of the two float operands.
    return static_cast<__int64>(static_cast<double>(milliseconds) * DAT_011ac39c);
}

struct Timer {
    __int64 start, duration;
    void Reset(float milliseconds);
    bool Expired() const;
};
static_assert(sizeof(Timer) == 16);
}
