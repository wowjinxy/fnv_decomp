#include "fnv_win32_rotation_fill.h"
#include "fnv_win32_rotation_io.h"
#include "fnv_win32_rotation_math.h"
#include <cstring>

namespace FnvRotation {
namespace {
NiQuaternion Load(const float* q)
{
    return NiQuaternion(q[0], q[1], q[2], q[3]);
}

void Store(float* q, const NiQuaternion& value)
{
    q[0] = value.m_fW;
    q[1] = value.m_fX;
    q[2] = value.m_fY;
    q[3] = value.m_fZ;
}

NiQuaternion Difference(const NiQuaternion& a, const NiQuaternion& b)
{
    return NiQuaternion(a.m_fW - b.m_fW, a.m_fX - b.m_fX, a.m_fY - b.m_fY, a.m_fZ - b.m_fZ);
}

// 00A2BEB0 uses relative logs in two different frames and the actual
// adjacent time intervals. Outgoing is at +0x20, incoming at +0x30.
void Controls(FnvRotationIO::TCB& key, const FnvRotationIO::TCB& prev, const FnvRotationIO::TCB& next)
{
    const auto q = Load(key.base.rotation);
    const auto left = NiQuaternion_Log(HamiltonProduct(Conjugate(Load(prev.base.rotation)), q));
    const auto right = NiQuaternion_Log(HamiltonProduct(Conjugate(q), Load(next.base.rotation)));
    const float inverse = 1.f / (next.base.time - prev.base.time);
    const float earlier = (key.base.time - prev.base.time) * inverse * (1.f - key.tension);
    const float later = (next.base.time - key.base.time) * inverse * (1.f - key.tension);
    const float cm = 1.f - key.continuity, cp = 1.f + key.continuity;
    const float bm = 1.f - key.bias, bp = 1.f + key.bias;
    auto out = right * (earlier * cm * bm) + left * (earlier * cp * bp);
    auto in = right * (later * cp * bm) + left * (later * cm * bp);
    Store(key.controls[0], HamiltonProduct(q, NiQuaternion_Exp(Difference(out, right) * .5f)));
    Store(key.controls[1], HamiltonProduct(q, NiQuaternion_Exp(Difference(left, in) * .5f)));
}
}

// 00A28AB0 selects the sign against the preceding corrected quaternion
// before clamping W. Do not renormalize or change X/Y/Z in the second pass.
void __cdecl Fill(void* data, unsigned count, unsigned char stride)
{
    auto rotation = [&](unsigned i) { return static_cast<char*>(data) + stride * i + 4; };
    for (unsigned i = 1; i < count; ++i)
    {
        float a[4], b[4];
        std::memcpy(a, rotation(i - 1), sizeof(a));
        std::memcpy(b, rotation(i), sizeof(b));
        if (a[0]*b[0] + a[1]*b[1] + a[2]*b[2] + a[3]*b[3] < 0.f)
        {
            for (float& f : b)
                f = -f;
            std::memcpy(rotation(i), b, sizeof(b));
        }
    }
    for (unsigned i = 0; i < count; ++i)
    {
        float w;
        std::memcpy(&w, rotation(i), sizeof(w));
        if (w < -1.f || w > 1.f)
        {
            w = w < -1.f ? -1.f : 1.f;
            std::memcpy(rotation(i), &w, sizeof(w));
        }
    }
}

// 00A2D670
void __cdecl FillLinear(void* data, unsigned count, unsigned char stride)
{
    Fill(data, count, stride);
}

// 00A28DC0 and 00A2C130 both skip the base pass for a single key.
void __cdecl FillBezier(void* data, unsigned count, unsigned char stride)
{
    if (count < 2)
        return;
    Fill(data, count, stride);
    auto* keys = static_cast<FnvRotationIO::Bezier*>(data);
    for (unsigned i = 0; i < count; ++i)
        Store(keys[i].intermediate, NiQuaternion_Intermediate(
            Load(keys[i ? i - 1 : i].base.rotation), Load(keys[i].base.rotation),
            Load(keys[i + 1 < count ? i + 1 : i].base.rotation)));
}

void __cdecl FillTCB(void* data, unsigned count, unsigned char stride)
{
    if (count < 2)
        return;
    Fill(data, count, stride);
    auto* keys = static_cast<FnvRotationIO::TCB*>(data);
    for (unsigned i = 0; i < count; ++i)
        Controls(keys[i], keys[i ? i - 1 : i], keys[i + 1 < count ? i + 1 : i]);
}
}
