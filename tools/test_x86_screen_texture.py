"""Win32 native screen texture NIF records, clone ownership and renderer teardown."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_screen_texture import TEXTURE, SDM


def run():
    texture = source(TEXTURE)
    sdm = source(SDM)
    assert 'NiStream::RegisterObjectLoader("NiScreenTexture", NiScreenTexture_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader("NiScreenTexture");' in sdm
    header = source('include/NiScreenTexture.h')
    io = (ROOT / 'tools/x64/fnv_native_stream_bytes.h').read_text()
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
#include <vector>
struct Buffer {
    unsigned m_uiAbsoluteCurrentPos = 0;
    std::vector<unsigned char> bytes;
    static unsigned read(Buffer* b, void* p, unsigned n, unsigned* size, unsigned parts) {
        assert(parts == 1 && *size == n);
        if (b->m_uiAbsoluteCurrentPos + n > b->bytes.size()) return 0;
        memcpy(p, b->bytes.data() + b->m_uiAbsoluteCurrentPos, n);
        return n;
    }
    static unsigned write(Buffer* b, const void* p, unsigned n, unsigned* size, unsigned parts) {
        assert(parts == 1 && *size == n);
        auto* ptr = static_cast<const unsigned char*>(p);
        b->bytes.insert(b->bytes.end(), ptr, ptr + n);
        return n;
    }
    decltype(&read) m_pfnRead = read;
    decltype(&write) m_pfnWrite = write;
    template<class T> void put(T value) {
        auto* p = reinterpret_cast<unsigned char*>(&value);
        bytes.insert(bytes.end(), p, p + sizeof(T));
    }
};
struct NiObject;
struct NiScreenTexture;
struct NiStream {
    Buffer *m_pkIstr, *m_pkOstr;
    NiObject* property;
    unsigned links = 0;
    void ReadLinkID() {
        unsigned n = 4, id;
        assert(m_pkIstr->read(m_pkIstr, &id, 4, &n, 1) && id == 42);
        m_pkIstr->m_uiAbsoluteCurrentPos += 4;
        ++links;
    }
    void SaveLinkID(const NiObject* p) { assert(p == property); m_pkOstr->put(42u); }
    NiObject* GetLoadedObject() { assert(links-- == 1); return property; }
};
struct CloningProcess {};
struct NiRTTI {
    const char* name;
    const NiRTTI* parent;
    NiRTTI(const char* n, const NiRTTI* p) : name(n), parent(p) {}
};
int live, destroyed, purges, copied, loaded, saved, registered;
struct NiRefObject {
    unsigned m_uiRefCount = 0;
    virtual ~NiRefObject() {}
    void DeleteThis() { assert(!m_uiRefCount); ++destroyed; delete this; }
};
struct NiObject : NiRefObject {
    static const NiRTTI ms_RTTI;
    virtual void LoadBinary(NiStream&) { ++loaded; }
    virtual void LinkObject(NiStream&) {}
    virtual bool RegisterStreamables(NiStream&) { return true; }
    virtual void SaveBinary(NiStream&) { ++saved; }
    virtual bool IsEqual(NiObject* other) const { return other != nullptr; }
    void CopyMemberData(NiObject* dest, CloningProcess&) { assert(dest != this); ++copied; }
};
const NiRTTI NiObject::ms_RTTI("NiObject", nullptr);
struct NiTexturingProperty : NiObject {
    bool RegisterStreamables(NiStream&) override { ++registered; return false; }
    bool IsEqual(NiObject* other) const override { return this == other; }
};
struct NiRenderer {
    static NiRenderer* ms_pRenderer;
    void PurgeScreenTexture(NiScreenTexture*);
};
NiRenderer* NiRenderer::ms_pRenderer;
long FnvWin32InterlockedIncrement(volatile long* p) { return ++*p; }
long FnvWin32InterlockedDecrement(volatile long* p) { assert(*p); return --*p; }
void* _NiMalloc_00aa1070(unsigned n) { assert(n && n % 28 == 0); ++live; return malloc(n); }
void _NiFree_00aa10f0(void* p) { if (p) { --live; free(p); } }
'''
    code += '\n'.join([io[io.index('namespace FnvStartup'):], header[header.index('class RendererDataRecord;'):],
                       texture[texture.index('static const NiRTTI screenTextureRTTI'):]])
    check('screen_texture', code + r'''
void NiRenderer::PurgeScreenTexture(NiScreenTexture* t)
{
    assert(t->m_spTexProp && t->m_spTexProp->m_uiRefCount && t->m_kScreenRects && live > 0);
    ++purges;
}
int main()
{
    Buffer input, output;
    input.put(3u);
    for (int i = 0; i < 3; ++i) {
        input.put(short(-8 - i)); input.put(short(22 + i));
        for (int j = 0; j < 4; ++j) input.put((unsigned short)(0x8000 + i + 10*j));
        for (int j = 0; j < 4; ++j) input.put(float(i + j + 0.25));
    }
    input.put(42u);
    auto* property = new NiTexturingProperty;
    NiStream s{&input, &output, property};
    auto* t = static_cast<NiScreenTexture*>(NiScreenTexture_CreateObject());
    assert(t->GetRTTI()->parent == &NiObject::ms_RTTI && !t->m_kScreenRects);
    assert(!t->m_spTexProp && !t->m_pkBuffData && !t->m_usDirtyFlags);
    t->LoadBinary(s);
    assert(live == 1 && loaded == 1 && t->m_rectCount == 3 && t->m_rectCapacity == 4);
    assert(t->m_kScreenRects[1].top == -9 && t->m_kScreenRects[1].texLeft == 0x801f);
    assert(t->m_kScreenRects[2].a == 5.25f && s.links == 1 && !property->m_uiRefCount);
    t->LinkObject(s);
    assert(!s.links && property->m_uiRefCount == 1);
    assert(t->RegisterStreamables(s) && registered == 1);
    t->SaveBinary(s);
    assert(saved == 1 && output.bytes == input.bytes);
    assert(output.m_uiAbsoluteCurrentPos == 88 && input.m_uiAbsoluteCurrentPos == 92);
    t->m_usDirtyFlags = 0xABCD;
    t->m_pkBuffData = t;
    CloningProcess context;
    auto* twin = static_cast<NiScreenTexture*>(t->MakeClone(context));
    assert(live == 2 && copied == 1 && twin->m_usDirtyFlags == 0xABCD && !twin->m_pkBuffData);
    assert(property->m_uiRefCount == 2 && twin->m_kScreenRects != t->m_kScreenRects);
    assert(t->IsEqual(twin) && !t->IsEqual(nullptr));
    auto& r = twin->m_kScreenRects[0];
    r.r = 9;
    r.top++; r.left++; r.width++; r.height++; r.texTop++;
    assert(t->IsEqual(twin));
    r.texLeft++;
    assert(!t->IsEqual(twin));
    r.r = t->m_kScreenRects[0].r;
    assert(t->IsEqual(twin));
    NiRenderer renderer;
    NiRenderer::ms_pRenderer = &renderer;
    delete twin;
    assert(property->m_uiRefCount == 1 && live == 1 && !destroyed);
    delete t;
    assert(purges == 2 && !live && destroyed == 1);
    NiRenderer::ms_pRenderer = nullptr;
    input.bytes.resize(87);
    input.m_uiAbsoluteCurrentPos = 0;
    {
        NiScreenTexture partial;
        try { partial.LoadBinary(s); assert(false); }
        catch (const std::runtime_error&) { assert(!s.links && partial.m_rectCount == 2); }
    }
    assert(!live);
}
''')


if __name__ == '__main__':
    run()
