"""Win32 note IDs, counted strings, parsing, clone order and binary fields."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_ik_notes import SDM, STRING, GRAB, LOOK, UNIT
from x86_key_io import OWNER


def run():
    sdm = source(SDM)
    for slot, factory in ((63, 'BSGrabIKNote_CreateObject'), (64, 'CreateLookIKNote')):
        assert f'NiStream::RegisterObjectLoader(s_sz{slot}, {factory});' in sdm
        assert f'NiStream::UnregisterObjectLoader(s_sz{slot});' in sdm
    native = ROOT / 'tools/x64'
    for unit, name in ((UNIT, 'anim_note'), (GRAB, 'grab_ik'), (LOOK, 'look_ik')):
        assert f'#include "fnv_win32_{name}.inl"' in source(unit)

    def body(filename, marker):
        text = (native / filename).read_text()
        return text[text.index(marker):]

    code = r'''
#include <cassert>
#include <cstring>
#include <string>
#include <vector>
#include "fnv_x64.h"
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#include "fnv_win32_key_io.h"
struct NiBinaryStream {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char bytes[24]{};
    static unsigned read(NiBinaryStream* b, void* p, unsigned n, unsigned* width, unsigned count) {
        assert(n==4 && *width==4 && count==1 && b->m_uiAbsoluteCurrentPos<=16);
        memcpy(p,b->bytes+b->m_uiAbsoluteCurrentPos,n);
        return n;
    }
    static unsigned write(NiBinaryStream* b, const void* p, unsigned n, unsigned* width, unsigned count) {
        assert(n==4 && *width==4 && count==1 && b->m_uiAbsoluteCurrentPos<=16);
        memcpy(b->bytes+b->m_uiAbsoluteCurrentPos,p,n);
        return n;
    }
    decltype(&read) m_pfnRead=read;
    decltype(&write) m_pfnWrite=write;
};
struct NiStream {
    NiBinaryStream *m_pkIstr,*m_pkOstr;
    bool accept=false;
    unsigned saves=0,loads=0;
};
struct NiViewerStringsArray {
    std::vector<std::string> lines;
};
void AppendViewerString(NiViewerStringsArray& a,const char* line) { a.lines.emplace_back(line); }
const char* NiGetViewerString_00a7d550(const char* key,float) { return key; }
const char* NiGetViewerString_00a7d5e0(const char*,const char* value) { return value; }
struct NiObject;
struct CloningProcess { NiObject *from=nullptr,*to=nullptr; };
struct NiObject {
    static const NiRTTI ms_RTTI;
    unsigned refs=0;
    virtual ~NiObject()=default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual NiObject* MakeClone(CloningProcess&) { return this; }
    virtual bool IsEqual(NiObject*) const;
    virtual void GetViewerStrings(NiViewerStringsArray* s) { s->lines.emplace_back("object"); }
    virtual void LoadBinary(NiStream& s) { ++s.loads; }
    virtual void SaveBinary(NiStream& s) { ++s.saves; }
    virtual bool RegisterStreamables(NiStream& s) { return s.accept; }
    void CopyMemberData(NiObject*,CloningProcess&);
};
const NiRTTI NiObject::ms_RTTI("NiObject", nullptr);
struct NiFixedString {
    const char* text;
    operator const char*() const { return text; }
};
'''
    code += '\n'.join([
        source(STRING),
        method(source('src/staging/blk_00a80000_o2.cpp'), 'unsigned int __cdecl NiString_GetBestBufferSize('),
        method((native/'fnv_native_niobject.inl').read_text(), 'bool NiObject::IsEqual('),
        method(source(OWNER), 'void __cdecl FnvKeyIO::WriteWord('),
        body('fnv_win32_ik_notes.h', 'struct FnvAnimTextKey'),
        body('fnv_win32_ik_io.h', 'namespace FnvNoteIO'),
        *(body('fnv_win32_' + name + '.inl', 'const NiRTTI ') for name in ('anim_note', 'grab_ik', 'look_ik'))
    ])
    check('ik_notes', code + r'''
void NiObject::CopyMemberData(NiObject* p, CloningProcess& map) {
    assert(!map.from && !map.to && p!=this && p->GetRTTI()==GetRTTI());
    assert(static_cast<BSAnimNote*>(p)->fTime==0);
    map.from=this;
    map.to=p;
}
static bool parse(BSAnimNote* note, const char* text) {
    FnvAnimTextKey key{2.5f,{text}};
    return note->ParseTextKey(&key);
}
template<size_t N> void roundtrip(NiObject* src,const unsigned (&words)[N]) {
    NiBinaryStream in,out;
    NiStream stream{&in,&out};
    assert(!src->RegisterStreamables(stream));
    stream.accept=true;
    assert(src->RegisterStreamables(stream));
    src->SaveBinary(stream);
    assert(stream.saves==1 && out.m_uiAbsoluteCurrentPos==sizeof words);
    assert(!memcmp(out.bytes,words,sizeof words));
    CloningProcess map;
    NiObject* copy=src->MakeClone(map);
    assert(map.from==src && map.to==copy && src->IsEqual(copy));
    auto* note=static_cast<BSAnimNote*>(copy);
    note->fTime=0;
    assert(!src->IsEqual(copy));
    memcpy(in.bytes,words,sizeof words);
    copy->LoadBinary(stream);
    assert(stream.loads==1 && in.m_uiAbsoluteCurrentPos==sizeof words && src->IsEqual(copy));
    ++note->eType;
    assert(!src->IsEqual(copy));
    delete copy;
}
int main() {
    float f=9;
    assert(!NiString(nullptr).ToFloat(f) && f==9);
    assert(!NiString("junk").ToFloat(f) && f==0);
    assert(NiString("abc0").ToFloat(f) && f==0);
    assert(NiString("-").ToFloat(f) && f==0);
    auto* look=static_cast<BSLookIKNote*>(CreateLookIKNote());
    auto* grab=static_cast<BSGrabIKNote*>(BSGrabIKNote_CreateObject());
    assert(look->eType==2 && !look->fTime && !look->fGain && !look->eState);
    assert(grab->eType==1 && !grab->fTime && !grab->fGain && !grab->eState);
    assert(!look->IsEqual(grab) && !grab->IsEqual(nullptr));
    assert(look->GetRTTI()->m_pkBaseRTTI==&BSAnimNote::ms_RTTI);
    assert(grab->GetRTTI()->m_pkBaseRTTI==&BSAnimNote::ms_RTTI);
    assert(BSAnimNote::ms_RTTI.m_pkBaseRTTI==&NiObject::ms_RTTI);
    assert(parse(look,"lookIK 1.00 Stop") && look->fTime==2.5f && !look->eState && !look->fGain);
    assert(!parse(look,"LookIK") && !parse(grab,"GrabIK "));
    assert(parse(look,"LookIK 7") && look->fGain==7);
    assert(!parse(look,"LookIK junk Start") && !look->fGain && !look->eState);
    assert(parse(look,"LookIK 0.75 StopNow") && look->eState==2);
    assert(parse(look,"LookIK 0.50 none") && look->eState==2 && look->fGain==0.5f);
    assert(parse(grab,"GrabIK R 0.25 Stop") && grab->eArm==1 && grab->eState==2);
    assert(parse(grab,"GrabIK ? 0.50") && grab->eArm==1 && grab->fGain==0.5f);
    assert(parse(grab,"GrabIK L 1.00 StartX") && !grab->eArm && grab->eState==1);
    NiViewerStringsArray a,b;
    look->GetViewerStrings(&a);
    grab->GetViewerStrings(&b);
    assert((a.lines==std::vector<std::string>{"object","Time","AnimNote","Gain","Stop","None"}));
    assert((b.lines==std::vector<std::string>{"object","Time","GrabIK","AnimNote","Left","Right","","Gain","Start","Stop","None"}));
    const unsigned lookWords[]={2,0x40200000,0x3f000000,2};
    const unsigned grabWords[]={1,0x40200000,0,0x3f800000,1};
    roundtrip(look,lookWords);
    roundtrip(grab,grabWords);
    delete grab;
    delete look;
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
