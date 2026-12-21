
// src/fallout/ai/bsplayerdistancecheckcontroller.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout/ai/bsplayerdistancecheckcontroller.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

#include "../../../include/NiRTTI.h"
#include "../../../include/BSPlayerDistanceCheckController.h"
#include "../../../include/NiObjectTypeChecks.h"
#include "../../../include/PlayerCharacter.h"
#include "../../../include/PlayerGlobals.h"

// @fnv 0x008d1610
const NiRTTI* BSPlayerDistanceCheckController::GetRTTI() const
{
    return &ms_RTTI;
}

// Runs the destructor and, when bit 0 of flags is set, frees this with operator delete; returns this.
// @fnv 0x008d1620
// pdb: BSPlayerDistanceCheckController::`scalar deleting destructor' | BSPlayerDistanceCheckController.obj | retail, vtable slot, high
void* __thiscall BSPlayerDistanceCheckController::ScalarDeletingDestructor(unsigned int flags)
{
    this->BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController();
    if (flags & 1)
        BSPlayerDistanceCheckController::operator delete(this, 0x3c);
    return this;
}

// @fnv 0x008d1740
// pdb: BSPlayerDistanceCheckController::CreateClone | BSPlayerDistanceCheckController.obj | retail, vtable slot, high
// pdb params: kCloning
// pdb locals: pkClone
NiObject* BSPlayerDistanceCheckController::MakeClone(CloningProcess& process)
{
    BSPlayerDistanceCheckController* result = new BSPlayerDistanceCheckController;
    CopyMembers(result, process);
    return result;
}

// @fnv 0x008d1670
// pdb: BSPlayerDistanceCheckController::Update | BSPlayerDistanceCheckController.obj | retail, vtable slot, high
// pdb params: UpdateData
// pdb locals: ptarget, diff
void BSPlayerDistanceCheckController::Update(NiUpdateData&)
{
    if (fCheckDistance < 0.0f || !pfnCallback || !g_thePlayer)
        return;

    NiAVObject* target = static_cast<NiAVObject*>(NiObject_DynamicCast(
        &FnvStartup::NiAVObjectRTTI, m_pkTarget));
    if (!target)
        return;

    const TESObjectREFR* player = g_thePlayer;
    const NiPoint3 diff = *player->GetPos() - target->m_kWorld.m_Translate;
    if (diff.ComputeMagnitude() < fCheckDistance)
        pfnCallback(target);
}

// @fnv 0x008d1720
bool BSPlayerDistanceCheckController::TargetIsRequiredType() const
{
    return HasAVObjectTarget();
}

// @fnv 0x008d1650
// pdb: BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController | BSPlayerDistanceCheckController.obj | debug, upstream name already matches, high
BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController()
{}
