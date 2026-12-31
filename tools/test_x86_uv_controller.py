"""Win32 UV controller: production methods and smart pointer with recording peers."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_uv_controller import UV


def run():
    unit = source(UV)
    assert 'DAT_01098064' not in unit and 'UVControllerConstruction' not in unit
    bodies = [method(unit, signature) for signature in (
        'NiUVController::NiUVController()', 'NiUVController::~NiUVController()',
        'NiObject* __cdecl NiUVController_CreateObject()', 'void NiUVController::LoadBinary(',
        'void NiUVController::LinkObject(', 'bool NiUVController::RegisterStreamables(',
        'void NiUVController::SaveBinary(', 'bool NiUVController::IsEqual(',
        'void NiUVController::GetViewerStrings(', 'NiObject* NiUVController::MakeClone(',
        'void NiUVController::Update(', 'void NiUVController::SetTarget(',
        'void __thiscall NiUVController::AssignRefObj(',
        'void __thiscall NiUVController::ResetKeyTimeExtrema()')]
    check('uv_controller', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#include <new>
#include <cstring>
#define FNV_X86_POINTER_DEFAULT
#define FNV_X86_POINTER_DTOR
#define FNV_X86_POINTER_ASSIGN
#include "NiPointer.h"
struct NiObject {};
struct NiObjectNET {};
struct CloningProcess { int copies = 0; };
struct NiUpdateData { float fTime; };
struct NiViewerStringsArray { int strings = 0; };
struct NiMemObject { static void* operator new(size_t n) { return ::operator new(n); } };
struct NiStream {
    NiObject* link = nullptr;
    unsigned short field = 0;
    int step = 0;
    void ReadLinkID() { assert(step++ == 2); }
    NiObject* GetLoadedObject() { assert(step++ == 1); return link; }
    void SaveLinkID(const NiObject* p) { assert(step++ == 2 && p == link); }
};
namespace FnvStartup {
void ReadStreamValue(NiStream& s, unsigned short& t) { assert(s.step++ == 1); t=s.field; }
void WriteStreamValue(NiStream& s, unsigned short t) { assert(s.step++ == 1); s.field=t; }
}
static int releases, retains, equalCalls, registrations;
struct NiUVData : NiObject {
    unsigned refs=0;
    void IncRefCount() { ++refs; ++retains; }
    void DecRefCount() { assert(refs); --refs; ++releases; }
    bool RegisterStreamables(NiStream& s) { assert(s.step++==1); ++registrations; return false; }
    bool IsEqual(NiUVData* p) { ++equalCalls; return p->tag==tag; }
    int tag=1, m_fLastUOffset=9, m_fLastVOffset=8, m_fLastUTiling=7, m_fLastVTiling=6;
    float* m_pkUOffsetKeys=nullptr, *m_pkVOffsetKeys=nullptr, *m_pkUTilingKeys=nullptr, *m_pkVTilingKeys=nullptr;
    unsigned m_uiNumUOffsetKeys=2, m_uiNumVOffsetKeys=2, m_uiNumUTilingKeys=2, m_uiNumVTilingKeys=2;
    unsigned char m_ucUOffsetSize=8, m_ucVOffsetSize=8, m_ucUTilingSize=8, m_ucVTilingSize=8;
};
struct NiTimeController : NiObject {
    bool allow=true, skip=true;
    float m_fLoKeyTime=10, m_fHiKeyTime=11;
    NiObjectNET* target=nullptr;
    void LoadBinary(NiStream& s) { assert(s.step++==0); }
    void LinkObject(NiStream& s) { assert(s.step++==0); }
    void SaveBinary(NiStream& s) { assert(s.step++==0); }
    bool RegisterStreamables(NiStream& s) { assert(s.step++==0); return allow; }
    bool IsEqual(NiObject*) const { return allow; }
    bool DontDoUpdate(float t) { assert(t==2); return skip; }
    void SetTarget(NiObjectNET* p) { target = p; }
};
struct NiUVController : NiTimeController {
    NiUVController();
    ~NiUVController();
    unsigned m_uiLastUOffsetIdx, m_uiLastUTilingIdx, m_uiLastVOffsetIdx, m_uiLastVTilingIdx;
    unsigned short m_usTextureSet;
    NiPointer<NiUVData> m_spUVData;
    bool m_bChanged;
    struct Name { const char* m_pcName; };
    static inline Name ms_kRTTI{"NiUVController"};
    void LoadBinary(NiStream&);
    void LinkObject(NiStream&);
    bool RegisterStreamables(NiStream&);
    void SaveBinary(NiStream&);
    bool IsEqual(NiObject*) const;
    void GetViewerStrings(NiViewerStringsArray*);
    NiObject* MakeClone(CloningProcess&);
    void Update(NiUpdateData&);
    void SetTarget(NiObjectNET*);
    void AssignRefObj(NiUVData*);
    void ResetKeyTimeExtrema();
    bool keys(unsigned u,unsigned v,unsigned s,unsigned t) {
        return m_uiLastUOffsetIdx==u && m_uiLastVOffsetIdx==v && m_uiLastUTilingIdx==s && m_uiLastVTilingIdx==t;
    }
};
void GetTimeControllerViewerStrings(NiTimeController*,int,NiViewerStringsArray* v) { assert(v->strings++==0); }
const char* NiViewerStrings_NiGetViewerString_Title(const char* p) { return p; }
void AppendViewerString(NiViewerStringsArray& v,const char* p) { assert(v.strings++==1 && !strcmp(p,"NiUVController")); }
void CopyTimeControllerMembers(NiTimeController* a,int,NiTimeController* b,CloningProcess& c) {
    ++c.copies;
    b->m_fLoKeyTime=a->m_fLoKeyTime;
    b->m_fHiKeyTime=a->m_fHiKeyTime;
}
''', *bodies, r'''
int main() {
    NiUVData a,b;
    float u[]={-3,100,12,100},v[]={-4,100,9,100},s[]={0,100,17,100},t[]={-9,100,8,100};
    a.m_pkUOffsetKeys=u; a.m_pkVOffsetKeys=v; a.m_pkUTilingKeys=s; a.m_pkVTilingKeys=t;
    {
        NiUVController src, peer;
        NiStream stream;
        stream.field=0xfe82;
        src.LoadBinary(stream);
        assert(stream.step==3 && src.m_usTextureSet==0xfe82);
        stream.step=stream.field=0;
        src.SaveBinary(stream);
        assert(stream.step==3 && stream.field==0xfe82 && !stream.link);
        assert(!src.IsEqual(&peer));
        peer.m_usTextureSet=src.m_usTextureSet;
        assert(src.IsEqual(&peer));
        src.m_uiLastUOffsetIdx=1; src.m_uiLastVOffsetIdx=2;
        src.m_uiLastUTilingIdx=3; src.m_uiLastVTilingIdx=4;
        NiUpdateData update{2};
        src.Update(update); assert(!src.m_bChanged);
        src.skip=false; src.Update(update); assert(src.m_bChanged);
        src.skip=true; src.Update(update); assert(src.m_bChanged);
        CloningProcess process;
        auto* copy=static_cast<NiUVController*>(src.MakeClone(process));
        assert(copy->keys(1,2,3,4) && !copy->m_bChanged && copy->m_usTextureSet==0xfe82);
        assert(copy->m_fLoKeyTime==10 && copy->m_fHiKeyTime==11);
        delete copy;
        stream.link=&a;
        for (int i=0; i<2; ++i) {
            stream.step=0;
            src.LinkObject(stream);
            assert(stream.step==2 && src.keys(1,2,3,4) && src.m_fLoKeyTime==10);
        }
        assert(retains==1 && releases==0 && a.refs==1 && !src.IsEqual(&peer));
        stream.step=0;
        src.SaveBinary(stream); assert(stream.step==3);
        src.allow=false; stream.step=0;
        assert(!src.RegisterStreamables(stream) && !registrations);
        src.allow=true; stream.step=0;
        assert(src.RegisterStreamables(stream) && registrations==1 && stream.step==2);
        copy=static_cast<NiUVController*>(src.MakeClone(process));
        assert(process.copies==2 && !copy->m_bChanged && copy->keys(0,0,0,0));
        assert(copy->m_fLoKeyTime==-9 && copy->m_fHiKeyTime==17 && a.refs==2);
        assert(src.IsEqual(copy) && equalCalls==1);
        delete copy;
        assert(a.refs==1 && releases==1);
        src.AssignRefObj(&a);
        assert(retains==2 && releases==1 && src.keys(0,0,0,0));
        NiObjectNET target;
        src.SetTarget(&target);
        assert(src.target==&target && !a.m_fLastUOffset && !a.m_fLastVOffset);
        assert(a.m_fLastUTiling==0x3f800000 && a.m_fLastVTiling==0x3f800000);
        peer.AssignRefObj(&b);
        assert(src.IsEqual(&peer));
        ++b.tag;
        assert(!src.IsEqual(&peer));
        NiViewerStringsArray viewer;
        src.GetViewerStrings(&viewer); assert(viewer.strings==2);
        stream.link=&b; stream.step=0;
        src.LinkObject(stream);
        assert(!a.refs && b.refs==2 && src.m_fLoKeyTime==-9);
        src.AssignRefObj(nullptr);
        assert(b.refs==1 && src.m_fLoKeyTime==FLT_MAX && src.m_fHiKeyTime==-FLT_MAX);
    }
    assert(!a.refs && !b.refs && retains==4 && releases==4);
}
''']), headers=['include/NiPointer.h'])


if __name__ == '__main__':
    run()
