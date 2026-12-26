#pragma once
#include "fnv_win32_hk_job_storage.h"

namespace FnvHkJobs {
    int __cdecl runDynamics(void*, void*);
    int __cdecl popIntegrate(void*, void*, void*, void*);
    int __cdecl finishIntegrate(void*, void*, const void*, void*);
    int __cdecl popCollision(void*, void*, void*, void*);
    int __cdecl finishCollision(void*, void*, const void*, void*);
}
void __cdecl registerWorldJobs(FnvJobQueueStorage* queue);
