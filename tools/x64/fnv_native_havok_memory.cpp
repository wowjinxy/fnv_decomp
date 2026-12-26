// The shared AMD64 Havok memory boundary. No copied x86 TLS slot numbers
// or alternate struct layouts are needed to store a native router pointer.
#include "hkMemorySystem.h"
#include "hkArray.h"
#include "fnv_native_allocator.h"
#include "fnv_native_havok_memory.h"

#include <algorithm>
#include <atomic>
#include <cstring>
#include <stdexcept>

namespace {
thread_local hkMemoryRouter* threadRouter = nullptr;
std::atomic<hkMemorySystem*> memorySystem{nullptr};
}

// PC bhkMemoryAllocator blockAlloc/blockFree (0x00C66170/0x00C661A0)
// obtain 16-byte alignment from the Bethesda heap. Its native allocation
// already provides that alignment, so the x86 prefix is unnecessary.
bhkMemoryAllocator::~bhkMemoryAllocator() = default;
void* bhkMemoryAllocator::blockAlloc(int bytes)
{
    return bytes >= 0 ? FnvMemory::Allocate(static_cast<size_t>(bytes), 16) : nullptr;
}
void bhkMemoryAllocator::blockFree(void* item, int) { FnvMemory::Free(item); }
int bhkMemoryAllocator::getAllocatedSize(const void*, int requested) { return requested; } // PC 0x00C661C0
void bhkMemoryAllocator::getMemoryStatistics(MemoryStatistics&) {} // PC 0x00A89AF0 leaves the caller's record alone.

hkMemoryAllocator::~hkMemoryAllocator() = default; // PC 0x00CBF1A0
hkMemoryAllocator::MemoryStatistics::MemoryStatistics()
    : m_allocated(0), m_inUse(0), m_peakInUse(0), m_available(0), m_totalAvailable(0), m_largestBlock(0)
{}
void* hkMemoryAllocator::bufAlloc(int& bytes) { return blockAlloc(bytes); }
void hkMemoryAllocator::bufFree(void* item, int bytes) { blockFree(item, bytes); }

void* hkMemoryAllocator::bufRealloc(void* old, int oldBytes, int& requested)
{
    if (requested < 0 || oldBytes < 0)
        return nullptr;
    void* next = bufAlloc(requested);
    if (!next)
        return nullptr;
    if (old) {
        std::memcpy(next, old, static_cast<size_t>((std::min)(oldBytes, requested)));
        bufFree(old, oldBytes);
    }
    return next;
}

// PC 0x00C908C0. The erased argument may be any hkArrayBase<T>. Copy its
// header representation rather than accessing it as an unrelated specialization.
namespace {
struct ArrayHeader {
    void* data;
    int size;
    int capacityAndFlags;
};
using ByteArray = hkArrayBase<unsigned char>;
static_assert(sizeof(ArrayHeader) == sizeof(ByteArray));
static_assert(offsetof(ArrayHeader, data) == offsetof(ByteArray, m_data));
static_assert(offsetof(ArrayHeader, size) == offsetof(ByteArray, m_iElementCount));
static_assert(offsetof(ArrayHeader, capacityAndFlags) == offsetof(ByteArray, m_iCapacityState));
}

void hkArrayUtil::_reserve(hkMemoryAllocator& mem, void* array, int count, int stride)
{
    ArrayHeader header;
    std::memcpy(&header, array, sizeof(header));
    int bytes = count * stride;
    if (header.capacityAndFlags & ByteArray::DONT_DEALLOCATE_FLAG) {
        void* next = mem.bufAlloc(bytes);
        if (header.size)
            std::memcpy(next, header.data, static_cast<size_t>(header.size) * stride);
        header.data = next;
    } else {
        const int capacity = header.capacityAndFlags & ByteArray::CAPACITY_MASK;
        header.data = mem.bufRealloc(header.data, capacity * stride, bytes);
    }
    // Both allocator calls can round up their in/out byte count.
    header.capacityAndFlags = bytes / stride;
    std::memcpy(array, &header, sizeof(header));
}

// PC 0x00C90940 doubles the live count, not the capacity.
void hkArrayUtil::_reserveMore(hkMemoryAllocator& mem, void* array, int stride)
{
    int size;
    std::memcpy(&size, static_cast<const unsigned char*>(array) + offsetof(ArrayHeader, size), sizeof(size));
    _reserve(mem, array, size ? size * 2 : 1, stride);
}

void hkMemoryAllocator::blockAllocBatch(void** out, int count, int bytes)
{
    for (int i = 0; i < count; ++i)
        out[i] = blockAlloc(bytes);
}

void hkMemoryAllocator::blockFreeBatch(void** items, int count, int bytes)
{
    for (int i = 0; i < count; ++i)
        if (items[i])
            blockFree(items[i], bytes);
}

bool hkMemoryAllocator::canAllocSingleBlock(int bytes) { return canAllocTotal(bytes); } // PC 0x00CBF260
bool hkMemoryAllocator::canAllocTotal(int bytes) { return bytes >= 0; } // PC 0x00CBF270 has no budget query.
void hkMemoryAllocator::resetPeakMemoryStatistics() {} // PC 0x00A29680

hkStackMemory::hkStackMemory() : m_next(nullptr), m_start(nullptr), m_end(nullptr) {}

// PC 0x00C85770 zeroes the three stack pointers and five allocator slots.
// Also initialize native user data so new routers never expose an indeterminate pointer.
hkMemoryRouter::hkMemoryRouter()
    : m_temp(nullptr), m_heap(nullptr), m_debug(nullptr), m_solver(nullptr), m_global(nullptr), m_userData(nullptr)
{}

hkMemoryRouter* hkMemoryRouter::getInstancePtr() { return threadRouter; }

hkMemoryRouter& hkMemoryRouter::getInstance()
{
    if (!threadRouter)
        throw std::logic_error("Havok memory router is not installed on this thread");
    return *threadRouter;
}

void hkMemoryRouter::replaceInstance(hkMemoryRouter* router) { threadRouter = router; }

// 0x00C85730/50/60 are a setter and two accessors to the same TLS key.
// The pointer return is kept for the matching units using that exact type.
extern "C" void SetThreadLocalValue(void* router) { hkMemoryRouter::replaceInstance(static_cast<hkMemoryRouter*>(router)); }
hkMemoryRouter* hkMemoryRouter_getInstance() { return hkMemoryRouter::getInstancePtr(); }
hkMemoryRouter* GetMemoryRouterC68() { return &hkMemoryRouter::getInstance(); }

hkMemorySystem::FrameInfo::FrameInfo() : m_stackSize(0x32000), m_solverBufferSize(0x600000) {}
void hkMemorySystem::ReplaceInstance(hkMemorySystem* system) { memorySystem.store(system, std::memory_order_release); }
hkMemorySystem* hkMemorySystem::GetMonitorStream() { return memorySystem.load(std::memory_order_acquire); }
