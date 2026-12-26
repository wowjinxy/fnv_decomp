#pragma once
#include <cstddef>
#include "fnv_win32_hk_thread_handle.h"
#include "fnv_win32_hk_semaphore.h"

struct FnvJobQueueStorage;
struct FnvHkThread {
    using Entry = unsigned long (__stdcall*)(void*);
    FnvHkThreadHandle handle;
    unsigned reserved;
    unsigned long idLow, idHigh;
    int start(Entry func, void* arg, const char* name, unsigned long stackSize);
};
static_assert(sizeof(FnvHkThread) == 16 && offsetof(FnvHkThread, idLow) == 8);

struct FnvPoolShared {
    FnvJobQueueStorage* queue;
    FUN_00d04370_cls completion;
    int count, stackBytes, monitorBytes;
    bool running;
    FnvPoolShared* initialize();
};
struct FnvPoolWorker {
    FnvPoolShared* shared;
    int reserved;
    FnvHkThread thread;
    int number;
    unsigned long processor;
    unsigned char stop, reset;
    FUN_00d04370_cls wake;
    char *begin, *end;
    FnvPoolWorker* initialize();
};
static_assert(sizeof(FnvPoolShared) == 24 && offsetof(FnvPoolShared, completion) == 4);
static_assert(offsetof(FnvPoolShared, count) == 8 && offsetof(FnvPoolShared, monitorBytes) == 16);
static_assert(offsetof(FnvPoolShared, running) == 20);
static_assert(sizeof(FnvPoolWorker) == 0x30 && offsetof(FnvPoolWorker, thread) == 8);
static_assert(offsetof(FnvPoolWorker, number) == 0x18 && offsetof(FnvPoolWorker, processor) == 0x1c);
static_assert(offsetof(FnvPoolWorker, stop) == 0x20 && offsetof(FnvPoolWorker, reset) == 0x21);
static_assert(offsetof(FnvPoolWorker, wake) == 0x24 && offsetof(FnvPoolWorker, begin) == 0x28);
