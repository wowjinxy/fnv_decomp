#include "fnv_win32_hk_atom.h"
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include <cstring>

// D92510: the atom stores the aligned size, not the allocator's bucket size.
hkpSimpleContactConstraintAtom* __cdecl hkpSimpleContactConstraintAtomUtil_allocateAtom(
    int reserved, int extraA, int extraB, int maximum)
{
    const unsigned stride = 0x14u + 4u * (unsigned(extraA) + unsigned(extraB));
    const unsigned bytes = (reserved * (stride + sizeof(hkContactPoint)) + 0x3fu) & ~15u;
    auto& heap = hkMemoryRouter::getInstance().heap();
    auto* atom = static_cast<hkpSimpleContactConstraintAtom*>(heap.blockAlloc(RoundUpToBucketSize(bytes)));
    atom->m_numUserDatasForBodyA = static_cast<unsigned char>(extraA);
    atom->m_numUserDatasForBodyB = static_cast<unsigned char>(extraB);
    atom->m_maxNumContactPoints = static_cast<unsigned short>(maximum);
    atom->m_sizeOfAllAtoms = static_cast<unsigned short>(bytes);
    atom->m_numReservedContactPoints = static_cast<unsigned short>(reserved);
    atom->m_contactPointPropertiesStriding = static_cast<unsigned char>(stride);
    atom->m_info = 0;
    atom->unk12 = 3;
    std::memset(&atom->unk14, 0, 28);
    atom->m_type = 0x16;
    atom->m_numContactPoints = 0;
    return atom;
}

// D92740: leave the caller's flag untouched if there is no reallocation.
hkpSimpleContactConstraintAtom* __cdecl ShrinkBlockIfSparse(
    hkpSimpleContactConstraintAtom* atom, int extra, hkBool& resized)
{
    if ((atom->m_numContactPoints + extra) * 2 > atom->m_numReservedContactPoints)
        return atom;
    auto* result = hkpSimpleContactConstraintAtomUtil_allocateAtom(atom->m_numReservedContactPoints / 2,
        atom->m_numUserDatasForBodyA, atom->m_numUserDatasForBodyB, atom->m_maxNumContactPoints);
    hkpSimpleContactConstraintAtomUtil_copyContents(result, atom);
    const int bucket = RoundUpToBucketSize(atom->m_sizeOfAllAtoms);
    hkMemoryRouter::getInstance().heap().blockFree(atom, bucket);
    resized = true;
    return result;
}
