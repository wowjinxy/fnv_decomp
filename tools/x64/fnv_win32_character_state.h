#pragma once

#include "fnv_native_character_state_manager.h"
#include "hkpCharacterContext.h"

// PC bhkCharacterController has an hkpCharacterContext base at +3E0.
// The matching bhkCharacterProxy declaration doesn't model its full size.
namespace FnvCharacter {
void freeController(void* p) noexcept;
struct PendingStateView {
    unsigned char prefix[0x3f0];
    int active;
    unsigned char beforePending[0x520 - 0x3f4];
    int pending;
    void applyPending();
};
static_assert(offsetof(PendingStateView, active) == 0x3f0);
static_assert(offsetof(PendingStateView, pending) == 0x520);
struct ControllerView {
    unsigned char prefix[0x3e0];
    hkpCharacterContext context;
    hkReferencedObject* currentState() const;
};
static_assert(offsetof(ControllerView, context) == 0x3e0);
static_assert(offsetof(hkpCharacterContext, unk0C) == 0xc);
static_assert(offsetof(hkpCharacterContext, unk10) == 0x10);
}
int __fastcall hkpCharacterContext_getState(hkpCharacterContext*);
