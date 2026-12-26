#include "fnv_win32_hk_atom.h"
#include <cstring>

// D925B0: the two property streams start after different reserved point counts.
void __cdecl hkpSimpleContactConstraintAtomUtil_copyContents(
    hkpSimpleContactConstraintAtom* dst, const hkpSimpleContactConstraintAtom* src)
{
    std::memcpy(&dst->m_info, &src->m_info, 32);
    dst->m_numContactPoints = src->m_numContactPoints;
    const unsigned stride = src->m_contactPointPropertiesStriding;
    const auto* points = reinterpret_cast<const unsigned char*>(src + 1);
    auto* out = reinterpret_cast<unsigned char*>(dst + 1);
    const auto* props = points + src->m_numReservedContactPoints * sizeof(hkContactPoint);
    auto* outProps = FnvContactAtom::properties(dst);
    for (int i = 0; i < src->m_numContactPoints; ++i) {
        std::memcpy(out + i * sizeof(hkContactPoint), points + i * sizeof(hkContactPoint), sizeof(hkContactPoint));
        std::memcpy(outProps + i * stride, props + i * stride, stride & ~3u);
    }
}
