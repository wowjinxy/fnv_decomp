"""Exercise the four Win32 loader implementations with observable target/stream peers."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_extra_controllers import ANIM, SDM, TYPES

PEERS = r'''
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cfloat>
#include <new>
#include <vector>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "fnv_native_nirtti.inl"
#include "fnv_native_string_table.inl"
#include "NiFixedString.h"
#include "NiPoint3.h"
#include "NiColorA.h"

void* _NiMalloc_00aa1070(unsigned n) { return std::malloc(n); }
void _NiFree_00aa10f0(void* p) { std::free(p); }
NiColorA::NiColorA(float x,float y,float z,float w) : r(x),g(y),b(z),a(w) {}
NiPoint3::NiPoint3(float a,float b,float c) : x(a),y(b),z(c) {}
namespace FnvStartup { const NiRTTI NiObjectNETRTTI("NiObjectNET",nullptr); }
namespace FnvControllerTypes { const NiRTTI Single("NiSingleInterpController",nullptr); }
constexpr float NiInterpController_INVALID_TIME = -FLT_MAX;
struct NiMemObject { static void* operator new(size_t n) { return ::operator new(n); } };
struct NiStream;
struct NiObject {
    int refs=0, increases=0, decreases=0;
    virtual ~NiObject()=default;
    void IncRefCount() { ++refs; ++increases; }
    void DecRefCount() { assert(refs); ++decreases; if (!--refs) delete this; }
    virtual void PostLinkObject(NiStream&);
    virtual bool IsEqual(NiObject* o) const { return this==o; }
    virtual const NiRTTI* GetRTTI() const { return nullptr; }
    NiObject* DynamicCast(const NiRTTI* t) { assert(t==GetRTTI()); return this; }
};
struct NiExtraData : NiObject { NiFixedString m_kName; };
struct NiFloatExtraData : NiExtraData { float m_fValue=0; };
struct NiColorExtraData : NiExtraData { NiColorA m_kColorA; void SetColor(NiColorA); };
struct NiFloatsExtraData : NiExtraData {
    unsigned m_uiSize=0;
    float* m_pfValue=nullptr;
    float GetValueAt(unsigned);
    bool SetValue(unsigned,float);
};
struct NiObjectNET : NiObject {
    NiExtraData* slots[2]{};
    NiExtraData** m_ppkExtra=slots;
    unsigned short m_usExtraDataSize=0;
    unsigned lookups=0;
    const NiRTTI* type=&FnvStartup::NiObjectNETRTTI;
    const NiRTTI* GetRTTI() const override { return type; }
    NiExtraData* GetExtraData(const NiFixedString& k) {
        ++lookups;
        return LookupExtraData(*this,k);
    }
    static NiExtraData* LookupExtraData(const NiObjectNET&,const NiFixedString&);
};

struct NiFloatData : NiObject {};
struct NiColorData : NiObject {};
struct NiUpdateData { float fTime=7; };
struct NiViewerStringsArray { std::vector<const char*> labels; };
void AppendViewerString(NiViewerStringsArray& a,const char* s) { a.labels.push_back(s); }
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
const char* NiGetViewerString_00a7d5e0(const char*,const char* s) { return s; }
const char* NiGetViewerString_00a7d4d0(const char* s,int) { return s; }

struct NiStream {
    unsigned m_uiNifFileVersion;
    unsigned steps=0;
    NiObject* data=nullptr;
    int index=2;
    bool allow=true;
    void step(unsigned n) { steps=steps*10+n; }
    void ReadFixedString(NiFixedString& n) { step(2); FnvAssignFixedString(n,"key"); }
    void ReadStringTableEntry(NiFixedString& n) { step(3); FnvAssignFixedString(n,"key"); }
    void WriteFixedString(const NiFixedString& n) { step(6); assert(!strcmp(n.m_kHandle,"key")); }
    bool RegisterFixedString(const NiFixedString&) { step(9); return false; }
    void ReadLinkID() { step(5); }
    NiObject* GetLoadedObject() { step(7); return data; }
};
namespace FnvStartup {
    void ReadStreamValue(NiStream& s,int& i) { s.step(4); i=s.index; }
    void WriteStreamValue(NiStream& s,int i) { s.step(8); s.index=i; }
}
void NiObject::PostLinkObject(NiStream& s) { s.step(9); }
struct NiInterpolator : NiObject {
    bool always=false, success=true;
    int calls=0, collapsed=0;
    float time=0, scalar=42;
    NiPoint3 xyz{20,30,40};
    NiColorA rgba{-2,0,3,4};
    NiObjectNET* seen=nullptr;
    bool AlwaysUpdate() const { return always; }
    bool sample(float t,NiObjectNET* target) { ++calls; time=t; seen=target; return success; }
    bool UpdateFloat(float t,NiObjectNET* n,float& v) { v=scalar; return sample(t,n); }
    bool UpdatePoint3(float t,NiObjectNET* n,NiPoint3& v) { v=xyz; return sample(t,n); }
    bool UpdateColorA(float t,NiObjectNET* n,NiColorA& v) { v=rgba; return sample(t,n); }
    void Collapse() { assert(refs==1); ++collapsed; }
    bool IsPoint3ValueSupported() const { return GetRTTI() && !strcmp(GetRTTI()->m_pcName,"Point"); }
    bool IsColorAValueSupported() const { return GetRTTI() && !strcmp(GetRTTI()->m_pcName,"Color"); }
    bool IsFloatValueSupported() const { return GetRTTI() && !strcmp(GetRTTI()->m_pcName,"Float"); }
};
struct NiFloatInterpolator : NiInterpolator {
    inline static const NiRTTI ms_RTTI{"Float",nullptr};
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiFloatInterpolator(float f) { scalar=f; }
    NiFloatInterpolator(NiFloatData* d) { assert(d); }
    void SetFloatValue(float v) { scalar=v; }
};
struct NiColorInterpolator : NiInterpolator {
    inline static const NiRTTI ms_RTTI{"Color",nullptr};
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiColorInterpolator(NiColorA c) { rgba=c; }
    NiColorInterpolator(NiColorData* d) { assert(d); }
    void SetColorValue(NiColorA c) { rgba=c; }
};
struct NiPoint3Interpolator : NiInterpolator {
    inline static const NiRTTI ms_RTTI{"Point",nullptr};
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiPoint3Interpolator(NiPoint3 p) { xyz=p; }
    void SetPoseValue(NiPoint3 v) { xyz=v; }
};
struct NiBlendInterpolator : NiInterpolator {
    NiBlendInterpolator(bool m,float f,unsigned char s) { assert(m && f==0.25f && s==11); }
};
struct NiBlendPoint3Interpolator : NiBlendInterpolator { using NiBlendInterpolator::NiBlendInterpolator; };
struct NiBlendColorInterpolator : NiBlendInterpolator { using NiBlendInterpolator::NiBlendInterpolator; };
struct NiBlendFloatInterpolator : NiBlendInterpolator { using NiBlendInterpolator::NiBlendInterpolator; };

struct CloneMap {
    NiObject* from=nullptr;
    NiObject* dest=nullptr;
    NiObject* data=nullptr;
    NiObject* newData=nullptr;
    void GetAt(NiObject* key,NiObject*& out) {
        if (key==from) out=dest;
        else { assert(key==data); out=newData; }
    }
};
struct CloningProcess { CloneMap* m_pCloneMap; };
struct NiTimeController : NiObject {
    NiObjectNET* m_pkTarget=nullptr;
    virtual void SetTarget(NiObjectNET* n) { m_pkTarget=n; }
};
struct NiSingleInterpController : NiTimeController {
    unsigned m_uiObjectFlags=0;
    float m_fScaledTime=4;
    bool skip=false;
    NiPointer<NiInterpolator> m_spInterpolator;
    bool DontDoUpdate(float t) { assert(t==7); return skip; }
    void CopyMemberData(NiSingleInterpController* d,CloningProcess& p) {
        p.m_pCloneMap->from=this;
        p.m_pCloneMap->dest=d;
    }
    bool IsEqual(NiObject* obj) const override { return obj && obj->GetRTTI()==GetRTTI(); }
    virtual void GetViewerStrings(NiViewerStringsArray* v) { v->labels.push_back("Single"); }
    virtual void ProcessClone(CloningProcess& p) { assert(p.m_pCloneMap->from==this); }
    virtual void LoadBinary(NiStream& s) { s.step(1); }
    virtual void SaveBinary(NiStream& s) { s.step(1); }
    virtual void LinkObject(NiStream& s) { s.step(1); }
    virtual bool RegisterStreamables(NiStream& s) { s.step(1); return s.allow; }
    virtual const char* GetControllerID() const { return nullptr; }
    virtual bool TargetIsRequired(NiObjectNET*) const=0;
    virtual void Update(NiUpdateData&)=0;
    virtual NiObject* MakeClone(CloningProcess&)=0;
    virtual NiInterpolator* GetInterpolatorAtIndex(unsigned short)=0;
    virtual void SetInterpolatorForTarget(NiInterpolator*,unsigned short)=0;
    virtual NiBlendInterpolator* GetBlendInterpolator(unsigned short,bool,bool,float,unsigned char)=0;
    virtual bool ControlsTransform(NiInterpolator*,unsigned short) const=0;
};
struct NiPSysModifierCtlr : NiSingleInterpController {
    NiFixedString m_kModifierName;
    void LoadBinary(NiStream&) override;
};
'''

CASES = r'''
void testStreams(NiExtraDataController& c,bool indexed,bool haveLegacy,NiObject* data)
{
    for (unsigned ver : {0x0a010067u,0x0a010068u,0x14010000u,0x14010001u}) {
        NiStream s{ver};
        s.data=data;
        bool legacy=haveLegacy && ver<0x0a010068;
        c.LoadBinary(s);
        unsigned steps=ver<0x14010001 ? 12 : 13;
        if (indexed) steps=steps*10+4;
        if (legacy) steps=steps*10+5;
        assert(s.steps==steps);
        s.steps=0;
        c.LinkObject(s);
        assert(s.steps==(legacy ? 17 : 1));
        if (legacy) assert(c.m_spInterpolator.m_pObject->collapsed==1);
        c.m_spInterpolator=nullptr;
        s.steps=0;
        s.index=-1;
        c.SaveBinary(s);
        assert(s.steps==(indexed ? 168 : 16) && s.index==(indexed ? 2 : -1));
        s.steps=0;
        assert(c.RegisterStreamables(s) && s.steps==19);
        s.steps=0;
        s.allow=false;
        assert(!c.RegisterStreamables(s) && s.steps==1);
    }
    NiViewerStringsArray v;
    c.GetViewerStrings(&v);
    assert(v.labels.size()==(indexed ? 5 : 4) && !strcmp(v.labels[1],"NiExtraDataController"));
    assert(v.labels[3]==c.GetRTTI()->m_pcName);
    assert(c.GetRTTI()->m_pkBaseRTTI==&NiExtraDataController::ms_RTTI);
    delete c.GetBlendInterpolator(10,true,false,.25f,11);
}

void testControllers()
{
    NiFloatData f;
    NiColorData k;
    auto* c=static_cast<NiFloatsExtraDataPoint3Controller*>(NiFloatsExtraDataPoint3Controller_CreateObject());
    auto* array=static_cast<NiFloatsExtraDataController*>(NiFloatsExtraDataController_CreateObject());
    auto* scalar=static_cast<NiFloatExtraDataController*>(NiFloatExtraDataController_CreateObject());
    auto* color=static_cast<NiColorExtraDataController*>(NiColorExtraDataController_CreateObject());
    assert(c->m_iFloatsExtraDataIndex==-1 && array->m_iFloatsExtraDataIndex==-1);
    assert(!c->GetControllerID() && !array->GetControllerID());
    testStreams(*c,true,false,nullptr);
    testStreams(*array,true,true,&f);
    testStreams(*scalar,false,true,&f);
    testStreams(*color,false,true,&k);
    assert(!strcmp(c->GetControllerID(),"key[2]") && c->GetControllerID()==array->GetControllerID());

    NiFloatsExtraData a,b;
    a.IncRefCount(); b.IncRefCount();
    FnvAssignFixedString(a.m_kName,"key");
    FnvAssignFixedString(b.m_kName,"key");
    float buf[]={1,2,3,4,5};
    a.m_pfValue=buf;
    a.m_uiSize=4;
    NiObjectNET target, replacement;
    target.slots[0]=&a;
    replacement.slots[0]=&b;
    target.m_usExtraDataSize=replacement.m_usExtraDataSize=1;
    NiRTTI other("NiObject",nullptr), child("Child",&FnvStartup::NiObjectNETRTTI);
    target.type=&other;
    assert(!c->TargetIsRequired(nullptr) && !c->TargetIsRequired(&target));
    target.type=&child;
    assert(c->TargetIsRequired(&target) && !target.lookups);
    c->SetTarget(&target);
    assert(a.refs==2 && c->m_spExtraData.m_pObject==&a && target.lookups==1);
    NiStream post{};
    c->PostLinkObject(post);
    assert(post.steps==9 && target.lookups==2 && a.increases==2 && a.decreases==0);

    CloneMap map;
    CloningProcess process{&map};
    auto* copy=static_cast<NiFloatsExtraDataPoint3Controller*>(c->MakeClone(process));
    assert(copy->m_iFloatsExtraDataIndex==2 && !copy->m_kCtlrID.m_kHandle);
    assert(!copy->m_spExtraData.m_pObject && !c->IsEqual(copy));
    assert(copy->m_kExtraDataName.m_kHandle==a.m_kName.m_kHandle);
    copy->m_pkTarget=&replacement;
    map.data=&a; map.newData=&b;
    c->ProcessClone(process);
    assert(copy->m_spExtraData.m_pObject==&b && b.refs==2 && a.refs==2);
    copy->SetTarget(&target);
    assert(b.refs==1 && a.refs==3 && c->IsEqual(copy));
    copy->m_iFloatsExtraDataIndex=1;
    assert(!c->IsEqual(copy));
    delete copy;
    assert(a.refs==2);
    NiUpdateData now;
    auto* track=new NiInterpolator;
    c->m_spInterpolator=track;
    NiInterpolator* p=c->GetInterpolatorAtIndex(7);
    assert(p->xyz.x==3 && p->xyz.y==4 && p->xyz.z==0 && c->ControlsTransform(p,9));
    c->skip=true;
    c->Update(now);
    assert(!track->calls && buf[2]==3);
    track->always=true;
    c->Update(now);
    assert(track->calls==1 && track->seen==&target && buf[1]==2 && buf[2]==20 && buf[3]==30 && buf[4]==5);
    c->SetInterpolatorForTarget(p,88);
    assert(p->xyz.y==30 && p->xyz.z==0);
    delete p;
    c->m_iFloatsExtraDataIndex=-1;
    assert(!strcmp(c->GetControllerID(),"key[2]"));
    c->m_uiObjectFlags=0x20;
    c->Update(now);
    assert(track->time==-FLT_MAX && buf[0]==30 && buf[1]==40 && buf[4]==5);
    c->SetTarget(nullptr);
    assert(a.refs==1 && !c->m_spExtraData.m_pObject);
    c->Update(now);
    assert(track->calls==3);
    array->SetTarget(&target);
    array->m_spInterpolator=track;
    track->success=false;
    array->Update(now);
    assert(buf[2]==20);
    track->success=true;
    array->Update(now);
    assert(buf[2]==42 && buf[3]==30);
    p=array->GetInterpolatorAtIndex(1);
    assert(array->ControlsTransform(p,0) && p->scalar==42);
    buf[2]=61;
    array->SetInterpolatorForTarget(p,1);
    assert(p->scalar==61);
    delete p;
    array->SetTarget(nullptr);
    assert(a.refs==1);
    NiFloatExtraData s;
    s.IncRefCount();
    scalar->m_spExtraData=&s;
    scalar->m_spInterpolator=track;
    scalar->Update(now);
    p=scalar->GetInterpolatorAtIndex(0);
    assert(s.m_fValue==42 && p->scalar==42 && scalar->ControlsTransform(p,1));
    s.m_fValue=33;
    scalar->SetInterpolatorForTarget(p,9);
    assert(p->scalar==33);
    delete p;
    NiColorExtraData r;
    r.IncRefCount();
    color->m_spExtraData=&r;
    color->m_spInterpolator=track;
    color->Update(now);
    p=color->GetInterpolatorAtIndex(1);
    assert(color->ControlsTransform(p,1) && !scalar->ControlsTransform(p,9));
    assert(p->rgba.r==-2 && p->rgba.g==0 && p->rgba.b==3 && p->rgba.a==4);
    r.m_kColorA.r=90;
    color->SetInterpolatorForTarget(p,0);
    assert(p->rgba.r==90);
    delete p;
    delete color; delete scalar; delete array; delete c;
    assert(s.refs==1 && r.refs==1 && b.refs==1 && a.refs==1);
}
int main() {
    testControllers();
    NiGlobalStringTable__SDMShutdown();
}
'''


def run():
    registry = source(SDM)
    native = ROOT / 'tools/x64'
    lookup = (native / 'fnv_native_objectnet_stream.inl').read_text()
    base = (native / 'fnv_win32_extra_controller.inl').read_text()
    floats = source('src/gamebryo2.2/corelibs/nimain/nifloatsextradata.cpp')
    color = source('src/gamebryo2.2/corelibs/nimain/nicolorextradata.cpp')
    decl = source('include/NiExtraDataController.h')
    parts = [PEERS, method(lookup, 'NiExtraData* LookupExtraData(').replace(
        'NiExtraData* LookupExtraData(', 'NiExtraData* NiObjectNET::LookupExtraData('),
        method(floats, 'float __thiscall NiFloatsExtraData::GetValueAt('),
        method(floats, 'bool __thiscall NiFloatsExtraData::SetValue('),
        method(color, 'void NiColorExtraData::SetColor('),
        decl[decl.index('class NiExtraDataController :'):],
        base[base.index('const NiRTTI NiExtraDataController::ms_RTTI'):]]
    for cls, (index, _, _) in TYPES.items():
        assert f'NiStream::RegisterObjectLoader(s_sz{index}, {cls}_CreateObject);' in registry
        assert f'NiStream::UnregisterObjectLoader(s_sz{index});' in registry
        header = source('include/' + cls + '.h')
        parts.append(header[header.index('class ' + cls + ' :'):])
        unit = source(ANIM + cls.lower() + '.cpp')
        parts.append(unit[unit.index('const NiRTTI ' + cls + '::ms_RTTI'):].split('struct Vec12 {')[0])
    check('extra_controllers', '\n'.join(parts + [CASES]), ('include/NiFixedString.h',))


if __name__ == '__main__':
    run()
