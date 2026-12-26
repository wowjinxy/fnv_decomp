#pragma once
#include <cstddef>
#include <cstring>

// Each result has variable trailing storage, unlike the fixed worker scratch.
struct FnvAgentSectorResult {
    int maximum, added, removed, changed;
    struct Commands {
        int offset, size, capacity;
        char* get() { return reinterpret_cast<char*>(this) + offset; }
    } commands;
    int reserved;
};
static_assert(sizeof(FnvAgentSectorResult) == 0x20 &&
              offsetof(FnvAgentSectorResult, commands) == 0x10);

struct FnvAgentSectorHeader {
    int count, remaining, blockBytes;
    static FnvAgentSectorHeader* __cdecl allocate(int tasks, int entries);
    void deallocate();

    // The table starts at +0x0c and has exactly one pointer per task.
    FnvAgentSectorResult* result(int index) const {
        FnvAgentSectorResult* p;
        std::memcpy(&p, reinterpret_cast<const char*>(this + 1) + index * sizeof p, sizeof p);
        return p;
    }
};
static_assert(sizeof(FnvAgentSectorHeader) == 12 && sizeof(void*) == 4);
