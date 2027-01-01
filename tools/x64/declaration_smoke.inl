// Exercise real declarations/packers with a recording D3D9 device. The renderer
// and incoming geometry are packets, not a second live client.
template<class T> struct Packet {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(bytes); }
};
using Decl = NiDX9ShaderDeclaration;
static NiDX9VertexBufferManager* manager;
NiDX9VertexBufferManager* NiDX9Renderer::GetVertexBufferManager() const { return manager; }
unsigned NiDX9Renderer::GetMaxStreams() const { return 2; }
bool NiDX9Renderer::UsesSoftwareVertexProcessing() const { return true; }

static void *devSlots[105], *declSlots[3], *vbSlots[14], *geoSlots[37], *groupSlots[8];
struct Handle { void** methods; unsigned refs; };
static Handle device{devSlots}, decl{declSlots}, vb{vbSlots};
static unsigned created, locks, unlocks, size, lastFlags, currentFVF;
static bool reject, rejectUpload;
static D3DVERTEXELEMENT9 elements[20];
static unsigned char storage[128];
static unsigned lockStart = 8;
static ULONG __stdcall retain(Handle* h) { return ++h->refs; }
static ULONG __stdcall drop(Handle* h) { assert(h->refs); return --h->refs; }
static HRESULT __stdcall createDecl(Handle* h, const D3DVERTEXELEMENT9* p, IDirect3DVertexDeclaration9** out)
{
    assert(h == &device);
    ++created;
    size = 0;
    do { assert(size < 20); elements[size++] = *p; } while ((p++)->Stream != 0xff);
    if (reject) return E_FAIL;
    ++decl.refs;
    *out = reinterpret_cast<IDirect3DVertexDeclaration9*>(&decl);
    return S_OK;
}

static HRESULT __stdcall describe(Handle* h, D3DVERTEXBUFFER_DESC* d)
{
    assert(h == &vb);
    d->Format = D3DFMT_VERTEXDATA;
    d->FVF = currentFVF;
    d->Size = sizeof(storage);
    return S_OK;
}
static HRESULT __stdcall lockVB(Handle* h, unsigned offset, unsigned bytes, void** out, unsigned flags)
{
    assert(h == &vb && offset == lockStart && bytes == 48);
    ++locks;
    lastFlags = flags;
    *out = storage + offset;
    return S_OK;
}
static HRESULT __stdcall unlockVB(Handle* h)
{
    assert(h == &vb);
    ++unlocks;
    return rejectUpload ? E_FAIL : S_OK;
}
static unsigned short __fastcall countVertices(NiGeometryData* geo) { return geo->m_usVertices; }
static unsigned releases, allocations;
static NiVBChip replacement{};
static void __fastcall releaseChip(void*, int, NiGeometryBufferData* data, unsigned index)
{
    assert(index == 0 && data->m_ppkVertexBuffers[0]);
    data->m_ppkVertexBuffers[0] = nullptr;
    ++releases;
}
static NiVBChip* __fastcall createChip(void*, int, NiGeometryBufferData* data, unsigned index)
{
    assert(index == 0 && !data->m_ppkVertexBuffers[0] && releases == allocations + 1);
    ++allocations;
    return &replacement;
}

static unsigned deforms;
static char* channels;
void FnvDeformVertices(const NiSkinInstance* instance, const NiPoint3*, const NiPoint3*, unsigned count,
                       NiPoint3* pos, NiPoint3* normal, NiPoint3* tan, NiPoint3* bin, unsigned stride)
{
    assert(instance && count == 2 && stride == 48);
    assert(reinterpret_cast<char*>(pos) == channels && normal == pos + 1);
    // E76989/E76975: semantic 13 is argument 7, semantic 14 argument 6.
    assert(bin == pos + 2 && tan == pos + 3);
    ++deforms;
}

