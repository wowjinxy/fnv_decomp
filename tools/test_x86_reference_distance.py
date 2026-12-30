"""Check 00572380 with the actual Win32 Gamebryo point and math providers."""
from test_scene_bounds import excerpt
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x64_startup_crt import numeric_storage


def run():
    crt = numeric_storage()
    body = method(source('src/fallout_shared/tesobjectrefr.cpp'),
                  'float TESObjectREFR::GetDistanceFromPoint(')
    check('reference_distance', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>
#include "NiPoint3.h"
struct TESObjectREFR {
    unsigned char prefix[0x30];
    struct { NiPoint3 Location; } data;
    unsigned guard;
    float GetDistanceFromPoint(const NiPoint3&);
};
''', crt[crt.index('double FUN_00ec6054('):crt.index('\n', crt.index('float sqrt_004019b0('))],
        excerpt('src/staging/blk_00440000_od.cpp', 'float __cdecl NiSqrt_004579e0(float value)', '\n}'),
        excerpt('src/gamebryo2.2/corelibs/nimain/console/nipoint3.inl',
                'float NiPoint3::ComputeMagnitude() const', '\n}'),
        excerpt('src/staging/blk_00ea0000_o2.cpp', 'inline NiPoint3 NiPoint3::operator-(const NiPoint3&', '\n}'),
        body, r'''
int main()
{
    TESObjectREFR ref;
    std::memset(&ref, 0xa5, sizeof(ref));
    auto& p = ref.data.Location;
    p.x = -30; p.y = 11; p.z = -2;
    const auto before = ref;
    assert(ref.GetDistanceFromPoint(p) == 0);
    NiPoint3 q = p;
    q.z += 12;
    assert(ref.GetDistanceFromPoint(q) == 12);
    q.x += 3;
    q.y -= 4;
    assert(ref.GetDistanceFromPoint(q) == 13);
    assert(q.x == -27 && q.y == 7 && q.z == 10);
    q.z = std::numeric_limits<float>::infinity();
    assert(std::isinf(ref.GetDistanceFromPoint(q)));
    q.x = std::numeric_limits<float>::quiet_NaN();
    assert(std::isnan(ref.GetDistanceFromPoint(q)));
    assert(!std::memcmp(&before, &ref, sizeof(ref)));
}
''']), ('include/NiPoint3.h',))


if __name__ == '__main__':
    run()
