// The isolated test uses the actual native material declaration, with
// a size-only parent fixture. No fake methods enter the game build.
#include <cassert>
#include <cstddef>
#include <cstring>
#include <cstdio>
#include <limits>
#include <initializer_list>
#include "NiColor.h"
#include "fnv_color_values.inl"
#include "fnv_shade_rgb.h"

class NiProperty {
    unsigned char bytes[0x14];
public:
    virtual ~NiProperty() = default;
};
static_assert(sizeof(NiProperty) == 0x18);
#include "material_fixture.h"
#include "fnv_material_updates.inl"

NiColor::NiColor() : r(0), g(0), b(0) {}
NiMaterialProperty::NiMaterialProperty() = default;
void NiMaterialProperty::LoadBinary(NiStream&) { assert(false); }

static void CheckComparison()
{
    using namespace FnvShadeRGB;
    const NiColor zero(-0.0f, 0.0f, -0.0f);
    assert(Equal(zero, DAT_011f4998) && !Different(zero, DAT_011f4998));
    for (float NiColor::*component : {&NiColor::r, &NiColor::g, &NiColor::b})
    {
        NiColor a = zero;
        a.*component = 0.25f;
        assert(!Equal(a, zero) && Different(a, zero));
        a.*component = std::numeric_limits<float>::infinity();
        assert(Equal(a, a) && !Different(a, a));
        a.*component = std::numeric_limits<float>::quiet_NaN();
        assert(!Equal(a, a) && Different(a, a));
    }
}

int main()
{
    CheckComparison();
    NiMaterialProperty m;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&m);
    std::memset(bytes + 0x18, 0x5a, 0x34);
    m.m_uiRevID = std::numeric_limits<unsigned>::max();
    unsigned char expected[sizeof(m)];
    std::memcpy(expected, bytes, sizeof(m));
    auto check = [&](unsigned revision, unsigned offset, const void* value, size_t width) {
        if (value)
            std::memcpy(expected + offset, value, width);
        std::memcpy(expected + 0x44, &revision, 4);
        assert(std::memcmp(expected, bytes, sizeof(m)) == 0);
    };
    const float a = -0.0f, s = 4.0f;
    m.SetAlpha(a);
    check(0, 0x3c, &a, 4);
    m.SetAlpha(a);
    check(1, 0x3c, &a, 4);
    m.SetShine(s);
    check(2, 0x38, &s, 4);
    m.SetShine(s);
    check(3, 0x38, &s, 4);
    const NiColor rgb(0.25f, -0.5f, 2.0f);
    m.SetEmittance(rgb);
    check(4, 0x28, &rgb, 12);
    m.SetEmittance(m.m_emit);
    check(5, 0x28, &rgb, 12);
    m.SetChanged(0);
    check(6, 0, nullptr, 0);
    const float read = m.GetAlpha();
    assert(!std::memcmp(&a, &read, 4) && m.GetShine() == s);
    check(6, 0, nullptr, 0);
    const float black[] = {0, 0, 0};
    const float white[] = {1, 1, 1};
    m.SetEmittance(DAT_011f4998);
    check(7, 0x28, black, 12);
    m.SetEmittance(DAT_011a9b7c);
    check(8, 0x28, white, 12);
    std::puts("Win32 material: RGB comparison, shine, alpha, repeated writes, revision wrap and neighbors passed.");
}
