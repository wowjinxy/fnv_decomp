#include "fnv_dx9_index_buffers.h"
#include <d3d9.h>
#include <array>
#include <cstring>
#include <limits>
#include <memory>
#include <unordered_map>

namespace FnvStartup { namespace IndexBuffers {
struct ReleaseIndexBuffer {
    void operator()(IDirect3DIndexBuffer9* buffer) const { buffer->Release(); }
};
using Buffer = std::unique_ptr<IDirect3DIndexBuffer9, ReleaseIndexBuffer>;

bool Fits(IDirect3DIndexBuffer9* buffer, unsigned bytes, DWORD usage, int pool)
{
    D3DINDEXBUFFER_DESC desc{};
    return buffer && SUCCEEDED(buffer->GetDesc(&desc)) && desc.Format == D3DFMT_INDEX16 &&
           desc.Type == D3DRTYPE_INDEXBUFFER && desc.Usage == usage && int(desc.Pool) == pool && desc.Size >= bytes;
}

template <class Write>
bool Fill(IDirect3DIndexBuffer9& buffer, unsigned bytes, Write write)
{
    void* data = nullptr;
    if (FAILED(buffer.Lock(0, bytes, &data, 0)))
        return false;
    if (data)
        write(static_cast<unsigned short*>(data));
    const HRESULT result = buffer.Unlock();
    return data && SUCCEEDED(result);
}
} }

struct NiDX9IndexBufferManager::State {
    struct Slot {
        FnvStartup::IndexBuffers::Buffer buffer;
        unsigned bytes = 0;
    };
    struct Cache {
        std::array<Slot, 5> slots;
        unsigned next = 0;
    };
    IDirect3DDevice9* device;
    Slot quads, lines;
    std::array<std::unordered_map<unsigned, Cache>, 3> perPool;
    unsigned populatedQuads = 0;
};

// PC 0x00e8fb20/0x00e8f840: hold the device and the two transient index
// buffers separately from the three per-pool caches. Unbind before teardown.
NiDX9IndexBufferManager::NiDX9IndexBufferManager(IDirect3DDevice9* device)
    : m_state(new State{})
{
    m_state->device = device;
    if (device)
        device->AddRef();
}

NiDX9IndexBufferManager::~NiDX9IndexBufferManager()
{
    auto* device = m_state->device;
    if (device)
        device->SetIndices(nullptr);
    delete m_state;
    if (device)
        device->Release();
}

// PC 0x00e8f190.
IDirect3DIndexBuffer9* NiDX9IndexBufferManager::CreateIndexBuffer(
    unsigned bytes, DWORD usage, int format, int pool, D3DINDEXBUFFER_DESC* desc)
{
    IDirect3DIndexBuffer9* buffer = nullptr;
    if (!m_state->device || !bytes || FAILED(m_state->device->CreateIndexBuffer(
            bytes, usage, static_cast<D3DFORMAT>(format), static_cast<D3DPOOL>(pool), &buffer, nullptr)))
        return nullptr;
    if (desc && FAILED(buffer->GetDesc(desc)))
    {
        buffer->Release();
        return nullptr;
    }
    return buffer;
}

#if defined(_M_IX86)
#include "fnv_win32_renderer_diagnostics.h"

// PC E8F200. A replacement does not release the previous buffer. Only a
// newly created buffer publishes its capacity, before the first Lock.
IDirect3DIndexBuffer9* NiDX9IndexBufferManager::PackBuffer(const unsigned short* indices,
    unsigned count, unsigned capacity, IDirect3DIndexBuffer9* previous, unsigned& capacityBytes,
    unsigned pool, unsigned usage)
{
    auto* device = m_state->device;
    if (!device || !indices)
        return nullptr;
    const unsigned bytes = capacity * sizeof(*indices);
    auto* buffer = previous;
    if (!FnvStartup::IndexBuffers::Fits(buffer, bytes, usage, static_cast<int>(pool)))
    {
        buffer = nullptr;
        if (FAILED(device->CreateIndexBuffer(bytes, usage, D3DFMT_INDEX16,
                static_cast<D3DPOOL>(pool), &buffer, nullptr)))
        {
            FnvDX9::Diagnostic("NiDX9IndexBufferManager::CreateIndexBuffer FAILED");
            buffer = nullptr;
        }
        if (!buffer)
        {
            FnvDX9::Diagnostic("NiDX9IndexBufferManager::PackBuffer> Failed to create index buffer\n");
            return nullptr;
        }
        capacityBytes = bytes;
    }
    const unsigned written = count * sizeof(*indices);
    if (written)
    {
        void* data = nullptr;
        if (SUCCEEDED(buffer->Lock(0, written, &data, 0)))
        {
            std::memcpy(data, indices, written);
            buffer->Unlock();
        }
        else
        {
            // E8F332..E8F350 does this even for a reused buffer, returning
            // the original address without taking another reference.
            FnvDX9::Diagnostic("NiDX9IndexBufferManager::PackBuffer> Failed to lock index buffer\n");
            buffer->Unlock();
            buffer->Release();
        }
    }
    return buffer;
}
#endif

