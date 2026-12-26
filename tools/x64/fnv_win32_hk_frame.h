#pragma once

#include "hkMemorySystem.h"
#include "hkFreeListAllocator.h"

// PC 012686CC mirrors the embedded allocator, not the backing allocator
// or the installed hkMemorySystem. CD09D0 clears it before teardown.
extern hkFreeListAllocator* hkPublishedFreeList;

struct FnvHkFreeListFrame {
    hkMemorySystem::FrameInfo info;
    hkFreeListAllocator* allocator;

    void publish(hkFreeListAllocator& embedded) {
        hkPublishedFreeList = &embedded;
        allocator = &embedded;
    }
};

static_assert(sizeof(FnvHkFreeListFrame) == 12 &&
              offsetof(FnvHkFreeListFrame, allocator) == 8 &&
              offsetof(hkMemorySystem::FrameInfo, m_solverBufferSize) == 4);