static void checkInputs(NiDX9Renderer* renderer)
{
    auto* d = Decl::Create(renderer, 15, 2);
    assert(d && d->GetRTTI() == &NiShaderDeclaration::ms_RTTI && d->m_uiRefCount == 0);
    assert(!d->GetSoftwareVertexProcessing() && !d->m_bModified);
    auto& stream = d->m_pkStreamEntries[1];
    assert(!stream.active && !stream.reserved && stream.entries && !stream.stride);
    unsigned usage[] = {0,1,2,3,10,5,5,5,5,5,5,5,5,6,7};
    for (unsigned i = 0; i < 15; ++i) {
        auto& e = stream.entries[i];
        assert(!e.Active() && !e.offset && !e.reserved && e.input == Decl::SHADERPARAM_INVALID);
        assert(e.type == Decl::SPTYPE_NONE && !e.tessellator && !e.usage && !e.usageIndex);
        assert(d->SetEntry(i, 99, static_cast<Decl::ShaderParameter>(i), Decl::SPTYPE_FLOAT3, 1));
        assert(e.reserved == 0 && e.input == i && e.usage == usage[i]);
        assert(e.usageIndex == (i >= 5 && i <= 12 ? i - 5 : 0));
    }
    assert(!d->SetEntry(0, 0, Decl::SHADERPARAM_DATA_ZERO, Decl::SPTYPE_FLOAT3, 1));
    assert(!d->SetEntry(0, 0, Decl::SHADERPARAM_INVALID, Decl::SPTYPE_FLOAT3, 1));
    assert(d->GetVertexStride(2) == 0 && !created);
    assert(d->GetVertexStride(1) == 180 && created == 1 && size == 16 && decl.refs == 1);
    for (unsigned i = 0; i < 15; ++i)
        assert(elements[i].Stream == 1 && elements[i].Offset == 12*i && elements[i].Usage == usage[i]);
    assert(d->GetVertexStride(1) == 180 && created == 1);
    assert(d->ClearAllEntries(1) && decl.refs == 0 && !d->GetD3DDeclaration());
    delete d;
}

