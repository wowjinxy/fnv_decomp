#pragma once

#include <stddef.h>
#include "RecursiveSpinLock.h"

// PC AA5860 / AA58D0. The Xbox declaration has a smaller lock.
class ScrapHeapManager
{
public:
    struct Entry
    {
        char* buffer;
        unsigned size;
    };

    Entry entries[64];
    unsigned count;
    unsigned totalSize;
    unsigned char padding[0x18];
    RecursiveSpinLock bufferLock;

    ScrapHeapManager();
    ~ScrapHeapManager();
    static void* operator new(size_t size) noexcept;
    static void operator delete(void* storage) noexcept;
    static ScrapHeapManager& Instance();
    static void Init();
    void FreeAllBuffers();
    char* RequestBuffer(unsigned& requestedSize);
    void ReleaseBuffer(char* buffer, unsigned size);
    char* AllocateBuffer(unsigned size);
    void ReleaseBufferContents(char* buffer, unsigned offset, unsigned size);
    void FreeBuffer(char* buffer, unsigned size);
    void FreeTailOfBlock(char* buffer, unsigned offset, unsigned size);
    void RemoveEntry(unsigned index);
};
static_assert(sizeof(ScrapHeapManager::Entry) == 8);
static_assert(offsetof(ScrapHeapManager, count) == 0x200);
static_assert(offsetof(ScrapHeapManager, totalSize) == 0x204);
static_assert(offsetof(ScrapHeapManager, bufferLock) == 0x220);
static_assert(sizeof(ScrapHeapManager) == 0x240 && alignof(ScrapHeapManager) == 32);

void ScrapHeapManager_Shutdown();
