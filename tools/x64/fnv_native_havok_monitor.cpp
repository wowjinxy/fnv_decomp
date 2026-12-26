// AMD64 Havok monitor ownership and thread attach/detach. The native
// Windows slot is shared with callers that already use a DWORD TLS key.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "hkMemoryRouter.h"
#include "hkMonitorStream.h"
#include "fnv_win32_monitor_slot.h"

#include <new>
#include <stdexcept>
#include <type_traits>

unsigned long DAT_0126835c = TlsAlloc(); // PC monitor stream TLS role.

namespace {
constexpr int kCommandTail = 0x20; // Retail 0x00CB0EB5, not the old member spelling.

struct MonitorState {
    hkMonitorStream stream;
    hkMemoryAllocator* owner;

    explicit MonitorState(hkMemoryAllocator& allocator) : owner(&allocator)
    {
        stream.m_start = nullptr;
        stream.m_end = nullptr;
        stream.m_capacity = nullptr;
        stream.m_capacityMinus16 = nullptr;
        stream.m_isBufferAllocatedOnTheHeap = false;
    }
};
static_assert(std::is_standard_layout_v<MonitorState> && offsetof(MonitorState, stream) == 0);

MonitorState* Attached()
{
    return DAT_0126835c != TLS_OUT_OF_INDEXES ? static_cast<MonitorState*>(TlsGetValue(DAT_0126835c)) : nullptr;
}

hkMemoryAllocator& CurrentDebugAllocator()
{
    auto* debug = hkMemoryRouter::getInstance().m_debug;
    if (!debug)
        throw std::logic_error("Havok debug allocator is not configured on this thread");
    return *debug;
}

int Capacity(hkMonitorStream& stream)
{
    if (!stream.m_start.val())
        return 0;
    return static_cast<int>(stream.m_capacity.val() - stream.m_start.val());
}

void SetBuffer(hkMonitorStream& stream, char* buffer, int size, bool owned)
{
    stream.m_start = buffer;
    stream.m_end = buffer;
    stream.m_capacity = buffer ? buffer + size : nullptr;
    stream.m_capacityMinus16 = size > kCommandTail ? buffer + size - kCommandTail : buffer;
    stream.m_isBufferAllocatedOnTheHeap = owned;
}

void ReleaseBuffer(hkMonitorStream& stream, hkMemoryAllocator& allocator)
{
    if (stream.m_start.val() && stream.m_isBufferAllocatedOnTheHeap)
        allocator.bufFree(stream.m_start.val(), Capacity(stream));
    SetBuffer(stream, nullptr, 0, false);
}

void Resize(hkMonitorStream& stream, int requested)
{
    if (requested <= 0) {
        stream.quit();
        return;
    }
    if (requested == Capacity(stream))
        return;
    auto* state = Attached();
    auto& allocator = state && &state->stream == &stream ? *state->owner : CurrentDebugAllocator();
    int capacity = requested;
    auto* next = static_cast<char*>(allocator.bufAlloc(capacity));
    if (!next)
        throw std::bad_alloc();
    if (capacity <= 0) {
        allocator.bufFree(next, capacity);
        throw std::runtime_error("Havok monitor allocator returned an invalid buffer size");
    }
    ReleaseBuffer(stream, allocator);
    SetBuffer(stream, next, capacity, true);
}
}

hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    auto* state = Attached();
    return state ? &state->stream : nullptr;
}

hkMonitorStream& hkMonitorStream::getInstance()
{
    auto* stream = getInstancePtr();
    if (!stream)
        throw std::logic_error("Havok monitor stream is not installed on this thread");
    return *stream;
}

void hkMonitorStream::init()
{
    if (Attached())
        return;
    auto& allocator = CurrentDebugAllocator();
    auto* memory = allocator.blockAlloc(sizeof(MonitorState));
    if (!memory)
        throw std::bad_alloc();
    auto* state = ::new (memory) MonitorState(allocator);
    if (DAT_0126835c == TLS_OUT_OF_INDEXES || !TlsSetValue(DAT_0126835c, state)) {
        state->~MonitorState();
        allocator.blockFree(state, sizeof(MonitorState));
        throw std::runtime_error("Cannot install the Havok monitor TLS value");
    }
}

void hkMonitorStream::quit()
{
    auto* state = Attached();
    if (!state || &state->stream != this)
        throw std::logic_error("Havok monitor can only detach the current thread's stream");
    auto& allocator = *state->owner;
    if (!TlsSetValue(DAT_0126835c, nullptr))
        throw std::runtime_error("Cannot clear the Havok monitor TLS value");
    ReleaseBuffer(*this, allocator);
    state->~MonitorState();
    allocator.blockFree(state, sizeof(MonitorState));
}

void hkMonitorStream::resize(int bytes) { Resize(*this, bytes); }
void hkMonitorStream::reset() { m_end = m_start.val(); }

extern "C" int hkBaseSystem_initThread(hkMemoryRouter* router) noexcept
{
    if (!router)
        return 1;
    if (hkMonitorStream::getInstancePtr())
        return hkMemoryRouter::getInstancePtr() == router ? 0 : 1;
    auto* previous = hkMemoryRouter::getInstancePtr();
    hkMemoryRouter::replaceInstance(router);
    try {
        hkMonitorStream::init();
    } catch (...) {
        hkMemoryRouter::replaceInstance(previous);
        return 1;
    }
    return 0;
}

extern "C" int hkBaseSystem_quitThread() noexcept
{
    try {
        if (auto* monitor = hkMonitorStream::getInstancePtr())
            monitor->quit();
    } catch (...) {
        return 1;
    }
    hkMemoryRouter::replaceInstance(nullptr);
    return 0;
}

// 0x00CB0DA0/0x00CB0E50 also have callers that already expose the
// typed native stream. Other stand-in layouts are migrated individually.
void hkMonitorStream_reset(hkMonitorStream* stream) { stream->reset(); }
void hkMonitorStream_resize(hkMonitorStream* stream, int bytes) { stream->resize(bytes); }
void hkMonitorStream_init() { hkMonitorStream::init(); }