static void checkUpload(NiDX9Renderer* renderer)
{
    auto* d = Decl::Create(renderer, 4, 1);
    assert(d && d->SetEntry(0, 0, Decl::SHADERPARAM_NI_POSITION, Decl::SPTYPE_FLOAT3, 0));
    reject = true;
    assert(d->GetVertexStride(0) == 12 && created == 2 && d->m_bModified && !decl.refs);
    reject = false;
    assert(d->GetVertexStride(0) == 12 && created == 3 && !d->m_bModified && decl.refs == 1);
    assert(size == 2 && elements[0].Usage == D3DDECLUSAGE_POSITION && elements[0].Type == D3DDECLTYPE_FLOAT3);
    assert(elements[1].Stream == 0xff && elements[1].Type == D3DDECLTYPE_UNUSED);
    assert(d->SetEntry(0, 0, Decl::SHADERPARAM_NI_POSITION, Decl::SPTYPE_FLOAT3, 0));
    assert(!d->m_bModified && d->SetFloatValues(0, 0, nullptr));
    d->SetSoftwareVertexProcessing(true);

    Packet<NiGeometryData> gp;
    Packet<NiGeometryBufferData> bp;
    Packet<NiGeometryGroup> owner;
    auto* g = gp.get();
    auto* b = bp.get();
    *reinterpret_cast<void***>(g) = geoSlots;
    b->m_pkOwnerGroup = owner.get();
    *reinterpret_cast<void***>(b->m_pkOwnerGroup) = groupSlots;
    g->m_pkBuffData = b;
    float positions[] = {1, 2, 3, 4, 5, 6};
    float normals[] = {-1, -2, -3, -4, -5, -6};
    g->m_pkVertex = reinterpret_cast<NiPoint3*>(positions);
    g->m_pkNormal = reinterpret_cast<NiPoint3*>(normals);
    unsigned stride = 0;
    b->m_uiRegisterStreamCount = 1;
    b->m_puiVertexStrides = &stride;
    b->m_uiGroupIndex = 19;
    replacement.m_pkVB = reinterpret_cast<IDirect3DVertexBuffer9*>(&vb);
    replacement.m_uiOffset = 8;
    replacement.m_uiSize = 48;
    NiVBChip* current = &replacement;
    b->m_ppkVertexBuffers = &current;
    auto pack = [&](unsigned mask, NiVBChip* chip, char* out = nullptr) {
        return d->CreateVertexBufferChip(g, nullptr, nullptr, mask, chip, 0, out, false, 0);
    };
    assert(pack(1, current) == current && b->m_uiGroupIndex == 19 && !locks);
    g->m_usVertices = 2;
    float direct[24]{};
    assert(pack(1, current, reinterpret_cast<char*>(direct)) == current);
    assert(stride == 12 && !memcmp(direct, positions, 24) && direct[6] == 0 && !locks);
    assert(b->m_bIsInitialized && !b->m_uiGroupIndex && decl.refs == 2);
    assert(d->SetEntry(1, 0, Decl::SHADERPARAM_NI_NORMAL, Decl::SPTYPE_FLOAT3, 0));
    memset(storage, 0xaa, sizeof(storage));
    assert(pack(1, current) == current && locks == 1 && unlocks == 1 && !lastFlags);
    assert(stride == 24 && !memcmp(storage + 8, positions, 12) && !memcmp(storage + 32, positions + 3, 12));
    for (unsigned i = 0; i < 12; ++i)
        assert(storage[20+i] == 0xaa && storage[44+i] == 0xaa);
    assert(!allocations && !releases);
    replacement.m_uiLockFlags = D3DLOCK_DISCARD;
    assert(pack(0, nullptr) == current && allocations == 1 && releases == 1 && lastFlags == D3DLOCK_DISCARD);
    assert(!memcmp(storage + 20, normals, 12) && !memcmp(storage + 44, normals + 3, 12));
    assert(storage[7] == 0xaa && storage[56] == 0xaa);

    rejectUpload = true;
    assert(!pack(3, current) && locks == 3 && unlocks == 3);
    rejectUpload = false;
    assert(d->SetEntry(2, 0, Decl::SHADERPARAM_NI_TANGENT, Decl::SPTYPE_FLOAT3, 0));
    assert(d->SetEntry(3, 0, Decl::SHADERPARAM_NI_BINORMAL, Decl::SPTYPE_FLOAT3, 0));
    channels = reinterpret_cast<char*>(direct);
    assert(d->CreateVertexBufferChip(g, reinterpret_cast<NiSkinInstance*>(g), nullptr, 3,
                                     current, 0, channels, false, 0) == current);
    assert(deforms == 1 && stride == 48 && locks == 3);
    SetVertexDeclaration(b, 0, nullptr);
    delete d;
    assert(!decl.refs);
}

#ifdef FNV_TEST_FIXED_VERTEX
#include "vertex_upload_smoke.inl"
#include "precache_upload_smoke.inl"
#endif

int main()
{
    devSlots[1] = declSlots[1] = reinterpret_cast<void*>(&retain);
    devSlots[2] = declSlots[2] = reinterpret_cast<void*>(&drop);
    devSlots[86] = reinterpret_cast<void*>(&createDecl);
    vbSlots[11] = reinterpret_cast<void*>(&lockVB);
    vbSlots[12] = reinterpret_cast<void*>(&unlockVB);
    vbSlots[13] = reinterpret_cast<void*>(&describe);
    geoSlots[36] = reinterpret_cast<void*>(&countVertices);
    groupSlots[6] = reinterpret_cast<void*>(&createChip);
    groupSlots[7] = reinterpret_cast<void*>(&releaseChip);
    Packet<NiDX9Renderer> rp;
    auto* renderer = rp.get();
    assert(!Decl::Create(renderer, 1, 1));
    renderer->pD3DDevice = reinterpret_cast<IDirect3DDevice9*>(&device);
    assert(!Decl::Create(renderer, 1, 3));
    NiD3DShaderDeclaration__SDMInit();
    {
        NiDX9VertexBufferManager buffers(*renderer->pD3DDevice);
        manager = &buffers;
        checkInputs(renderer);
        checkUpload(renderer);
#ifdef FNV_TEST_FIXED_VERTEX
        checkFixedUpload();
        checkPrecache(renderer);
#endif
        assert(device.refs == 1);
    }
    DestroyBucketTable();
    assert(!device.refs && !decl.refs && !NiRefObject::ms_lObjectCount);
}
