#include "fnv_win32_intersector.h"
#include "fnv_native_allocator.h"

namespace FnvCollision
{
// EAE720, EAE770, EAEE30.
Intersector::Intersector(float duration, float step, float threshold, int iterations)
    : duration(duration), step(step), invStep(1.0f / step), threshold(threshold),
      iterations(iterations), state(Initial), time(FLT_MAX),
      point(FLT_MAX, FLT_MAX, FLT_MAX), normal(FLT_MAX, FLT_MAX, FLT_MAX)
{}

void Intersector::operator delete(void* p) noexcept { FnvMemory::Free(p); }

// EAE7A0: the last Evaluate also supplies the parameters used by Finish.
// The PC spills each slope and each new time, not the quotient alone.
void Intersector::Find(const NiPoint3& a, const NiPoint3& b)
{
    const auto miss = [this]() { state = Miss; time = FLT_MAX; };
    const auto derivative = [&](float t, float f) {
        const float previous = Evaluate(a, b, t - step);
        return static_cast<float>((static_cast<double>(f) - previous) * invStep);
    };
    float t = 0;
    float f = Evaluate(a, b, t);
    if (f <= -threshold || f <= FLT_EPSILON)
    {
        time = 0;
        state = f <= -threshold ? Overlap : Contact;
        Finish(a, b);
        return;
    }
    if (a.x == b.x && a.y == b.y && a.z == b.z)
        return miss();
    float slope = derivative(t, f);
    if (slope >= 0)
        return miss();
    const float end = Evaluate(a, b, duration);
    if (end > 0 && derivative(duration, end) < 0)
        return miss();
    for (int i = 1; i <= iterations; ++i)
    {
        t = static_cast<float>(t - static_cast<double>(f) / slope);
        if (t > duration)
            return miss();
        f = Evaluate(a, b, t);
        if (f <= threshold)
            break;
        slope = derivative(t, f);
        if (slope >= 0)
            return miss();
    }
    // Even on exhaustion the PC accepts t without resampling the geometry.
    time = t;
    state = Contact;
    Finish(a, b);
}
}