// Native upload deliberately does not release caller-owned storage on failed Lock.
IDirect3DIndexBuffer9* NiDX9IndexBufferManager::Upload(const unsigned short* indices, unsigned count,
    IDirect3DIndexBuffer9* buffer, unsigned capacity, DWORD usage, int pool, unsigned& capacityBytes)
{
    using namespace FnvStartup::IndexBuffers;
    if (!indices || count > capacity || capacity > (std::numeric_limits<unsigned>::max)() / 2)
        return nullptr;
    const unsigned bytes = capacity * 2;
    Buffer replacement;
    if (!Fits(buffer, bytes, usage, pool))
    {
        replacement.reset(CreateIndexBuffer(bytes, usage, D3DFMT_INDEX16, pool));
        buffer = replacement.get();
    }
    if (!buffer || (count && !Fill(*buffer, count * 2, [&](unsigned short* out) {
            std::memcpy(out, indices, count * sizeof(*indices));
        })))
        return nullptr;
    if (replacement)
        capacityBytes = bytes;
    return replacement ? replacement.release() : buffer;
}

// PC 0x00e8f360: turn quads into the two indexed triangles 012 and 023.
IDirect3DIndexBuffer9* NiDX9IndexBufferManager::GetQuadBuffer(unsigned minQuads, unsigned capacityQuads,
    bool populate, DWORD usage, int pool)
{
    using namespace FnvStartup::IndexBuffers;
    if (!minQuads || minQuads > capacityQuads || capacityQuads > 16384)
        return nullptr;
    auto& slot = m_state->quads;
    const bool reuse = Fits(slot.buffer.get(), minQuads * 12, usage, pool);
    Buffer replacement;
    auto* buffer = slot.buffer.get();
    const unsigned quads = reuse ? slot.bytes / 12 : capacityQuads;
    if (!reuse)
    {
        replacement.reset(CreateIndexBuffer(quads * 12, usage, D3DFMT_INDEX16, pool));
        buffer = replacement.get();
    }
    if (!buffer)
        return nullptr;
    if (populate && (!reuse || m_state->populatedQuads < minQuads))
    {
        if (!Fill(*buffer, quads * 12, [&](unsigned short* out) {
                for (unsigned v = 0; v < quads * 4; v += 4)
                {
                    *out++ = static_cast<unsigned short>(v);
                    *out++ = static_cast<unsigned short>(v + 1);
                    *out++ = static_cast<unsigned short>(v + 2);
                    *out++ = static_cast<unsigned short>(v);
                    *out++ = static_cast<unsigned short>(v + 2);
                    *out++ = static_cast<unsigned short>(v + 3);
                }
            }))
        {
            if (reuse)
                m_state->populatedQuads = 0;
            return nullptr;
        }
        m_state->populatedQuads = quads;
    }
    else if (!reuse)
        m_state->populatedQuads = 0;
    if (replacement)
        slot = {std::move(replacement), quads * 12};
    return buffer;
}

// PC 0x00e8f520: each flag connects vertex i to i+1; the last wraps to 0.
IDirect3DIndexBuffer9* NiDX9IndexBufferManager::ResizeTempLineConnectivityIB(unsigned vertexCount,
    const unsigned char* connect, unsigned* indexCount, DWORD usage, int pool)
{
    using namespace FnvStartup::IndexBuffers;
    if (!vertexCount || vertexCount > 65536 || !connect || !indexCount)
        return nullptr;
    *indexCount = 0;
    const unsigned bytes = (vertexCount + 1) * 4;
    auto& slot = m_state->lines;
    Buffer replacement;
    auto* buffer = slot.buffer.get();
    if (!Fits(buffer, bytes, usage, pool))
    {
        replacement.reset(CreateIndexBuffer(bytes, usage, D3DFMT_INDEX16, pool));
        buffer = replacement.get();
    }
    unsigned written = 0;
    if (!buffer || !Fill(*buffer, bytes, [&](unsigned short* out) {
            for (unsigned i = 0; i < vertexCount; ++i)
                if (connect[i])
                {
                    out[written++] = static_cast<unsigned short>(i);
                    out[written++] = static_cast<unsigned short>(i + 1 == vertexCount ? 0 : i + 1);
                }
        }))
        return nullptr;
    if (replacement)
        slot = {std::move(replacement), bytes};
    *indexCount = written;
    return buffer;
}

// PC 0x00e8fa80/0x00e8fc50. The original has five slots per pool/usage/format,
// but reuses a slot even when its capacity is smaller than the new request.
// The native caller may lock the requested range: require at least that size.
IDirect3DIndexBuffer9* NiDX9IndexBufferManager::AcquireCachedBuffer(unsigned bytes, DWORD usage, int format, int pool)
{
    if (!bytes || pool < D3DPOOL_DEFAULT || pool > D3DPOOL_SYSTEMMEM)
        return nullptr;
    const auto key = (static_cast<unsigned>(usage) << 16) | static_cast<unsigned>(format);
    auto& cache = m_state->perPool[static_cast<unsigned>(pool)][key];
    auto& slot = cache.slots[cache.next];
    if (!slot.buffer || slot.bytes < bytes)
    {
        FnvStartup::IndexBuffers::Buffer replacement(CreateIndexBuffer(bytes, usage, format, pool));
        if (!replacement)
            return nullptr;
        slot = {std::move(replacement), bytes};
    }
    cache.next = (cache.next + 1) % static_cast<unsigned>(cache.slots.size());
    return slot.buffer.get();
}

// PC 0x00e8f6d0: keep the managed/system-memory ring contents across reset,
// but release the transient quad and line buffers irrespective of their pool.
void NiDX9IndexBufferManager::DestroyDefaultBuffers()
{
    if (m_state->device)
        m_state->device->SetIndices(nullptr);
    m_state->perPool[D3DPOOL_DEFAULT].clear();
    m_state->quads = {};
    m_state->lines = {};
    m_state->populatedQuads = 0;
}
