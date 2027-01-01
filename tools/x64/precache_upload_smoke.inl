// Real queue, pool, vertex/index uploads and dispatcher; record the two
// out-of-unit geometry notifications and COM device operations.
bool DAT_0126f0d0 = false;
namespace CacheTest {
static NiDX9Renderer* owner;
static unsigned calls, cleared, packed;
static unsigned short indices[8];
static void* slots[14];
static Handle indexBuffer{slots};
static unsigned expectedBytes;
static HRESULT __stdcall unbind(Handle* h, IDirect3DIndexBuffer9* buffer)
{
    assert(h == &device && !buffer);
    return S_OK;
}
static HRESULT __stdcall create(Handle* h, unsigned bytes, DWORD usage, D3DFORMAT format, D3DPOOL pool,
                                IDirect3DIndexBuffer9** result, HANDLE*)
{
    assert(h == &device && bytes == expectedBytes && usage == 16 && format == D3DFMT_INDEX16);
    assert(pool == D3DPOOL_MANAGED);
    *result = reinterpret_cast<IDirect3DIndexBuffer9*>(&indexBuffer);
    return S_OK;
}
static HRESULT __stdcall lock(Handle* h, unsigned offset, unsigned bytes, void** out, DWORD flags)
{
    assert(h == &indexBuffer && !offset && bytes == 6 && !flags);
    *out = indices;
    return S_OK;
}
static HRESULT __stdcall unlock(Handle* h)
{
    assert(h == &indexBuffer);
    ++packed;
    return S_OK;
}
static void inside()
{
    for (auto* p : {owner->m_kRendererLock, owner->m_kPrecacheCriticalSection})
        assert(reinterpret_cast<CRITICAL_SECTION*>(p)->RecursionCount == 1);
}
}
void FnvPrecache::Prepare(NiDX9Renderer* renderer, Entry& item)
{
    using namespace CacheTest;
    inside();
    assert(renderer == owner && !item.stream && renderer->m_prepack.GetFirstPos());
    assert(item.data->m_usDirtyFlags == 0x4fff);
    ++calls;
}
void __stdcall ApplyPacketUpdate(PacketObj* obj, PacketTarget*, int)
{
    using namespace CacheTest;
    inside();
    assert(!owner->m_prepack.GetFirstPos());
    assert(reinterpret_cast<NiGeometryData*>(obj)->m_usDirtyFlags == 0x4000);
    ++cleared;
}

static void checkPrecache(NiDX9Renderer* renderer)
{
    using namespace CacheTest;
    namespace P = FnvPrecache;
    owner = renderer;
    auto* outer = reinterpret_cast<CRITICAL_SECTION*>(renderer->m_kRendererLock);
    auto* inner = reinterpret_cast<CRITICAL_SECTION*>(renderer->m_kPrecacheCriticalSection);
    InitializeCriticalSection(outer);
    InitializeCriticalSection(inner);
    auto& map = *::new (&renderer->m_prepack) P::Map(37);
    Packet<NiGeometryData> geo;
    Packet<NiGeometryBufferData> pkt;
    auto* g = geo.get();
    auto* b = pkt.get();
    *reinterpret_cast<void***>(g) = geoSlots;
    g->m_pkBuffData = b;
    g->m_usDirtyFlags = 0x4fff;
    devSlots[27] = reinterpret_cast<void*>(&create);
    devSlots[104] = reinterpret_cast<void*>(&unbind);
    slots[11] = reinterpret_cast<void*>(&CacheTest::lock);
    slots[12] = reinterpret_cast<void*>(&CacheTest::unlock);
    NiDX9IndexBufferManager ib(renderer->pD3DDevice);
    renderer->m_indexBuffers = &ib;
    renderer->m_vertexBuffers = manager;
    auto queue = [&](unsigned key, unsigned stream) {
        P::Enqueue(map, key, {g, nullptr, nullptr, nullptr, 0, 0, b, stream, nullptr});
        P::Entry* head = nullptr;
        assert(map.GetAt(key, head) && head && head->stream == stream);
        return head;
    };
    P::Perform(renderer);
    auto* first = queue(0, 0);
    auto* second = queue(0, 1);
    assert(second->next == first);
    P::Perform(renderer);
    assert(calls == 1 && cleared == 1 && !map.GetFirstPos());
    assert(!FnvMemory::Size(first) && !FnvMemory::Size(second));
    g->m_usDirtyFlags = 0x3123;
    float xyz[] = {1, 2, 3};
    g->m_pkVertex = reinterpret_cast<NiPoint3*>(xyz);
    g->m_usVertices = 1;
    unsigned strides[2]{};
    b->m_puiVertexStrides = strides;
    NiVBChip low{}, high{};

    low.m_pkVB = high.m_pkVB = replacement.m_pkVB;
    low.m_uiSize = high.m_uiSize = high.m_uiOffset = 24;
    NiVBChip* chips[] = {&low, &high};
    b->m_ppkVertexBuffers = chips;
    b->m_uiRegisterStreamCount = 2;
    const unsigned short order[] = {0, 2, 1}, lengths[] = {1, 2};
    b->m_pusIndexArray = order;
    b->m_bIsInitialized = true;
    lockStart = 0;
    for (unsigned mode : {4u, 5u, 0u}) {
        b->m_pkIndexBuffer = nullptr;
        b->m_eRequestType = mode;
        b->m_uiIndexArrayCount = 1;
        b->m_uiMinimumIndex = 2;
        b->m_uiMaximumIndex = 2;
        b->m_pusIndexData = mode ? nullptr : lengths;
        expectedBytes = mode == 4 ? 12 : mode == 5 ? 8 : 6;
        const unsigned startLocks = locks, startPacked = packed;
        memset(storage, 0xaa, sizeof storage);
        queue(83, 0);
        queue(83, 1);
        P::Perform(renderer);
        assert(locks == startLocks+1 && unlocks == locks && packed == startPacked+1);
        assert(!memcmp(storage, xyz, 12) && !memcmp(storage+24, xyz, 12));
        assert(!memcmp(indices, order, sizeof order));
        assert(b->m_uiStartIndex == 3 && b->m_uiPrimitiveCount == expectedBytes);
        assert(calls == 1 && cleared == 1 && g->m_usDirtyFlags == 0x3123);
        assert(!map.GetFirstPos() && !outer->RecursionCount && !inner->RecursionCount);
    }
    lockStart = 8;
    using Map = P::Map;
    map.~Map();
    DeleteCriticalSection(inner);
    DeleteCriticalSection(outer);
}
