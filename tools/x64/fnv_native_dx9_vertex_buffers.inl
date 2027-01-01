#include "fnv_dx9_vertex_buffers.h"
#if defined(_M_IX86)
#include "fnv_native_allocator.h"
#endif
#include "NiColorA.h"
#include "NiPoint2.h"
#include <d3d9.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <utility>

namespace FnvStartup { namespace VertexBuffers {
struct ReleaseBuffer {
    void operator()(IDirect3DVertexBuffer9* buffer) const { buffer->Release(); }
};
using Buffer = std::unique_ptr<IDirect3DVertexBuffer9, ReleaseBuffer>;

unsigned ColorByte(float value)
{
    // Valid Gamebryo colors are in [0,1]. Truncate, as the PC packer does.
    return value >= 1.0f ? 255u : value > 0.0f ? static_cast<unsigned>(value * 255.0f) : 0u;
}

void StoreTransformed(unsigned char* out, unsigned stride, unsigned count, const NiPoint2* positions,
                      const NiColorA* colors, const NiPoint2* uv)
{
    for (unsigned i = 0; i < count; ++i, out += stride)
    {
        const float xyzw[]{positions[i].x, positions[i].y, 0.0f, 1.0f};
        std::memcpy(out, xyzw, sizeof(xyzw));
        auto* next = out + sizeof(xyzw);
        if (colors)
        {
            const auto& c = colors[i];
            const unsigned argb = (ColorByte(c.a) << 24) | (ColorByte(c.r) << 16) |
                                  (ColorByte(c.g) << 8) | ColorByte(c.b);
            std::memcpy(next, &argb, sizeof(argb));
            next += sizeof(argb);
        }
        if (uv)
        {
            const float coords[]{uv[i].x, uv[i].y};
            std::memcpy(next, coords, sizeof(coords));
        }
    }
}
} }

struct NiDX9VertexBufferManager::State {
    struct Stream {
        FnvStartup::VertexBuffers::Buffer buffer;
        unsigned capacity = 0;
        unsigned used = 0;
        std::uint64_t serial = 0;
    };
    explicit State(IDirect3DDevice9& value) : device(value) { device.AddRef(); }
    ~State() {
#if defined(_M_IX86)
        _NiFree_00aa10f0(staging);
#endif
        streams.clear();
        device.Release();
    }
#if defined(_M_IX86)
    std::recursive_mutex upload;
    char* staging = nullptr;
    unsigned capacity = 0;
    void* locked = nullptr;
    unsigned size = 0;
#endif

    IDirect3DDevice9& device;
    std::unordered_map<DWORD, Stream> streams;
    std::mutex mutex;
    std::uint64_t serial = 0;
    unsigned frame = 0;
};

// PC 0x00e8d0e0 and 0x00e8ceb0: give the manager its own device reference.
NiDX9VertexBufferManager::NiDX9VertexBufferManager(IDirect3DDevice9& device)
    : m_state(new State(device)) {}

NiDX9VertexBufferManager::~NiDX9VertexBufferManager()
{
    DestroyDefaultBuffers();
    delete m_state;
}

#if defined(_M_IX86)
// E8BFF0 / E8C0D0. Lock the device first. The scratch copy belongs to
// the manager, so serialize its use from here until copy-back.
char* NiDX9VertexBufferManager::LockVB(IDirect3DVertexBuffer9* buffer,
    unsigned offset, unsigned size, unsigned flags)
{
    void* target = nullptr;
    if (FAILED(buffer->Lock(offset, size, &target, flags)))
        return nullptr;
    auto& state = *m_state;
    state.upload.lock();
    if (state.capacity < size)
    {
        _NiFree_00aa10f0(state.staging);
        state.staging = static_cast<char*>(_NiMalloc_00aa1070(size));
        state.capacity = size;
    }
    state.locked = target;
    state.size = size;
    if (!(flags & (D3DLOCK_DISCARD | D3DLOCK_NOOVERWRITE)))
        std::memcpy(state.staging, target, size);
    return state.staging;
}

bool NiDX9VertexBufferManager::UnlockVB(IDirect3DVertexBuffer9* buffer)
{
    auto& state = *m_state;
    std::memcpy(state.locked, state.staging, state.size);
    state.locked = nullptr;
    state.size = 0;
    state.upload.unlock();
    return SUCCEEDED(buffer->Unlock());
}

