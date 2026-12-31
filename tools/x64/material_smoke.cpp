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
#include "NiRTTI.h"

class NiProperty {
    unsigned char bytes[0x14];
public:
    virtual ~NiProperty() = default;
    virtual const NiRTTI* GetRTTI() const = 0;
};
static_assert(sizeof(NiProperty) == 0x18);
#include "material_fixture.h"
#include "fnv_material_updates.inl"

NiRTTI::NiRTTI(const char* name, const NiRTTI* base) : m_pcName(name), m_pkBaseRTTI(base) {}
const NiRTTI NiMaterialProperty::ms_RTTI("NiMaterialProperty", nullptr);
NiColor::NiColor() : r(0), g(0), b(0) {}
NiMaterialProperty::NiMaterialProperty() = default;
void NiMaterialProperty::LoadBinary(NiStream&) { assert(false); }

// Isolate the light comparisons from the parent scene graph. The parent
// verdict is controllable; the three light comparisons are production code.
struct NiObject {
    unsigned char prefix[0xa8];
};
struct NiDynamicEffect : NiObject {
    unsigned long revID;
    unsigned char rest[0x18];
    void IncRevisionID();
    bool IsEqual(NiObject* other) const { return other && prefix[0] == other->prefix[0]; }
};
#include "NiLight.h"
#include "fnv_light_rgb.h"
#include "fnv_light_updates.inl"
#include "point_fixture.h"

static void CheckLightEquality()
{
    static_assert(sizeof(NiSpotLight) == 0x114);
    NiSpotLight a{}, b{};
    assert(a.IsEqual(&b));
    ++b.prefix[0];
    assert(!a.IsEqual(&b));
    --b.prefix[0];
    ++b.revID;
    b.direction[2] = -1;
    assert(a.IsEqual(&b));
    for (float* field : {&b.m_fDimmer, &b.m_kAmb.r, &b.m_kDiff.g, &b.m_kSpec.b,
                         &b.m_afAttenuation[0], &b.m_afAttenuation[1], &b.m_afAttenuation[2],
                         &b.m_f0108, &b.m_f0110, &b.m_f010c}) {
        *field = 1.0f;
        assert(!a.IsEqual(&b));
        *field = std::numeric_limits<float>::quiet_NaN();
        assert(!b.IsEqual(&b));
        *field = -0.0f;
        assert(a.IsEqual(&b));
    }
}

static void CheckAttenuation()
{
    static_assert(sizeof(NiPointLight) == 0xfc);
    NiPointLight point;
    auto bytes = reinterpret_cast<unsigned char*>(&point);
    std::memset(bytes, 0x5a, sizeof(point));
    point.revID = 0;
    unsigned char expected[sizeof(point)];
    std::memcpy(expected, bytes, sizeof(point));
    auto check = [&](unsigned offset, float value, unsigned rev) {
        std::memcpy(expected + offset, &value, 4);
        std::memcpy(expected + 0xa8, &rev, 4);
        assert(!std::memcmp(expected, bytes, sizeof(point)));
    };
    point.SetConstantAttenuation(2.5f);
    check(0xf0, 2.5f, 1);
    point.SetLinearAttenuation(-0.75f);
    check(0xf4, -0.75f, 2);
    point.SetQuadraticAttenuation(0.125f);
    check(0xf8, 0.125f, 3);
    point.SetLinearAttenuation(-0.75f);
    assert(point.GetConstantAttenuation() == 2.5f);
    assert(point.GetLinearAttenuation() == -0.75f);
    assert(point.GetQuadraticAttenuation() == 0.125f);
    check(0xf4, -0.75f, 4);
}

static void CheckLight()
{
    NiLight light;
    auto bytes = reinterpret_cast<unsigned char*>(&light);
    std::memset(bytes, 0x5a, sizeof(light));
    light.revID = 0xfffffffeu;
    unsigned char expected[sizeof(light)];
    std::memcpy(expected, bytes, sizeof(light));
    const struct Triple { float x, y, z; } point = {1.25f, -0.0f, -3.0f};
    auto check = [&](unsigned revision, unsigned offset, const void* value) {
        std::memcpy(expected + offset, value, 12);
        std::memcpy(expected + 0xa8, &revision, 4);
        assert(!std::memcmp(expected, bytes, sizeof(light)));
    };
    light.SetAmbientColor(DAT_011a9b7c);
    check(0xffffffff, 0xc8, &DAT_011a9b7c);
    light.SetDiffuseColor(FnvLightRGB(point));
    check(0, 0xd4, &point);
    light.SetSpecularColor(DAT_011f4998);
    check(1, 0xe0, &DAT_011f4998);
    light.SetSpecularColor(light.m_kSpec);
    check(2, 0xe0, &DAT_011f4998);
    unsigned revision = 2;
    for (float dimmer : {-0.0f, -0.75f, 1.5f, 1.5f}) {
        light.SetDimmer(dimmer);
        ++revision;
        std::memcpy(expected + 0xc4, &dimmer, 4);
        std::memcpy(expected + 0xa8, &revision, 4);
        assert(!std::memcmp(expected, bytes, sizeof(light)));
    }
}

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
    CheckLight();
    CheckAttenuation();
    CheckLightEquality();
    CheckComparison();
    NiMaterialProperty m;
    assert(m.GetRTTI() == &NiMaterialProperty::ms_RTTI);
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
    std::puts("Win32 material and light: RGB comparison, color writes, shine, alpha, repeated writes, revision wrap and neighbors passed.");
}
