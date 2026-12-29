#pragma once
#include <stddef.h>

// PC 011F5B04 and 011F5B08. Nullable task manager, not the AI thread pool.
namespace FnvParallel {
extern unsigned char* manager;
extern unsigned char timedOut;
struct RenderSemaphore {
    volatile long count;
    unsigned unknown04;
    void* handle;

    int Signal();
    int Wait(unsigned ms);
};
static_assert(sizeof(RenderSemaphore) == 12 && offsetof(RenderSemaphore, handle) == 8);

// 00A3A730 dispatches slot 0xA0 with (0, task, priority, 1).
// Particle systems instead call 0x8C with two arguments.
struct TaskQueue {
    struct Methods {
        void* prior[40];
        bool (__thiscall* submit)(TaskQueue*, int, void*, int, int);
    }* methods;
    bool AddTask(void* task, int priority);
};
static_assert(offsetof(TaskQueue::Methods, submit) == 0xa0);
}

unsigned char* NiParallelUpdateTaskManager_Get();
bool NiParallelUpdateTaskManager_IsActive();
int NiParallelUpdateTaskManager_SignalRenderSema();
int NiParallelUpdateTaskManager_WaitRenderSema(int);
void NiParallelUpdateTaskManager_BeginUpdate();
void NiParallelUpdateTaskManager_EndUpdate();
void NiParallelUpdateTaskManager_Shutdown();