// E8BF90 reads the counter advanced by E8BF80, not a shader name.
unsigned NiDX9VertexBufferManager::GetFrameID() const
{
    const std::lock_guard<std::mutex> lock(m_state->mutex);
    return m_state->frame;
}
#endif

NiDX9VertexBufferManager::DynamicSlice NiDX9VertexBufferManager::PackTransformedVB(unsigned count,
    const NiPoint2* positions, const NiColorA* colors, const NiPoint2* uv)
{
    using namespace FnvStartup::VertexBuffers;
    const unsigned stride = 4u * sizeof(float) + (colors ? sizeof(unsigned) : 0u) + (uv ? 2u * sizeof(float) : 0u);
    if (!positions || !count || count > (std::numeric_limits<unsigned short>::max)())
        return {};
    const auto fvf = DWORD{D3DFVF_XYZRHW} | (colors ? D3DFVF_DIFFUSE : 0u) | (uv ? D3DFVF_TEX1 : 0u);
    const unsigned bytes = count * stride;
    auto& state = *m_state;
    const std::lock_guard<std::mutex> lock(state.mutex);
    auto& stream = state.streams[fvf];

    // PC 0x00e95550 / 0x00e987c0: one dynamic set per FVF and a 2 KiB
    // initial block. Append without overwriting live vertices; wrap at 0.
    Buffer replacement;
    auto* buffer = stream.buffer.get();
    unsigned capacity = stream.capacity;
    if (!buffer || bytes > capacity)
    {
        capacity = (std::max)(2048u, (bytes + 15u) & ~15u);
        buffer = nullptr;
        if (FAILED(state.device.CreateVertexBuffer(capacity, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                fvf, D3DPOOL_DEFAULT, &buffer, nullptr)))
            return {};
        replacement.reset(buffer);
    }
    const bool discard = replacement || !stream.used || bytes > capacity - stream.used;
    const unsigned offset = discard ? 0 : stream.used;
    const DWORD flags = discard ? D3DLOCK_DISCARD : D3DLOCK_NOOVERWRITE;
    void* bits = nullptr;
    if (FAILED(buffer->Lock(offset, bytes, &bits, flags)))
        return {};
    if (discard && !replacement)
    {
        stream.serial = ++state.serial; // DISCARD invalidates prior regions even if Unlock fails
        stream.used = 0;
    }
    if (bits)
        StoreTransformed(static_cast<unsigned char*>(bits), stride, count, positions, colors, uv);
    if (FAILED(buffer->Unlock()) || !bits)
        return {};
    if (replacement)
    {
        stream.buffer = std::move(replacement);
        stream.capacity = capacity;
        stream.serial = ++state.serial;
    }
    stream.used = offset + bytes;

    DynamicSlice slice;
    slice.vertexCount = count;
    slice.stride = stride;
    slice.offset = offset;
    slice.fvf = fvf;
    slice.lockFlags = flags;
    slice.owner = this;
    slice.serial = stream.serial;
    slice.frame = state.frame;
    return slice;
}

bool NiDX9VertexBufferManager::BindDynamic(const DynamicSlice& slice)
{
    auto& state = *m_state;
    const std::lock_guard<std::mutex> lock(state.mutex);
    if (slice.owner != this || slice.frame != state.frame || !slice.vertexCount || !slice.stride)
        return false;
    const auto found = state.streams.find(slice.fvf);
    if (found == state.streams.end())
        return false;
    const auto& stream = found->second;
    if (!stream.buffer || slice.serial != stream.serial || slice.offset > stream.used ||
        slice.vertexCount > (stream.used - slice.offset) / slice.stride)
        return false;
    // Bind the whole stream. The draw uses offset/stride as its base vertex,
    // also supporting adapters without D3DDEVCAPS2_STREAMOFFSET.
    return SUCCEEDED(state.device.SetFVF(slice.fvf)) &&
           SUCCEEDED(state.device.SetStreamSource(0, stream.buffer.get(), 0, slice.stride));
}

void NiDX9VertexBufferManager::EndFrame() // PC 0x00e8bf80
{
    const std::lock_guard<std::mutex> lock(m_state->mutex);
    ++m_state->frame;
}

void NiDX9VertexBufferManager::DestroyDefaultBuffers() // PC 0x00e8cd60
{
    const std::lock_guard<std::mutex> lock(m_state->mutex);
    if (!m_state->streams.empty())
        m_state->device.SetStreamSource(0, nullptr, 0, 0);
    m_state->streams.clear();
}
