"""Win32 error shader E90590/E90760: PC color, transform and CRT sequencing."""
from build_x64 import ROOT
from test_x86_pair_map import check
from x86_curve_owners import definition


def run():
    scene = (ROOT / 'tools/x64/fnv_native_scene_stream.cpp').read_text()
    ctor = definition(scene, 'NiTransform::NiTransform()')
    check('error_values', r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_error_values.inl"
''' + ctor + r'''

static_assert(sizeof(NiTransform) == 0x34 && offsetof(NiTransform, m_Translate) == 0x24);
static_assert(offsetof(NiTransform, m_fScale) == 0x30);

int main()
{
    // ECADB8 LCG, then the PC float stores and integer truncation. 52
    // distinguishes all three axes from a prematurely rounded multiply.
    // 1646 and 1967 give exact blue samples of 0 and 32767 respectively.
    const struct {
        unsigned seed, argb, xyz[3];
        int seventh;
    } cases[] = {
        {1,    0xff80c798, {0x4036b849, 0xbf286141, 0x3f8a434c}, 11478},
        {52,   0xff80a5fe, {0xbfe25b5d, 0xbe527f64, 0x40015da7}, 6373},
        {1646, 0xff949280, {0x403d6d5f, 0xc012b9f9, 0x4009eb40}, 19651},
        {1967, 0xff99b8ff, {0x3f297063, 0xbff6f246, 0xc0160500}, 2940},
    };
    NiTransform world;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            world.m_Rotate.m_pEntry[row][col] = static_cast<float>(row * 3 + col + 1);
    world.m_Translate.x = 0.25f;
    world.m_Translate.y = -1.375f;
    world.m_Translate.z = 1.25f;
    world.m_fScale = 2.75f;
    for (const auto& c : cases) {
        std::srand(c.seed);
        const unsigned argb = FnvErrorValues::Color();
        assert(argb == c.argb);
        auto copy = world;
        FnvErrorValues::Jitter(copy, 42.1875f);
        assert(!std::memcmp(&copy.m_Translate, c.xyz, sizeof(c.xyz)));
        assert(!std::memcmp(&copy.m_Rotate, &world.m_Rotate, sizeof(world.m_Rotate)));
        assert(copy.m_fScale == world.m_fScale);
        assert(std::rand() == c.seventh);
    }
    std::srand(1);
    auto copy = world;
    FnvErrorValues::Jitter(copy, 0.f);
    assert(!std::memcmp(&copy, &world, sizeof(world)));
    assert(std::rand() == 26500); // zero radius still consumes three samples
}
''', headers=('include/NiTransform.h', 'include/NiMatrix3.h', 'include/NiPoint3.h', 'include/NiSphere.h'))


if __name__ == '__main__':
    run()
