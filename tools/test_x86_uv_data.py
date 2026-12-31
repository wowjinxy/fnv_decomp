"""Win32 NiUVData against the native float tracks, binary stream and allocator."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_uv_data import ANIM, UV_DATA


def run():
    sdm = source(ANIM + 'nianimationsdm.cpp')
    assert 'NiStream::RegisterObjectLoader(s_sz60, NiUVData_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader(s_sz60);' in sdm
    data = source(UV_DATA)
    assert 'DAT_01097f84' not in data and 'g_011f3f10' not in data
    header = source('include/NiUVData.h')
    native = ROOT / 'tools/x64'
    tracks = (native / 'fnv_native_animation_tracks.inl').read_text()
    binary = (native / 'fnv_native_binary_stream.inl').read_text()
    transfers = (native / 'fnv_native_stream_bytes.h').read_text()
    check('uv_data', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>
#include <vector>
#include "fnv_native_allocator.h"
#include "fnv_animation_keys.h"
#include "fnv_native_nirtti.inl"
#include "NiMemObject.h"
#include "NiBinaryStream.h"
''', binary[binary.index('NiBinaryStream::NiBinaryStream()'):binary.index('void NiBinaryStream::Seek(int offset')],
        method(binary, 'unsigned NiBinaryStream::BinaryRead(void* data, unsigned bytes, unsigned*'),
        method(binary, 'unsigned NiBinaryStream::BinaryWrite(const void* data, unsigned bytes, unsigned*'), r'''
struct Buffer : NiBinaryStream {
    std::vector<unsigned char> bytes;
    Buffer() {
        m_pfnRead=[](NiBinaryStream* io, void* dst, unsigned n, unsigned* sizes, unsigned count) {
            auto& src=static_cast<Buffer*>(io)->bytes;
            assert(count==1 && *sizes==4 && io->GetPosition()+n<=src.size());
            memcpy(dst,src.data()+io->GetPosition(),n);
            return n;
        };
        m_pfnWrite=[](NiBinaryStream* io, const void* src, unsigned n, unsigned* sizes, unsigned count) {
            auto* dst=static_cast<Buffer*>(io);
            assert(count==1 && *sizes==4 && io->GetPosition()==dst->bytes.size());
            auto* p=static_cast<const unsigned char*>(src);
            dst->bytes.insert(dst->bytes.end(),p,p+n);
            return n;
        };
    }
    template<class T> void push(T value) {
        static_assert(sizeof(T)==4);
        auto* src=reinterpret_cast<const unsigned char*>(&value);
        bytes.insert(bytes.end(),src,src+4);
    }
};
struct NiStream {
    Buffer in, out;
    NiBinaryStream *m_pkIstr=&in, *m_pkOstr=&out;
    unsigned loads=0, saves=0;
};
namespace FnvNif {
unsigned RemainingBlockBytes(const NiStream& s) {
    return static_cast<unsigned>(s.in.bytes.size())-s.in.GetPosition();
}
}
''', transfers[transfers.index('namespace FnvStartup'):],
        tracks[tracks.index('namespace FnvKeys {'):tracks.index('void VerifyTrack(')], '} }', r'''
struct NiViewerStringsArray { std::vector<const char*> labels; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
const char* NiGetViewerString_00a7d510(const char* s, unsigned) { return s; }
void AppendViewerString(NiViewerStringsArray& a,const char* label) { a.labels.push_back(label); }
struct NiObject : NiMemObject {
    unsigned refs=0;
    static const NiRTTI ms_RTTI;
    virtual ~NiObject()=default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream& s) { assert(!s.in.GetPosition()); ++s.loads; }
    virtual void SaveBinary(NiStream& s) { assert(!s.out.GetPosition()); ++s.saves; }
    virtual bool IsEqual(NiObject* o) const { return o && o->GetRTTI()==GetRTTI(); }
    virtual void GetViewerStrings(NiViewerStringsArray* a) { AppendViewerString(*a,"NiObject"); }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
''', header[header.index('enum NiUVKeyType'):], data[data.index('static_assert(sizeof(NiUVData)'):], r'''

using namespace FnvKeys;
static std::vector<void*> freed;
void TrackRelease(void* ptr) {
    assert(ptr);
    freed.push_back(ptr);
    ReleaseFloat(ptr);
}

int main() {
    RegisterFloat<Linear>(LINKEY);
    RegisterFloat<Bezier>(BEZKEY);
    RegisterFloat<TCB>(TCBKEY);
    RegisterFloat<Linear,true>(STEPKEY);
    for (auto m : {LINKEY, BEZKEY, TCBKEY, STEPKEY}) {
        registry.registered[m]=true;
        Set(m,Delete,TrackRelease);
    }
    NiObject* obj=NiUVData_CreateObject();
    assert(obj && obj->GetRTTI()==&NiUVData::ms_RTTI);
    auto* uv=static_cast<NiUVData*>(obj);
    NiObject unrelated;
    assert(!obj->IsEqual(nullptr) && !obj->IsEqual(&unrelated));
    assert(!uv->m_fLastUOffset && !uv->m_fLastVOffset);
    assert(uv->m_fLastUTiling==1.f && uv->m_fLastVTiling==1.f);
    assert(!uv->m_pkUOffsetKeys && !uv->m_pkVOffsetKeys && !uv->m_pkUTilingKeys && !uv->m_pkVTilingKeys);
    NiStream stream;
    auto& in=stream.in;
    in.push(1u); in.push(LINKEY); in.push(0.f); in.push(0.25f);
    in.push(1u); in.push(BEZKEY);
    for (float x : {0.f,0.5f,1.f,2.f}) in.push(x);
    in.push(2u); in.push(TCBKEY);
    for (float x : {0.f,1.f,0.f,0.f,0.f,2.f,3.f,0.f,0.f,0.f}) in.push(x);
    in.push(1u); in.push(STEPKEY); in.push(0.f); in.push(4.f);
    obj->LoadBinary(stream);
    assert(in.GetPosition()==in.bytes.size() && stream.loads==1 && in.bytes.size()==104);
    assert(uv->m_ucUOffsetSize==8 && uv->m_ucVOffsetSize==16);
    assert(uv->m_ucUTilingSize==28 && uv->m_ucVTilingSize==8);
    auto* tcb=reinterpret_cast<TCB*>(uv->m_pkUTilingKeys);
    assert(uv->m_uiNumUTilingKeys==2 && tcb[1].in==2.f && tcb[0].out==2.f);
    obj->SaveBinary(stream);
    assert(stream.saves==1 && stream.out.bytes==in.bytes);
    NiViewerStringsArray a;
    obj->GetViewerStrings(&a);
    const char* labels[]={"NiObject","NiUVData","m_uiNumUOffsetKeys","m_uiNumUTilingKeys",
                          "m_uiNumVOffsetKeys","m_uiNumVTilingKeys"};
    assert(a.labels.size()==6);
    for (int i=0; i<6; ++i) assert(!strcmp(a.labels[i],labels[i]));

    {
        NiUVData other;
        NiStream again;
        again.in.bytes=in.bytes;
        other.LoadBinary(again);
        other.m_fLastVTiling=9.f;
        tcb[1].in=-1.f;
        assert(obj->IsEqual(&other));
        tcb[1].value+=1.f;
        assert(!obj->IsEqual(&other));
        tcb[1].value-=1.f;
        other.m_eVTilingType=LINKEY;
        assert(!obj->IsEqual(&other));
        other.m_eVTilingType=STEPKEY;
        assert(freed.empty());
    }
    assert(freed.size()==4);
    freed.clear();
    void* u=uv->m_pkUOffsetKeys;
    void* v=uv->m_pkVOffsetKeys;
    void* tu=uv->m_pkUTilingKeys;
    void* tv=uv->m_pkVTilingKeys;
    NiStream replace;
    for (unsigned x : {0u,1u,1u,0u,0u,0u,0u}) replace.in.push(x);
    obj->LoadBinary(replace);
    assert(freed.size()==1 && freed[0]==v && uv->m_eVOffsetType==LINKEY);
    v=uv->m_pkVOffsetKeys;
    assert(uv->m_pkUOffsetKeys==u && uv->m_pkUTilingKeys==tu && uv->m_pkVTilingKeys==tv);
    uv->ReplaceUOffsetKeys(nullptr,1,LINKEY);
    assert(!uv->m_pkUOffsetKeys && !uv->m_uiNumUOffsetKeys && !uv->m_eUOffsetType && !uv->m_ucUOffsetSize);
    delete obj;
    assert(freed.size()==5 && freed[1]==u && freed[2]==v && freed[3]==tu && freed[4]==tv);
}
''']), native_allocator=True)


if __name__ == '__main__':
    run()
