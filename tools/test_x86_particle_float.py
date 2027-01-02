"""Win32: exercise the generated float controllers against isolated stream and particle boundaries."""
from pathlib import Path

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_float import CHILDREN, LOADERS, PARTICLE, ROWS, target

FIXTURE = r'''
#include <cassert>
#include <cstring>
#include <cmath>
#include <limits>
#include <new>
#include "fnv_win32_particle_types.h"
NiRTTI::NiRTTI(const char* n, const NiRTTI* b) : m_pcName(n), m_pkBaseRTTI(b) {}
struct CloningProcess { int copies=0; };
struct NiObject {
    static const NiRTTI ms_RTTI;
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const { return nullptr; }
    virtual NiObject* MakeClone(CloningProcess&) { return nullptr; }
    NiObject* DynamicCast(const NiRTTI* type) {return IsKindOfType(type) ? this : nullptr;}
    bool IsKindOfType(const NiRTTI* type) const {
        for(auto r=GetRTTI();r;r=r->m_pkBaseRTTI) if(r==type) return true;
        return false;
    }
};
const NiRTTI NiObject::ms_RTTI("object",nullptr);
struct NiMemObject {
    static inline bool fail;
    static void* operator new(size_t n) { return fail ? nullptr : ::operator new(n); }
};
struct NiObjectNET : NiObject {};
struct NiPSysModifier : NiObject {
    static const NiRTTI ms_RTTI;
    const NiRTTI* type;
    char bytes[0x68];
    bool m_bModifierActive=false;
    int changes=0;
    virtual void SetActive(bool active) {++changes;m_bModifierActive=active;}
    const NiRTTI* GetRTTI() const override { return type; }
};
const NiRTTI NiPSysModifier::ms_RTTI("base",nullptr);
struct NiPSysEmitter { static const NiRTTI ms_RTTI; };
const NiRTTI NiPSysEmitter::ms_RTTI("emitter",&NiPSysModifier::ms_RTTI);
struct NiFixedString { const char* m_kHandle=nullptr; };
struct NiGlobalStringTable {
    static inline const char* ms_pcEmptyString=nullptr;
    static inline int inc,dec;
    static void IncRefCount(const char*) { ++inc; }
    static void DecRefCount(const char*) { ++dec; }
};
struct NiParticleSystem : NiObjectNET {
    static const NiRTTI ms_kRTTI;
    NiPSysModifier* mod=nullptr;
    unsigned queries=0;
    const NiRTTI* GetRTTI() const override {return &ms_kRTTI;}
    NiPSysModifier* GetModifier(NiFixedString s) {++queries;return s.m_kHandle ? mod : nullptr;}
};
const NiRTTI NiParticleSystem::ms_kRTTI("psys",nullptr);
struct NiFloatData {};
template<class Data> struct TestStream {
    unsigned m_uiNifFileVersion;
    Data data;
    int ids=0,loaded=0;
    void ReadLinkID() { ++ids; }
    Data* GetLoadedObject() { ++loaded; return &data; }
};
#ifndef TEST_PARTICLE_DATA
#define TEST_PARTICLE_DATA NiFloatData
#endif
using NiStream=TestStream<TEST_PARTICLE_DATA>;
struct NiUpdateData { float GetTime() {return 3.5f;} };
struct NiViewerStringsArray { int count=0; const char* title=nullptr; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* title) {return title;}
void AppendViewerString(NiViewerStringsArray& a,const char* title) {++a.count;a.title=title;}
struct NiInterpolator : NiObject {
    int calls=0; bool always=false,ok=true; float last=0; NiObjectNET* obj=nullptr;
    bool AlwaysUpdate() const {return always;}
    bool IsFloatValueSupported() {return true;}
    virtual bool IsBoolValueSupported() {return false;}
    virtual bool UpdateBool(float,NiObjectNET*,bool&) {return false;}
    bool UpdateFloat(float time,NiObjectNET* target,float& out) {
        ++calls;last=time;obj=target;out=.75f;return ok;
    }
};
struct NiFloatInterpolator : NiInterpolator {
    static const NiRTTI ms_RTTI;
    float value=0;
    NiFloatData* data=nullptr;
    explicit NiFloatInterpolator(float f):value(f){}
    explicit NiFloatInterpolator(NiFloatData* p):data(p){}
    void SetFloatValue(float f) {value=f;}
    const NiRTTI* GetRTTI() const override {return &ms_RTTI;}
};
const NiRTTI NiFloatInterpolator::ms_RTTI("interp",nullptr);
struct NiBlendInterpolator {virtual ~NiBlendInterpolator()=default;};
struct NiBlendFloatInterpolator : NiBlendInterpolator {
    bool manager; float threshold; unsigned char size;
    NiBlendFloatInterpolator(bool m,float t,unsigned char n):manager(m),threshold(t),size(n){}
};
struct NiSingleInterpController : NiObject {
    unsigned m_uiObjectFlags=0;
    float m_fScaledTime=0;
    NiObjectNET* m_pkTarget=nullptr;
    bool skip=false;
    char padding[0x34-17];
    struct Pointer {
        NiInterpolator* m_pObject=nullptr;
        void operator=(NiInterpolator* p) {m_pObject=p;}
    } m_spInterpolator;
    bool DontDoUpdate(float time) {m_fScaledTime=time;return skip;}
    void CopyMemberData(NiSingleInterpController* dest,CloningProcess& p) {
        ++p.copies; dest->m_spInterpolator=m_spInterpolator;
    }
    virtual void LoadBinary(NiStream&) {}
    virtual void LinkObject(NiStream&) {}
    virtual void Update(NiUpdateData&) = 0;
    virtual void GetViewerStrings(NiViewerStringsArray*) {}
    virtual NiInterpolator* GetInterpolatorAtIndex(unsigned short)=0;
    virtual void SetInterpolatorForTarget(NiInterpolator*,unsigned short)=0;
    virtual NiBlendInterpolator* GetBlendInterpolator(unsigned short,bool,bool,float,unsigned char)=0;
    virtual bool ControlsTransform(NiInterpolator*,unsigned short) const=0;
    virtual bool TargetIsRequired(NiObjectNET*) const=0;
};
struct NiPSysModifierCtlr : NiSingleInterpController {
    static const NiRTTI ms_RTTI;
    NiFixedString m_kModifierName;
    NiPSysModifier* m_pkModifier;
    bool TargetIsRequired(NiObjectNET*) const override;
    void CopyMemberData(NiPSysModifierCtlr*,CloningProcess&);
};
const NiRTTI NiPSysModifierCtlr::ms_RTTI("mod ctlr",nullptr);
const float NiInterpController_INVALID_TIME=-std::numeric_limits<float>::max();
'''

