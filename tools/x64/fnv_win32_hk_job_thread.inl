#include "fnv_win32_hk_job_thread.h"

namespace {
    // PC FBE810 / FDE270: one process-wide slot (012687C8), separate
    // from the memory router and monitor. Zero is a valid TLS index.
    struct JobThreadSlot {
        DWORD index = TlsAlloc();
        ~JobThreadSlot() { TlsFree(index); }
    } jobThreadSlot;
}

void* fnvJobThread() noexcept {
    return TlsGetValue(jobThreadSlot.index);
}

void fnvSetJobThread(void* number) noexcept {
    TlsSetValue(jobThreadSlot.index, number);
}
