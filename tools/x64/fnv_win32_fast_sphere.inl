#include "fnv_sphere_init.h"
#include "NiSphereBV.h"

namespace fnv_00eac1d0 {
void* __fastcall InitAndMaybeFree(NiBoundingVolume*, void*, bool);
}

namespace FnvCollision
{
    // 0126FA68 is a single static sphere. Use the same raw record ABI
    // as the safe converter and the int* callback registered by NiPick.
    struct FastSphere
    {
        int words[5];

        // 00FC7680: unit sphere at NiPoint3::ZERO.
        FastSphere() { FnvPoint::InitUnitSphere(words); }

        // 00FDE3C0: restore the base table, never deallocate static storage.
        ~FastSphere()
        {
            fnv_00eac1d0::InitAndMaybeFree(reinterpret_cast<NiBoundingVolume*>(words), nullptr, false);
        }
    };
    static_assert(sizeof(FastSphere) == 20 && sizeof(FastSphere) == sizeof(NiSphereBV));
    static_assert(alignof(FastSphere) >= alignof(NiSphereBV));
    static_assert(offsetof(NiSphereBV, m_kSphere) == 4 && offsetof(NiSphere, m_fRadius) == 12);

    static FastSphere fastSphere;
}