EXERCISE = r'''
void exercise(NiObject* (*factory)(),const char* title,const NiRTTI& expected,int off,bool air,bool square)
{
    NiMemObject::fail=true;
    assert(!factory());
    NiMemObject::fail=false;
    auto* p=static_cast<NiPSysModifierFloatCtlr*>(factory());
    assert(p && !p->m_pkModifier && !p->m_kModifierName.m_kHandle);
    assert(!strcmp(p->GetRTTI()->m_pcName,title));
    assert(p->GetRTTI()->m_pkBaseRTTI==&NiPSysModifierFloatCtlr::ms_RTTI);
    NiPSysModifier mod{};
    NiParticleSystem system;
    system.mod=&mod;
    NiRTTI derived("child",&expected);
    mod.type=&derived;
    p->m_pkTarget=&system;
    assert(!p->TargetIsRequired(&system));
    p->m_kModifierName.m_kHandle="test";
    assert(p->TargetIsRequired(&system) && !p->TargetIsRequired(nullptr));
    mod.type=&NiPSysModifier::ms_RTTI;
    assert(!p->TargetIsRequired(&system));
    mod.type=&expected;
    assert(p->TargetIsRequired(&system));
    p->m_pkModifier=&mod;
    float values[]={-1.0f, -0.f, 2.f, std::numeric_limits<float>::quiet_NaN(), .375f};
    for(float v:values) {
        memset(mod.bytes,0x5a,sizeof(mod.bytes));
        char after[sizeof mod.bytes];
        memcpy(after,mod.bytes,sizeof(after));
        float want=air?(v<0?0.f:v>1?1.f:v):v;
        memcpy(after+off-8,&want,sizeof want);
        if(square) {
            float sq=v*v;
            memcpy(after+0x2c-8,&sq,sizeof sq);
        }
        p->SetTargetVal61(v);
        assert(!memcmp(after,mod.bytes,sizeof after));
        float actual;
        p->GetValue(&actual);
        assert(!memcmp(&actual,&want,4));
    }
    auto* pose=static_cast<NiFloatInterpolator*>(p->GetInterpolatorAtIndex(0));
    assert(pose->value==.375f && p->ControlsTransform(pose,0));
    p->SetTargetVal61(.5f);
    p->SetInterpolatorForTarget(pose,0);
    assert(pose->value==.5f);
    p->m_spInterpolator=pose;
    NiUpdateData upd;
    p->skip=true;
    p->Update(upd);
    assert(!pose->calls);
    pose->always=true; pose->ok=false;
    p->Update(upd);
    float out;
    p->GetValue(&out);
    assert(out==.5f && pose->calls==1 && pose->last==3.5f);
    pose->always=false; pose->ok=true;
    p->m_uiObjectFlags=0x20;
    p->Update(upd);
    p->GetValue(&out);
    assert(out==.75f && pose->calls==2 && pose->obj==&system && pose->last==NiInterpController_INVALID_TIME);
    CloningProcess process;
    int prev=NiGlobalStringTable::inc;
    auto* other=static_cast<NiPSysModifierFloatCtlr*>(p->MakeClone(process));
    assert(other && other!=p && other->GetRTTI()==p->GetRTTI() && process.copies==1);
    assert(other->m_kModifierName.m_kHandle==p->m_kModifierName.m_kHandle && !other->m_pkModifier);
    assert(other->m_spInterpolator.m_pObject==pose && NiGlobalStringTable::inc==prev+1);
    p->CopyMemberData(other,process);
    assert(process.copies==2 && NiGlobalStringTable::inc==prev+1);
    delete other;
    NiViewerStringsArray viewer;
    p->GetViewerStrings(&viewer);
    assert(viewer.count==2 && !strcmp(viewer.title,title));
    auto* blend=static_cast<NiBlendFloatInterpolator*>(p->GetBlendInterpolator(0,true,false,.625f,7));
    assert(blend->manager && blend->threshold==.625f && blend->size==7);
    delete blend;
    NiStream modern{0x0a010068},old{0x0a010067};
    p->LoadBinary(modern); p->LinkObject(modern);
    assert(!modern.ids && !modern.loaded && p->m_spInterpolator.m_pObject==pose);
    p->LoadBinary(old); p->LinkObject(old);
    assert(old.ids==1 && old.loaded==1);
    auto* linked=static_cast<NiFloatInterpolator*>(p->m_spInterpolator.m_pObject);
    assert(linked && linked->data==&old.data);
    delete linked;
    delete pose;
    delete p;
}
'''


