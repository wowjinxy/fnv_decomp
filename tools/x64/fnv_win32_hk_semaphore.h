#pragma once
struct FUN_00d04370_cls
{
    void* m_hHandle;
    FUN_00d04370_cls* hkSemaphore_ctor(long initialCount, long maxCount);
    void ForwardCall_00d04370();
    int release(int count);
};
static_assert(sizeof(FUN_00d04370_cls) == 4);

// D04380 reads the handle at ECX. D043B0 adapts a stack argument to ECX.
int __fastcall hkSemaphore_acquire(void* semaphore);
int __cdecl hkSemaphore_acquire_ForwardCall_00d043b0(void* semaphore);
int __cdecl hkSemaphoreBusyWait_release(FUN_00d04370_cls* semaphore, int count);
