"""Win32 light and material color controllers: pose slots and legacy data lifetime."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_light_color_loader import ANIM, SDM


def run():
    registry = source(SDM)
    assert 'NiStream::RegisterObjectLoader(s_sz37, NiLightColorController_CreateObject);' in registry
    assert 'NiStream::UnregisterObjectLoader(s_sz37);' in registry
    point = source(ANIM + 'nipoint3interpcontroller.cpp')
    light = source(ANIM + 'nilightcolorcontroller.cpp')
    assert 'NiStream::RegisterObjectLoader(s_sz41, NiMaterialColorController_CreateObject);' in registry
    assert 'NiStream::UnregisterObjectLoader(s_sz41);' in registry
    material = source(ANIM + 'nimaterialcolorcontroller.cpp')
    material_header = source('include/NiMaterialColorController.h')
    assert 'DAT_01098a14' not in material
    assert 'DAT_01098dd4' not in light and 'DAT_0109ad74' not in light
    native = ROOT / 'tools/x64'
    position = (native / 'fnv_win32_position_interp.inl').read_text()
    setters = (native / 'fnv_light_updates.inl').read_text()
    rgb = (native / 'fnv_light_rgb.h').read_text()
    parent = source('include/NiPoint3InterpController.h')
    child = source('include/NiLightColorController.h')
    # Use the emitted controller declarations under a recording parent.
    check('light_color_loader', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <new>
#include <vector>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiColor.h"
#include "fnv_native_nirtti.inl"
NiRTTI DAT_011f49e4("NiTimeController", nullptr);
#include "fnv_win32_light_controller_types.inl"
namespace FnvLightTypes { const NiRTTI Light("Light",nullptr); }
NiColor::NiColor(float x,float y,float z) : r(x),g(y),b(z) {}
NiColor DAT_011f4998(0.1f,0.2f,0.3f);
NiPoint3::NiPoint3(float a,float b,float c) : x(a),y(b),z(c) {}
const NiPoint3 DAT_011a9424(-FLT_MAX,-FLT_MAX,-FLT_MAX);
constexpr float NiInterpController_INVALID_TIME=-FLT_MAX;

struct NiMemObject { static void* operator new(size_t n) { return ::operator new(n); } };
struct NiObject {
    int refs=0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs>0); if (!--refs) delete this; }
    virtual ~NiObject()=default;
};
struct NiObjectNET : NiObject {
    const NiRTTI* type=nullptr;
    int casts=0;
    const NiRTTI* GetRTTI() const { return type; }
    NiObject* DynamicCast(const NiRTTI* id) { assert(id==&FnvLightTypes::Light); ++casts; return this; }
};
struct NiLight : NiObjectNET {
    NiColor m_kAmb{1,2,3}, m_kDiff{4,5,6};
    unsigned rev=0;
    std::vector<float> order;
    void IncRevisionID() { ++rev; order.push_back(m_kAmb.r + m_kDiff.r); }
    void SetAmbientColor(const NiColor&);
    void SetDiffuseColor(const NiColor&);
};
struct NiMaterialProperty : NiObjectNET {
    inline static const NiRTTI ms_RTTI{"NiMaterialProperty",nullptr};
    NiColor m_spec{.5f,.6f,.7f}, m_emit{.4f,.3f,.2f};
    NiColor* m_external_emit=nullptr;
    unsigned m_uiRevID=0;
};
''', method(setters,'void NiLight::SetAmbientColor('), method(setters,'void NiLight::SetDiffuseColor('),
        rgb[rgb.index('template<class T>'):], r'''
struct NiAnimationKey { enum { LINKEY=1, STEPKEY=5 }; };
struct Key { float time; NiPoint3 value; };
struct NiPosData : NiObject {
    int peak=0;
    void IncRefCount() { NiObject::IncRefCount(); if (refs>peak) peak=refs; }
    unsigned m_uiNumKeys=1, m_eType=1, m_ucKeySize=sizeof(Key);
    Key keys[2]={{0,{2,3,4}},{1,{5,6,7}}};
    Key* m_pkKeys=keys;
};
struct NiInterpolator : NiObject {
    bool success=true, always=false;
    float time=0;
    NiObjectNET* seen=nullptr;
    NiObjectNET** slot=nullptr;
    NiObjectNET* replacement=nullptr;
    NiPoint3 rgb{-2.f,.5f,8.f};
    int calls=0;
    bool AlwaysUpdate() const { return always; }
    bool UpdatePoint3(float t, NiObjectNET* target, NiPoint3& v) {
        seen=target; time=t; v=rgb; ++calls;
        if (slot) *slot=replacement;
        return success;
    }
    NiObject* DynamicCast(const NiRTTI*);
    virtual bool IsPoint3ValueSupported() const { return false; }
    virtual void Collapse() { assert(false); }
};
struct NiPoint3Interpolator : NiInterpolator {
    inline static const NiRTTI ms_RTTI{"NiPoint3Interpolator",nullptr};
    NiPoint3 m_kValue;
    NiPointer<NiPosData> m_spPosData;
    unsigned m_uiLastKeyIndex;
    NiPoint3Interpolator(NiPoint3) throw();
    NiPoint3Interpolator(NiPosData*);
    void SetPoseValue(NiPoint3);
    void Collapse() override;
    bool IsPoint3ValueSupported() const override { return true; }
};
NiObject* NiInterpolator::DynamicCast(const NiRTTI* t) {
    assert(t==&NiPoint3Interpolator::ms_RTTI && IsPoint3ValueSupported());
    return this;
}
''', position[position.index('NiPoint3Interpolator::NiPoint3Interpolator(NiPosData*'):
               position.index('NiPoint3Interpolator::~NiPoint3Interpolator()')],
        method(position, 'void NiPoint3Interpolator::SetPoseValue('),
        method(position, 'void NiPoint3Interpolator::Collapse('), r'''
struct NiBlendInterpolator : NiInterpolator {};
struct NiBlendPoint3Interpolator : NiBlendInterpolator {
    bool manager;
    float threshold;
    unsigned char size;
    NiBlendPoint3Interpolator(bool m,float f,unsigned char n) : manager(m), threshold(f), size(n) {}
};
struct NiUpdateData { float fTime; };
struct CloningProcess { NiObject* dest=nullptr; };
struct NiViewerStringsArray { std::vector<const char*> labels; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
void AppendViewerString(NiViewerStringsArray& a,const char* p) { a.labels.push_back(p); }
struct NiStream {
    unsigned m_uiNifFileVersion;
    NiPosData* data;
    unsigned stage=0;
    NiObject* GetLoadedObject() { assert(stage++==1); return data; }
    unsigned short m_usNiTimeControllerFlags=0;
    unsigned short word=0;
    void ReadLinkID() { stage=stage*10+3; }
};
namespace FnvStartup {
void ReadStreamValue(NiStream& s,unsigned short& v) { v=s.word; s.stage=s.stage*10+2; }
void WriteStreamValue(NiStream& s,unsigned short v) { s.word=v; s.stage=s.stage*10+5; }
}
struct NiSingleInterpController : NiObject {
    unsigned m_uiObjectFlags=0;
    NiObjectNET* m_pkTarget=nullptr;
    NiPointer<NiInterpolator> m_spInterpolator;
    float m_fScaledTime=3.f;
    bool skip=false;
    bool DontDoUpdate(float t) { assert(t==2.f); return skip; }
    void CopyMemberData(NiSingleInterpController* dest, CloningProcess& p) { p.dest=dest; }
    virtual void GetViewerStrings(NiViewerStringsArray* a) { a->labels.push_back("Single"); }
    virtual bool IsEqual(NiObject* o) const { return o!=nullptr; }
    virtual bool RegisterStreamables(NiStream&) { return true; }
    virtual void LoadBinary(NiStream& s) { assert(!s.stage); s.stage=1; }
    virtual void LinkObject(NiStream& s) { assert(s.stage++==0); }
    virtual void SaveBinary(NiStream& s) { assert(!s.stage); s.stage=4; }
    virtual const NiRTTI* GetRTTI() const=0;
    virtual void Update(NiUpdateData&)=0;
    virtual NiObject* MakeClone(CloningProcess&)=0;
    virtual const char* GetControllerID() const=0;
    virtual NiInterpolator* GetInterpolatorAtIndex(unsigned short)=0;
    virtual void SetInterpolatorForTarget(NiInterpolator*,unsigned short)=0;
    virtual NiBlendInterpolator* GetBlendInterpolator(unsigned short,bool,bool,float,unsigned char)=0;
    virtual bool ControlsTransform(NiInterpolator*,unsigned short) const=0;
    virtual bool TargetIsRequired(NiObjectNET*) const=0;
};
''', parent[parent.index('class NiPoint3InterpController :'):],
        child[child.index('class NiLightColorController :'):child.index('static_assert(')],
        point[point.index('const NiRTTI* NiPoint3InterpController::GetRTTI'):],
        light[light.index('const NiRTTI* NiLightColorController::GetRTTI'):],
        material_header[material_header.index('class NiMaterialColorController :'):],
        material[material.index('const NiRTTI NiMaterialColorController::ms_RTTI'):], r'''
void testMaterial() {
    auto* c=static_cast<NiMaterialColorController*>(NiMaterialColorController_CreateObject());
    assert(c && !c->m_usMaterialFlags && c->GetRTTI()->m_pkBaseRTTI==&FnvControllerTypes::Point3);
    NiMaterialProperty a,b;
    NiRTTI child("derived",&NiMaterialProperty::ms_RTTI);
    a.type=&child;
    b.type=&FnvLightTypes::Light;
    assert(c->TargetIsRequired(&a) && !c->TargetIsRequired(&b) && !c->TargetIsRequired(nullptr));
    c->m_pkTarget=&a;
    NiMaterialColorController peer;
    c->m_uiObjectFlags=0x20;
    const char* names[]={"AMB","DIFF","SPEC","SELF_ILLUM"};
    for (unsigned bits=0; bits<=0xffff; ++bits) {
        auto word=static_cast<unsigned short>(bits);
        NiStream old{0x0a000101,nullptr,0,word};
        c->LoadBinary(old);
        assert(old.stage==13 && c->m_usMaterialFlags==((word>>5)&255));
        NiStream mid{0x0a000102,nullptr,0,0,word};
        c->LoadBinary(mid);
        assert(mid.stage==123 && c->m_usMaterialFlags==word);
        auto id=c->GetControllerID();
        assert((bits&7)<4 ? id && !strcmp(id,names[bits&7]) : !id);
        peer.m_usMaterialFlags=word^0xfff8;
        assert(c->IsEqual(&peer));
        peer.m_usMaterialFlags^=4;
        assert(!c->IsEqual(&peer));
        NiStream current{0x0a010068,nullptr};
        c->SaveBinary(current);
        assert(current.stage==45 && current.word==word);
        c->m_usMaterialFlags=0;
        current.stage=0;
        c->LoadBinary(current);
        assert(current.stage==12 && c->m_usMaterialFlags==word && c->m_uiObjectFlags==0x20);
    }
    CloningProcess process;
    auto* copy=static_cast<NiMaterialColorController*>(c->MakeClone(process));
    assert(copy==process.dest && copy!=c && copy->m_usMaterialFlags==0xffff);
    delete copy;
    NiViewerStringsArray labels;
    c->GetViewerStrings(&labels);
    assert(labels.labels.size()==3 && labels.labels[2]==NiMaterialColorController::ms_RTTI.m_pcName);
    NiPoint3 v(8,9,10);
    auto* sample=new NiInterpolator;
    c->m_spInterpolator=sample;
    NiUpdateData now{2.f};
    for (unsigned short ch : {0,1,4,5,6,7}) {
        c->m_usMaterialFlags=ch;
        c->GetPoint3Value(v);
        assert(ch<2 ? v.x==.1f && v.y==.2f && v.z==.3f : !v.x && !v.y && !v.z);
        c->Update(now);
        assert(sample->time==-FLT_MAX && a.m_uiRevID==0);
    }
    c->m_usMaterialFlags=0xf002;
    c->GetPoint3Value(v);
    assert(v.x==.5f && v.y==.6f && v.z==.7f);
    c->Update(now);
    assert(a.m_uiRevID==1 && !a.m_spec.r && a.m_spec.g==.5f && a.m_spec.b==1);
    c->m_usMaterialFlags=3;
    c->GetPoint3Value(v);
    assert(v.x==.4f && v.y==.3f && v.z==.2f);
    NiColor external(.1f,.4f,.8f);
    b.m_external_emit=&external;
    b.m_uiRevID=0xffffffffu;
    sample->slot=&c->m_pkTarget;
    sample->replacement=&b;
    c->Update(now);
    assert(sample->seen==&a && a.m_uiRevID==1 && !b.m_uiRevID && b.m_emit.g==.5f);
    c->GetPoint3Value(v);
    assert(v.x==.1f && v.y==.4f && v.z==.8f && b.m_external_emit==&external);
    c->Update(now);
    assert(b.m_uiRevID==1 && b.m_spec.g==.6f);
    NiPosData data;
    data.refs=1;
    NiStream old{0x0a010067,&data};
    c->LinkObject(old);
    assert(old.stage==2 && data.peak==2 && data.refs==1);
    data.m_uiNumKeys=2;
    NiStream varied{0x0a010067,&data};
    c->LinkObject(varied);
    assert(data.peak==2 && data.refs==2);
    delete c;
    assert(data.refs==1);
}

int main() {
    testMaterial();
    auto* c=static_cast<NiLightColorController*>(NiLightColorController_CreateObject());
    assert(c && !c->m_usLightFlags && !c->m_spInterpolator.m_pObject);
    assert(c->GetRTTI()==&FnvControllerTypes::Color && c->NiPoint3InterpController::GetRTTI()==&FnvControllerTypes::Point3);
    NiViewerStringsArray a;
    c->GetViewerStrings(&a);
    assert(a.labels.size()==3 && a.labels[1]==FnvControllerTypes::Point3.m_pcName &&
           a.labels[2]==FnvControllerTypes::Color.m_pcName);
    NiPoint3 v(8,9,10);
    c->GetPoint3Value(v);
    assert(v.x==8 && v.y==9 && v.z==10);
    NiLight first,second;
    NiRTTI derived("Spot",&FnvLightTypes::Light), wrong("Light",nullptr);
    first.type=&derived; second.type=&wrong;
    assert(!c->TargetIsRequired(nullptr) && c->TargetIsRequired(&first) && !c->TargetIsRequired(&second));
    second.type=&FnvLightTypes::Light;
    c->m_pkTarget=&first;
    auto* p=static_cast<NiPoint3Interpolator*>(c->GetInterpolatorAtIndex(17));
    assert(c->ControlsTransform(p,1) && p->m_kValue.x==4 && p->m_kValue.y==5 && p->m_kValue.z==6);
    c->m_usLightFlags=0xcaf1;
    c->SetInterpolatorForTarget(p,42);
    assert(p->m_kValue.x==1 && p->m_kValue.y==2 && p->m_kValue.z==3);
    delete p;
    auto* blend=static_cast<NiBlendPoint3Interpolator*>(c->GetBlendInterpolator(88,true,false,.25f,7));
    assert(blend->manager && blend->threshold==.25f && blend->size==7);
    delete blend;
    CloningProcess process;
    auto* copy=static_cast<NiLightColorController*>(c->MakeClone(process));
    assert(copy && copy!=c && copy==process.dest && copy->m_usLightFlags==0xcaf1);
    delete copy;

    auto* sample=new NiInterpolator;
    NiPointer<NiInterpolator> hold(sample);
    c->m_spInterpolator=sample;
    assert(!c->ControlsTransform(sample,0));
    c->skip=true;
    NiUpdateData now{2.f};
    c->Update(now);
    assert(!sample->calls);
    sample->always=true;
    sample->success=false;
    c->Update(now);
    assert(sample->calls==1 && !first.rev && sample->time==3.f);
    sample->success=true;
    sample->slot=&c->m_pkTarget;
    c->Update(now);
    assert(!c->m_pkTarget && !first.rev);
    c->m_pkTarget=&first;
    sample->replacement=&second;
    c->m_uiObjectFlags=0x20;
    c->Update(now);
    assert(sample->time==-FLT_MAX && sample->seen==&first && !first.casts && second.casts==1);
    assert(second.rev==2 && second.order[0]==4.f && second.order[1]==.1f);
    assert(second.m_kAmb.r==0 && second.m_kAmb.g==.5f && second.m_kAmb.b==1 && second.m_kDiff.r==.1f);
    c->m_usLightFlags=0;
    c->Update(now);
    assert(second.rev==4 && second.order[2]==.2f && second.order[3]==.1f);
    assert(second.m_kAmb.g==.2f && second.m_kDiff.r==0 && second.m_kDiff.g==.5f && second.m_kDiff.b==1);

    NiPosData data;
    data.refs=1;
    NiStream current{0x0a010068,&data};
    c->LinkObject(current);
    assert(current.stage==1 && c->m_spInterpolator.m_pObject==sample && data.refs==1);
    NiStream old{0x0a010067,&data};
    c->LinkObject(old);
    auto* collapsed=static_cast<NiPoint3Interpolator*>(c->m_spInterpolator.m_pObject);
    assert(old.stage==2 && collapsed->refs==1 && sample->refs==1);
    assert(data.peak==3 && data.refs==1 && !collapsed->m_spPosData.m_pObject && collapsed->m_kValue.z==4);
    data.m_uiNumKeys=2;
    NiStream varied{0x0a010067,&data};
    c->LinkObject(varied);
    assert(data.refs==2);
    delete c;
    assert(data.refs==1);
}
''']))


if __name__ == '__main__':
    run()
