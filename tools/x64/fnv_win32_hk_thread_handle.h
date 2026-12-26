#pragma once

// PC D87910, D87920, D87A70. This is the handle at worker +8,
// not the entire thread record. The stop operation closes without waiting.
struct FnvHkThreadHandle {
    void* m_hHandle;
    FnvHkThreadHandle* hkThread_hkThread();
    void hkThread_stopThread();
    void hkThread_stopThread_ForwardCall_00d87a70();
};
static_assert(sizeof(FnvHkThreadHandle) == 4);
