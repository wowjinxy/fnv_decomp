"""Exercise generated camera bytes and native NiStream link queues, without a renderer."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_camera_stream import CAMERA, SCREEN, SDM


def run():
    camera, screen, sdm = map(source, (CAMERA, SCREEN, SDM))
    assert 'NiStream::RegisterObjectLoader("NiCamera", NiCamera_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader("NiCamera");' in sdm
    assert 'return new NiCamera();' in method(camera, 'NiObject* __cdecl NiCamera_CreateObject(')
    assert 'NiCamera::LinkObject(stream);' in method(screen, 'void NiScreenSpaceCamera::LinkObject(')
    assert 'NiStream::RegisterObjectLoader("NiScreenSpaceCamera", NiScreenSpaceCamera_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader("NiScreenSpaceCamera");' in sdm
    native = ROOT / 'tools/x64'
    stream = (native / 'fnv_native_nistream_load.cpp').read_text()
    io = (native / 'fnv_native_stream_bytes.h').read_text()
    atomics = (native / 'fnv_x64.h').read_text()
    code = r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <intrin.h>
#include <stdexcept>
#include <vector>
#include "NiFrustum.h"
#include "NiRect.h"
struct Input {
    std::vector<unsigned char> bytes;
    unsigned m_uiAbsoluteCurrentPos = 0;
    template<class T> void put(T v) {
        auto* p = reinterpret_cast<unsigned char*>(&v);
        bytes.insert(bytes.end(), p, p + sizeof(v));
    }
    static unsigned read(Input* self, void* dst, unsigned n, unsigned* size, unsigned count) {
        assert(count == 1 && *size == n);
        if (self->m_uiAbsoluteCurrentPos + n > self->bytes.size()) return 0;
        memcpy(dst, self->bytes.data() + self->m_uiAbsoluteCurrentPos, n);
        return n;
    }
    decltype(&read) m_pfnRead = read;
};
struct NiObject {
    unsigned m_uiRefCount = 1;
    void DeleteThis() { abort(); }
};
struct Links {
    unsigned* m_pBase = nullptr;
    unsigned m_uiUsed = 0, m_uiAlloced = 0;
    ~Links() { free(m_pBase); }
};
namespace FnvMemory { void* Reallocate(void* p, unsigned n) { return realloc(p,n); } }
struct NiStream {
    unsigned m_uiNifFileVersion;
    Input* m_pkIstr;
    unsigned GetFileVersion() const { return m_uiNifFileVersion; }
    Links m_kLinkIDs, m_kLinkIDBlocks;
    unsigned m_uiLinkIndex = 0, m_uiLinkBlockIndex = 0;
    struct Entry { NiObject* m_pObject; };
    struct { Entry m_pBase[2]; unsigned m_uiSize = 2; } m_kObjects{};
    void ReadLinkID();
    void ReadLinkArray();
    void SetLinkIDCount(unsigned);
    unsigned GetLinkID();
    NiObject* GetLoadedObject();
    NiObject* GetLoadedObject(unsigned);
    NiObject* DeserializeObject();
};
struct NiAVObject {
    int stage = 0;
    virtual void LoadBinary(NiStream&) { assert(stage++ == 0); }
    virtual void LinkObject(NiStream&) { assert(stage++ == 1); }
};
struct NiCamera : NiAVObject {
    NiFrustum m_kViewFrustum{};
    NiRect<float> m_kPort{};
    float m_fLODAdjust = 0;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
};
struct NiScreenSpaceCamera : NiCamera { void LoadBinary(NiStream&) override; };
'''
    code += '\n'.join([
        atomics[atomics.index('inline long __stdcall FnvWin32InterlockedIncrement'):atomics.index('inline long __stdcall FnvWin32InterlockedCompareExchange')],
        'namespace FnvStartup {', method(io, 'inline void ReadStreamBytes('),
        method(io, 'template <class T> void ReadStreamValue('), '}',
        stream[stream.index('constexpr unsigned kMaxObjects'):stream.index('using Links =')],
        method(stream, 'void AppendLink('), method(stream, 'unsigned ReadUnsigned('),
        stream[stream.index('NiObject* NiStream::GetLoadedObject(unsigned id)'):stream.index('void NiStream::LoadTopLevelObjects()')],
        method(camera, 'void NiCamera::LoadBinary('), method(camera, 'void NiCamera::LinkObject('),
        method(screen, 'void NiScreenSpaceCamera::LoadBinary('),
    ])
    code += r'''
int main() {
    for (unsigned v : {0x04010003,0x04010004,0x0a000101,0x0a000102,0x0a000104,
                       0x0a000105,0x0a000106,0x0a000107,0x0a00010e,0x0a00010f,0x14020007}) {
        Input bytes;
        NiStream s{v,&bytes};
        NiObject scene, child;
        s.m_kObjects.m_pBase[0].m_pObject = &scene;
        s.m_kObjects.m_pBase[1].m_pObject = &child;
        AppendLink(s.m_kLinkIDs, 1);
        s.SetLinkIDCount(1);
        if (v >= 0x0a000102) bytes.put<unsigned short>(0xabcd);
        for (int i=0; i<6; ++i) bytes.put<float>(i+.25f);
        if (v >= 0x0a000105) bytes.put<unsigned char>(2);
        for (int i=6; i<11; ++i) bytes.put<float>(i+.25f);
        bytes.put<unsigned>(0);
        unsigned blocks = v < 0x04010004 ? 1 : (v >= 0x0a000107 && v <= 0x0a00010e ? 3 : 2);
        for (unsigned j=0;j<blocks;j++) {
            bytes.put<unsigned>(2);
            bytes.put<unsigned>(1);
            bytes.put<unsigned>(~0u);
        }
        bytes.put<unsigned>(0x12345678);
        NiScreenSpaceCamera c;
        NiAVObject& base = c;
        base.LoadBinary(s);
        assert(bytes.m_uiAbsoluteCurrentPos + 4 == bytes.bytes.size());
        assert(c.m_kViewFrustum.left == .25f && c.m_kViewFrustum.right == 1.25f);
        assert(c.m_kViewFrustum.top == 2.25f && c.m_kViewFrustum.bottom == 3.25f);
        assert(c.m_kViewFrustum.nearPlane == 4.25f && c.m_kViewFrustum.farPlane == 5.25f);
        assert(c.m_kViewFrustum.ortho == (v >= 0x0a000105));
        assert(c.m_kPort.m_fMinimumU == 6.25f && c.m_kPort.m_fMaximumU == 7.25f);
        assert(c.m_kPort.m_fMinimumV == 8.25f && c.m_kPort.m_fMaximumV == 9.25f);
        assert(c.m_fLODAdjust == 10.25f && s.GetLinkID() == 1 && s.GetLoadedObject() == &child);
        base.LinkObject(s);
        assert(c.stage == 2 && scene.m_uiRefCount == 1 && child.m_uiRefCount == 1);
        assert(s.m_uiLinkIndex == 2+2*blocks && s.m_uiLinkBlockIndex == 1+blocks);
        assert(s.m_uiLinkIndex == s.m_kLinkIDs.m_uiUsed && s.m_uiLinkBlockIndex == s.m_kLinkIDBlocks.m_uiUsed);
        assert(ReadUnsigned(s) == 0x12345678);
        bytes.m_uiAbsoluteCurrentPos = 0;
        bytes.bytes.resize(bytes.bytes.size()-5);
        NiCamera truncated;
        try { truncated.LoadBinary(s); assert(false); } catch (const std::runtime_error&) {}
    }
}
'''
    check('camera_stream', code)


if __name__ == '__main__':
    run()
