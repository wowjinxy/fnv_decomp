#include "CombatProcedureBeInCover.h"
#include <cstddef>

static_assert(offsetof(CombatController, m_pkQueuedProcedure) == 0x88);
static_assert(offsetof(CombatProcedureBeInCover, eState) == 0x10);

// 0099A3E0
bool CombatProcedureBeInCover::GetBehindCover()
{
    return eState != COVER_STATE_WAITING_OUT_OF_COVER &&
           eState != COVER_STATE_FIRING_OUT_OF_COVER;
}

// 0099A360. CombatState.h currently describes only the first eight bytes.
bool CombatState::CheckShouldUpdateDetection(Actor*, Actor* target)
{
    const auto* state = reinterpret_cast<const unsigned char*>(this);
    if (target != *reinterpret_cast<Actor* const*>(state + 0x1c0))
        return true;
    if (*reinterpret_cast<const int*>(state + 0x6c) > 0)
    {
        auto* controller = *reinterpret_cast<CombatController* const*>(state + 0x1c4);
        auto* queued = controller->m_pkQueuedProcedure;
        if (queued && queued->GetType() == CombatProcedure::BE_IN_COVER)
            return !static_cast<CombatProcedureBeInCover*>(queued)->GetBehindCover();
    }
    return true;
}
