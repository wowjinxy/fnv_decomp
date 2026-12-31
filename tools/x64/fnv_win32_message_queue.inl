#include "fnv_win32_message_queue.h"
#include "fnv_win32_trivial_array.h"
#include <cstring>

// 011DA4F4 and the byte flags are in zero-initialized data. The saved
// disable bit is distinct from the bit consulted while enqueuing.
unsigned g_messageQueueHead = 0;
static bool s_messagesDisabled;
static bool s_savedDisable;
static bool s_inMessageCallback;
static bool s_closedInCallback;
static bool s_messageQueued;

// 007AB590 -> 006B3EB0(0,0). CRT registration remains in the same unit.
GlobalObject_007ab590::GlobalObject_007ab590() : buffer(nullptr), size(0), capacity(0) {}
GlobalObject_007ab590::~GlobalObject_007ab590() { Clear(true); }

GlobalObject_007ab590::Entry* GlobalObject_007ab590::Allocate(unsigned n)
{
    return static_cast<Entry*>(FormHeap_Allocate(n * sizeof(Entry)));
}
void GlobalObject_007ab590::Release(Entry* p) { FormHeapFreeAndLog_00401030(p); }
GlobalObject_007ab590::Entry* GlobalObject_007ab590::Resize(Entry* p, unsigned n)
{
    return static_cast<Entry*>(Reallocate(p, n * sizeof(Entry)));
}

// 008454F0. No per-element releases: 0072BA80 is trivial for pointers.
void GlobalObject_007ab590::Clear(bool freeBuffer)
{
    if (!buffer) return;
    if (freeBuffer) {
        Release(buffer);
        buffer = nullptr;
        capacity = 0;
    }
    size = 0;
}

static unsigned NextMessageCapacity(unsigned capacity)
{
    return capacity > 1024 ? capacity + 1024 : capacity * 2;
}

// 007CB2E0 -> 00761540: first four slots, then resize a full buffer.
unsigned GlobalObject_007ab590::Add(Entry const& entry)
{
    if (size == capacity) {
        const unsigned count = capacity ? NextMessageCapacity(capacity) : 4;
        buffer = capacity ? Resize(buffer, count) : Allocate(count);
        capacity = count;
    }
    const unsigned index = size++;
    buffer[index] = entry;
    return index;
}

// 006F23D0. Inserting in the middle of a full queue allocates a new
// buffer, unlike appending. 0042FB60 copies overlapping ranges in order.
void GlobalObject_007ab590::Insert(unsigned index, Entry const& entry)
{
    if (index == size) {
        Add(entry);
        return;
    }
    if (size == capacity) {
        const unsigned count = NextMessageCapacity(capacity);
        Entry* next = Allocate(count);
        std::memcpy(next, buffer, index * sizeof(Entry));
        std::memcpy(next + index + 1, buffer + index, (size - index) * sizeof(Entry));
        Release(buffer);
        buffer = next;
        capacity = count;
    } else {
        std::memmove(buffer + index + 1, buffer + index, (size - index) * sizeof(Entry));
    }
    ++size;
    buffer[index] = entry;
}

// 006BF8F0 calls 006F3170 before removing, not after decrementing size.
void GlobalObject_007ab590::Remove(unsigned index, bool shrink)
{
    const unsigned tail = size - index - 1;
    if (shrink && size <= (capacity > 1024 ? capacity - 2048 : capacity / 4)) {
        const unsigned count = capacity > 2048 ? capacity - 1024 : capacity / 2;
        Entry* next = Allocate(count);
        std::memcpy(next, buffer, index * sizeof(Entry));
        std::memcpy(next + index, buffer + index + 1, tail * sizeof(Entry));
        Release(buffer);
        buffer = next;
        capacity = count;
    } else {
        std::memmove(buffer + index, buffer + index + 1, tail * sizeof(Entry));
    }
    --size;
}

// 007A8960: release the separately allocated character array before the
// five StrMem destructors run in reverse member order.
FUN_007a8850::~FUN_007a8850()
{
    FormHeapFreeAndLog_00401030(icon);
    icon = nullptr;
}
