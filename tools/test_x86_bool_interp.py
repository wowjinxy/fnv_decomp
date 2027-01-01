"""Boolean loaders, byte sentinel, skipped timeline keys and shallow data ownership."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_bool_interp import BOOL, TIMELINE, SDM
from x86_bool_keys import BOOL as KEYS, OWNER, CRT
from x86_interpolator import KEYED


def run():
    sdm = source(SDM)
    for slot, kind in (('10', 'NiBoolInterpolator'), ('11', 'NiBoolTimelineInterpolator')):
        assert f'NiStream::RegisterObjectLoader(s_sz{slot}, {kind}_CreateObject);' in sdm
        assert f'NiStream::UnregisterObjectLoader(s_sz{slot});' in sdm
    keyed, normal, timeline, keys, owner = map(source, (KEYED, BOOL, TIMELINE, KEYS, OWNER))
    interp, base, boolean, track, ptr = [source('include/Ni' + name + '.h') for name in
        ('Interpolator', 'KeyBasedInterpolator', 'BoolInterpolator', 'BoolTimelineInterpolator', 'Pointer')]
    native = ROOT/'tools/x64'

    def body(name):
        text = (native/f'fnv_win32_{name}.inl').read_text()
        return text[text.index('static_assert'):]

    select, = (l for l in source(CRT).splitlines() if '[35] =' in l and '&::SelectByteByThreshold)' in l)
    code = r'''
#include <cassert>
#include <cfloat>
#include <cstddef>
#include <cstring>
#include "NiAnimationKey.h"
#include "NiRTTI.h"
#include "fnv_native_nirtti.inl"
#include "fnv_animation_keys.h"
#include "fnv_win32_bool_keys.h"
FnvKeys::Registry FnvKeys::registry{};
struct NiObject;
struct CloningProcess { unsigned copies=0; };
struct NiViewerStringsArray { const char* lines[7]; unsigned n=0; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
const char* NiGetViewerString_00a7d410(const char* s, unsigned char) { return s; }
const char* NiGetViewerString_00a7d5a0(const char* s, void*) { return s; }
void AppendViewerString(NiViewerStringsArray& a,const char* s) {
    assert(a.n<7); a.lines[a.n++]=s;
}
struct NiStream {
    NiStream *m_pkIstr=this, *m_pkOstr=this;
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char byte=0;
    bool accepted=true;
    NiObject* next=nullptr;
    const NiObject* saved=nullptr;
    NiObject* DeserializeObject() { assert(m_uiAbsoluteCurrentPos==1); return next; }
    void SaveLinkID(const NiObject* o) { assert(m_uiAbsoluteCurrentPos==1); saved=o; }
    unsigned m_pfnWrite(NiStream* s, const void* src, unsigned n, unsigned* size,unsigned count) {
        assert(s==this && n==1 && *size==1 && count==1); memcpy(&byte,src,1); return 1;
    }
    unsigned m_pfnRead(NiStream* s, void* dest,unsigned n,unsigned* size,unsigned count) {
        assert(s==this && n==1 && *size==1 && count==1); memcpy(dest,&byte,1); return 1;
    }
};
struct NiObject {
    unsigned m_uiRefCount=0;
    static const NiRTTI ms_RTTI;
    virtual ~NiObject()=default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream&) {}
    virtual void SaveBinary(NiStream&) {}
    virtual bool RegisterStreamables(NiStream& s) { return s.accepted; }
    virtual void GetViewerStrings(NiViewerStringsArray* a) { AppendViewerString(*a,"NiObject"); }
    virtual void ProcessClone(CloningProcess&) {}
    virtual bool IsEqual(NiObject* other) const { return GetRTTI()==other->GetRTTI(); }
    NiObject* Clone() { assert(false); return nullptr; }
    void CopyMemberData(NiObject*, CloningProcess& c) { ++c.copies; }
    void IncRefCount() { ++m_uiRefCount; }
    void DeleteThis() { assert(false); }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
struct NiBoolData : NiObject {
    unsigned m_uiNumKeys=0;
    struct BooleanKey* m_pkKeys=nullptr;
    NiAnimationKey::KeyType m_eType=NiAnimationKey::STEPKEY;
    unsigned char m_ucKeySize=8;
    unsigned registered=0;
    bool RegisterStreamables(NiStream&) override { ++registered; return false; }
    void DecrementRefCount();
    void GuaranteeKeysAtStartAndEnd(float, float) { assert(false); }
};
long FnvWin32InterlockedIncrement(volatile long* p) { return ++*p; }
long FnvWin32InterlockedDecrement(volatile long* p) { return --*p; }
template<class T> class NiPointer;
'''
    code += '\n'.join([
        ptr[ptr.index('template <> class NiPointer<NiBoolData>'):ptr.index('\n};', ptr.index('template <> class NiPointer<NiBoolData>'))+3],
        interp[interp.index('class NiObjectNET;'):], base[base.index('class NiAnimationKey;'):],
        boolean[boolean.index('class NiBoolData;'):], track[track.index('class NiBoolData;'):],
        body('interpolator'),
        method(keyed, 'NiKeyBasedInterpolator::NiKeyBasedInterpolator()'),
        keyed[keyed.index('static_assert(sizeof(NiKeyBasedInterpolator)'):keyed.index('// The shared class')],
        keyed[keyed.index('static NiAnimationKey* KeyAt('):],
        method(owner, 'void __cdecl SelectByteByThreshold('),
        keys[keys.index('struct BooleanKey :'):keys.index('namespace sa27320')],
        normal[normal.index('// @fnv 0x00a53080'):].replace('#include "fnv_win32_bool_interp.inl"', body('bool_interp')),
        body('bool_timeline'), timeline[timeline.index('struct BoolKey'):],
        # Fail if the test enters either unimplemented range path.
        'NiInterpolator* NiBoolInterpolator::CloneForTimeRange(float,float) { assert(false); return nullptr; }',
        'int main() {', select,
    ])
    check('bool_interp', code + r'''
    auto* plain=static_cast<NiBoolInterpolator*>(NiBoolInterpolator_CreateObject());
    auto* track=static_cast<NiBoolTimelineInterpolator*>(NiBoolTimelineInterpolator_CreateObject());
    NiKeyBasedInterpolator* queried=track;
    bool value=true;
    assert(queried->GetRTTI()->m_pkBaseRTTI==plain->GetRTTI());
    assert(queried->IsBoolValueSupported() && queried->IsNiBoolInterpolator()==track);
    assert(!queried->UpdateBool(-FLT_MAX,nullptr,value) && !value);
    assert(!plain->UpdateBool(8,nullptr,value) && plain->m_fLastTime==-FLT_MAX);
    assert(!queried->ChannelPosed(0) && queried->ChannelContent(0)==5 && !queried->ChannelType(0));
    assert(queried->GetKeyChannelCount()==1 && !queried->GetColorKeySize(0));
    NiStream s;
    plain->SaveBinary(s);
    assert(s.byte==2 && !s.saved);
    plain->SetPoseValue(false);
    assert(plain->ChannelPosed(0) && plain->UpdateBool(0,nullptr,value) && !value);
    NiBoolData data;
    data.IncRefCount();
    BooleanKey keys[4]{};
    for(unsigned i=0;i<4;++i) keys[i].m_fTime=float(i);
    keys[1].m_bValue=true;
    data.m_pkKeys=keys;
    data.m_uiNumKeys=4;
    s.next=&data;
    s.m_uiAbsoluteCurrentPos=0;
    track->LoadBinary(s);
    assert(data.m_uiRefCount==2 && !queried->ChannelPosed(0) && queried->ChannelType(0)==5);
    assert(queried->GetColorKeyCount(0)==4 && queried->GetColorKeySize(0)==8);
    assert(queried->GetChannelKeys(0)==keys && track->m_bBoolValue==2);
    s.accepted=false;
    assert(!track->RegisterStreamables(s) && !data.registered);
    s.accepted=true;
    assert(track->RegisterStreamables(s) && data.registered==1);
    assert(queried->UpdateBool(0.25f,nullptr,value) && !value);
    assert(queried->UpdateBool(2.25f,nullptr,value) && value && !track->m_bPreviousValue);
    assert(queried->UpdateBool(2.25f,nullptr,value) && value);
    assert(queried->UpdateBool(2.50f,nullptr,value) && !value && track->m_uiPreviousIdx==2);
    s.m_uiAbsoluteCurrentPos=0;
    track->SaveBinary(s);
    assert(!s.byte && s.saved==&data);
    CloningProcess c;
    auto* copy=static_cast<NiBoolTimelineInterpolator*>(track->MakeClone(c));
    assert(c.copies==1 && data.m_uiRefCount==3 && copy->IsEqual(track));
    assert(copy->m_uiLastIdx==2 && !copy->m_uiPreviousIdx && !copy->m_bPreviousValue);
    assert(copy->m_fLastTime==-FLT_MAX && copy->m_spBoolData.m_pObject==&data);
    NiViewerStringsArray titles{};
    copy->GetViewerStrings(&titles);
    assert(titles.n==7 && !strcmp(titles.lines[6],"NiBoolTimelineInterpolator"));
    delete copy;
    track->Collapse();
    assert(data.m_uiRefCount==2 && track->m_spBoolData.m_pObject==&data);
    keys[1].m_bValue=false;
    track->Collapse();
    assert(data.m_uiRefCount==1 && queried->ChannelPosed(0));
    data.m_uiNumKeys=0;
    {
        NiBoolInterpolator empty(&data);
        assert(data.m_uiRefCount==2);
        empty.Collapse();
        assert(empty.m_bBoolValue==2 && !empty.ChannelPosed(0));
    }
    assert(data.m_uiRefCount==1);
    delete track;
    delete plain;
}
''')


if __name__ == '__main__':
    run()
