"""Verify both compiled Win32 float wrappers against the PC conversion order."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_power import RENDERER


def run():
    renderer = source(RENDERER)
    inner = method(renderer, 'float __cdecl powf_004dd150(float _X, float _Y)')
    outer = method(renderer, 'float pow_004dd130(float _X, float _Y)')
    check('power', r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include "fnv_win32_power.h"
int main() {
    float (*volatile first)(float, float) = ::powf_004dd150;
    float (*volatile second)(float, float) = ::fnv_004dd130::pow_004dd130;
    const float powers[] = {0.0f, 0.25f, 0.75f, 1.0f, 2.2f, 3.0f, -1.25f};
    for (int i = -255; i <= 255; i++) {
        const float x = float(i / 255.0);
        for (float y : powers) {
            const float expected = float(std::pow(double(x), double(y)));
            const float a = first(x, y), b = second(x, y);
            if (std::isnan(expected)) {
                assert(std::isnan(a) && std::isnan(b));
            } else {
                assert(!std::memcmp(&a, &expected, sizeof(a)));
                assert(!std::memcmp(&b, &expected, sizeof(b)));
            }
        }
    }
    assert(first(10.f, -2.f) == .01f);
    assert(second(-2.f, 3.f) == -8.f);
    assert(std::signbit(first(-0.f, 3.f)));
}
''', companions=['\n'.join(['#include <cmath>', '#include "fnv_win32_power.h"',
                            inner, 'namespace fnv_004dd130 {', outer, '}'])])


if __name__ == '__main__':
    run()
