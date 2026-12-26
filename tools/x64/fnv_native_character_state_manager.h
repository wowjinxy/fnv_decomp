#pragma once

#include "hkReferencedObject.h"

// PC 00CBC460..00CBC547. The controller installs seven states, but the
// manager initializes and releases eleven slots. Lookups borrow the entry.
struct hkpCharacterStateManager final : hkReferencedObject {
    hkReferencedObject* m_states[11];

    hkpCharacterStateManager();
    ~hkpCharacterStateManager() override;
    hkpCharacterStateManager(const hkpCharacterStateManager&) = delete;
    hkpCharacterStateManager& operator=(const hkpCharacterStateManager&) = delete;
    static void operator delete(void* block) noexcept;
    void registerState(hkReferencedObject* state, int stateType);
    hkReferencedObject* getState(int stateType) const;
};

static_assert(offsetof(hkpCharacterStateManager, m_states) == (sizeof(void*) == 4 ? 8 : 16));
static_assert(sizeof(hkpCharacterStateManager) == (sizeof(void*) == 4 ? 0x34 : 0x68));
