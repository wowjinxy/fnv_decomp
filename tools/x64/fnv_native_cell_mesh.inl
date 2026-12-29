// PC 00621d10 / 00621e60 / 00621e80. Use the embedded array and the
// actual Havok world owner instead of this+8 and 32-bit address copies.
#include "bhkRigidBody.h"
#include "NiTNewInterface.h"
#include "fnv_native_tes_array.inl"

using CellBodyPtr = NiPointer<bhkRigidBody>;
template<> CellBodyPtr* NiTNewInterface<CellBodyPtr>::Allocate(unsigned count)
{
    return new CellBodyPtr[count];
}
template<> void NiTNewInterface<CellBodyPtr>::Deallocate(CellBodyPtr* p) { delete[] p; }

int DAT_011cc1c8 = 0;
CellMopp::CellMopp() : spRigidBodyA(0, 1) { ++DAT_011cc1c8; }

void CellMopp::Remove()
{
    Kill();
    spRigidBodyA.RemoveAll();
}

// PC 9938B0 reads +0xC (effective count), not +0xA (slot count).
static unsigned CellBodyCount(const NiTObjectArray<CellBodyPtr>& bodies)
{
#if defined(_M_IX86)
    return bodies.GetEffectiveSize();
#else
    return bodies.GetSize();
#endif
}

bool CellMopp::QCreated() { return CellBodyCount(spRigidBodyA) != 0; }

// 00621ef0 -> 00621480. Slot 37 on a rigid body returns its hkpWorld,
// not a form ID. Only the first slot determines attachment.
bhkWorld* GetBhkWorldOwner(void* world);
bhkWorld* CellMopp::AttachedWorld()
{
    auto* body = CellBodyCount(spRigidBodyA) ? spRigidBodyA.GetAt(0).m_pObject : nullptr;
    return body ? GetBhkWorldOwner(body->v37()) : nullptr;
}

void CellMopp::Kill()
{
    if (!AttachedWorld())
        return;
    // 005380d0 dispatches slot 40 on the body, not the world.
    for (unsigned i = 0; i < CellBodyCount(spRigidBodyA); ++i)
        if (auto* body = spRigidBodyA.GetAt(i).m_pObject)
            body->vf40();
}
