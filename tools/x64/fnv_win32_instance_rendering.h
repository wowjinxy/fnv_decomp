#pragma once

#include "MemoryManager.h"
extern MemoryManager g_memoryManager;

// BD9120 and the two vector allocations in BD6190 / BC1D40 saturate
// unsigned multiplication on overflow, even when size is not a constant.
namespace FnvInstance {
template<class T> T* AllocateArray(unsigned count)
{
    const unsigned bytes = count > ~0u / sizeof(T) ? ~0u : count * sizeof(T);
    return static_cast<T*>(g_memoryManager.Allocate(bytes));
}
}

class BSInstanceRendering
{
public:
    BSInstanceRendering();
    ~BSInstanceRendering();
    BSInstanceRendering(const BSInstanceRendering&) = delete;
    BSInstanceRendering& operator=(const BSInstanceRendering&) = delete;
    static void* operator new(size_t bytes) noexcept { return g_memoryManager.Allocate(bytes); }
    static void operator delete(void* p) { g_memoryManager.Deallocate(p); }
private:
    unsigned* stages;
};
static_assert(sizeof(BSInstanceRendering) == 4);
