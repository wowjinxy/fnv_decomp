#include "fnv_win32_rigid_point.h"
#include "fnv_win32_rigid_velocity.h"
#include "NiPoint3.h"
#include "hkVector4.h"

static_assert(sizeof(NiPoint3) == 12 && sizeof(hkVector4) == 16);
NiPoint3& __cdecl SetNiPoint3FromHkVector4(NiPoint3&, const hkVector4&);

// @fnv 0x004a3970
// Angular velocities and normals do not use the world scale (004587D0).
NiPoint3& __cdecl HK2NINS(NiPoint3& out, const hkVector4& in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
    return out;
}

// @fnv 0x00560d50
void __fastcall FnvHavok::readLinearPoint(const void* wrapper, int, NiPoint3& out)
{
    SetNiPoint3FromHkVector4(out, *static_cast<const hkVector4*>(linearVelocity(wrapper)));
}

// @fnv 0x00560de0
void __fastcall FnvHavok::readAngularPoint(const void* wrapper, int, NiPoint3& out)
{
    HK2NINS(out, *static_cast<const hkVector4*>(angularVelocity(wrapper)));
}