def run():
    root = Path(__file__).parent / 'x64'
    header = source('include/NiPSysModifierFloatCtlr.h')
    impl = (root / 'fnv_win32_particle_float.inl').read_text()
    helpers = (root / 'fnv_win32_particle_float.h').read_text()
    records = source('src/generated/global_object_initializers_o2.cpp')
    assert len(ROWS) == len(CHILDREN) == 18
    cases = []
    for addr, _, _, kind, offset, _ in ROWS:
        cls, fn, _ = LOADERS[addr]
        cases.append(f'exercise({target(addr, fn)}, "{cls}", FnvParticleFloat::{kind}(), '
                     f'{offset}, {int(kind=="Air")}, {int(cls=="NiPSysFieldMaxDistanceCtlr")});')
    check('particle_float', '\n'.join([
        FIXTURE, method(records, 'namespace FnvParticleTypes\n'),
        method(source(PARTICLE + 'nipsysmodifierctlr.cpp'), 'bool NiPSysModifierCtlr::TargetIsRequired('),
        header[header.index('class NiPSysModifierFloatCtlr :'):],
        helpers[helpers.index('namespace FnvParticleFloat'):],
        impl[impl.index('namespace FnvParticleFloat'):],
        *(source(path).split('\n', 1)[1] for path in CHILDREN),
        EXERCISE, 'int main() {', *cases, '}']))


if __name__ == '__main__':
    run()
