// E74120: flush the renderer's prepacked geometry before BeginScene.
#include "fnv_win32_vertex_upload.h"
#include "fnv_win32_geometry_groups.h"
#include "fnv_dx9_index_buffers.h"
#include "NiD3DShaderDeclaration.h"

struct PacketObj;
struct PacketTarget;
void __stdcall ApplyPacketUpdate(PacketObj*, PacketTarget*, int);
extern bool DAT_0126f0d0;

namespace FnvPrecache {
static_assert(offsetof(NiDX9Renderer, m_kRendererLock) == 0x80);
static_assert(offsetof(NiDX9Renderer, m_kPrecacheCriticalSection) == 0x100);
static_assert(offsetof(NiDX9Renderer, m_prepack) == 0x610);
static_assert(offsetof(NiDX9Renderer, m_vertexBuffers) == 0x8bc);
static_assert(offsetof(NiDX9Renderer, m_indexBuffers) == 0x8c0);
static_assert(offsetof(NiGeometryBufferData, m_pusIndexArray) == 0x50);
static_assert(offsetof(NiGeometryData, m_usDirtyFlags) == 0xe);

static void indices(NiDX9IndexBufferManager* manager, NiGeometryBufferData& packet)
{
    if (!packet.m_pusIndexArray)
        return;
    unsigned count = 0, capacity = 0;
    if (packet.m_pusIndexData) {
        for (unsigned n = packet.m_uiMaximumIndex; n; )
            count += packet.m_pusIndexData[--n];
        capacity = count;
    } else if (packet.m_eRequestType == 4) {
        count = 3 * packet.m_uiIndexArrayCount;
        capacity = 3 * packet.m_uiMinimumIndex;
    } else if (packet.m_eRequestType == 5) {
        count = 2 + packet.m_uiIndexArrayCount;
        capacity = 2 + packet.m_uiMinimumIndex;
    }
    unsigned bytes = packet.m_uiPrimitiveCount;
    auto* old = reinterpret_cast<IDirect3DIndexBuffer9*>(packet.m_pkIndexBuffer);
    auto* buffer = manager->PackBuffer(packet.m_pusIndexArray, count, capacity, old, bytes,
                                       !DAT_0126f0d0, packet.m_bIsInitialized ? 16 : 0);
    packet.m_pkIndexBuffer = reinterpret_cast<COMBaseInterface*>(buffer);
    packet.m_uiStartIndex = count;
    packet.m_uiPrimitiveCount = bytes;
}

static NiVBChip* lookup(const Entry& entry)
{
    const auto& packet = *entry.packet;
    return entry.stream < packet.m_uiRegisterStreamCount ?
        packet.m_ppkVertexBuffers[entry.stream] : nullptr;
}

static void upload(NiDX9Renderer* renderer, Entry& item, NiVBChip* chip, char* out)
{
    auto* decl = static_cast<NiD3DShaderDeclaration*>(item.declaration);
    auto* part = static_cast<FnvPartition*>(item.partition);
    if (!decl || !decl->CreateVertexBufferChip(item.data, item.skin, part, 0xfff,
                                                chip, item.stream, out, false, 0)) {
        auto* vb = renderer->m_vertexBuffers;
        if (part)
            FnvVertexUpload::PackSkinned(vb, item.data, item.skin, part, 0xfff, chip, out);
        else
            FnvVertexUpload::Pack(vb, item.data, item.skin, 0xfff, chip, out);
    }
    if (!item.stream)
        indices(renderer->m_indexBuffers, *item.packet);
}

static void flush(NiDX9Renderer* renderer)
{
    auto& map = renderer->m_prepack;
    Entry* retired = nullptr;
    for (void* pos = map.GetFirstPos(); pos;) {
        unsigned key;
        Entry* item;
        map.GetNext(pos, key, item);
        if (!item)
            continue;
        char* base = nullptr;
        NiVBChip* last = nullptr;
        auto* vb = renderer->m_vertexBuffers;
        if (key) {
            unsigned lo = ~0u, hi = 0;
            for (auto* p = item; p; p = p->next) {
                last = lookup(*p);
                const unsigned begin = last->m_uiOffset;
                const unsigned end = begin + last->m_uiSize;
                if (begin < lo) lo = begin;
                if (end > hi) hi = end;
            }
            if (hi <= lo)
                continue;
            base = vb->LockVB(last->m_pkVB, lo, hi - lo, last->m_uiLockFlags);
        }
        while (item) {
            Entry* next = item->next;
            if (key) {
                last = lookup(*item);
                upload(renderer, *item, last, base + last->m_uiOffset);
            } else if (!item->stream) {
                Prepare(renderer, *item);
            }
            item->next = retired;
            retired = item;
            item = next;
        }
        if (key)
            vb->UnlockVB(last->m_pkVB);
    }
    map.RemoveAll();
    while (retired) {
        Entry* next = retired->next;
        auto* data = retired->data;
        if ((data->m_usDirtyFlags & 0x7000) == 0x4000 && !retired->stream) {
            data->m_usDirtyFlags &= 0xf000;
            ApplyPacketUpdate(reinterpret_cast<PacketObj*>(data),
                              reinterpret_cast<PacketTarget*>(retired->skin),
                              reinterpret_cast<int>(retired->partition));
        }
        Dispose(retired);
        retired = next;
    }
}

void Perform(NiDX9Renderer* renderer)
{
    auto* outer = reinterpret_cast<CRITICAL_SECTION*>(renderer->m_kRendererLock);
    auto* inner = reinterpret_cast<CRITICAL_SECTION*>(renderer->m_kPrecacheCriticalSection);
    EnterCriticalSection(outer);
    EnterCriticalSection(inner);
    flush(renderer);
    LeaveCriticalSection(inner);
    LeaveCriticalSection(outer);
}
}

void NiDX9Renderer::PerformPrecache()
{
    FnvPrecache::Perform(this);
}
