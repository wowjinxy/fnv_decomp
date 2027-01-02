"""Exercise Win32 emitter stream, channel and script paths without game startup."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_targets import PARTICLE


def run():
    emitter = source(PARTICLE + 'nipsysemitterctlr.cpp')
    scripts = source('src/fallout_shared/tesscriptfunctions.cpp')
    check('particle_limits', '\n'.join([
        r'''
#include <cassert>
struct ScriptParameter; struct Script; struct ScriptLocals; struct TESObjectREFR;
static unsigned int input;
static bool parsed;
static bool ExtractArgs(const ScriptParameter*, const char*, unsigned int*, TESObjectREFR*,
                        TESObjectREFR*, Script*, ScriptLocals*, unsigned int* value) {
    *value=input;
    return parsed;
}
''',
        next(l for l in emitter.splitlines() if l.startswith('unsigned short DAT_011ae75c =')),
        next(l for l in scripts.splitlines() if l.startswith('unsigned short DAT_011afa9c =')),
        method(scripts, 'void NiPSysEmitterCtlr_SetParticlesLimit('),
        method(scripts, 'void BSPSysMultiTargetEmitterCtlr_SetMaxParticlesPerEmitter('),
        method(scripts, 'bool Cmd_SetEmitterParticleMax_Execute('),
        method(scripts, 'bool Cmd_SetMPSParticleMax_Execute('),
        r'''
int main() {
    assert(DAT_011ae75c==15 && DAT_011afa9c==100);
    double result=42;
    unsigned int offset=7;
    for(unsigned j=0;j<2;++j) {
        auto command=j?Cmd_SetEmitterParticleMax_Execute:Cmd_SetMPSParticleMax_Execute;
        unsigned short& own=j?DAT_011ae75c:DAT_011afa9c;
        unsigned short& other=j?DAT_011afa9c:DAT_011ae75c;
        unsigned short saved=other;
        auto call=[&](){return command(nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,result,offset);};
        parsed=false;
        unsigned short start=own;
        assert(!call() && own==start);
        parsed=true;
        for(input=0;input<=65535;++input) {
            assert(call() && own==input && other==saved);
        }
        assert(!call() && own==65535);
        input=~0u;
        assert(!call() && own==65535 && other==saved && result==42 && offset==7);
    }
}
''']))
    # Only the surroundings are instrumented: the methods under test are
    # taken from the exact generated translation unit.
    ptr = source('include/NiPointer.h')
    check('emitter_slots', '\n'.join([
        r'''
#include <cassert>
#include <cfloat>
#include <new>
#include <cstring>
struct NiRTTI { const NiRTTI* parent; const char* m_pcName; };
struct NiObject {};
struct NiViewerStringsArray { int count=0; };
static const char* NiViewerStrings_NiGetViewerString_Title(const char* name) {return name;}
static void AppendViewerString(NiViewerStringsArray& v,const char* s) {
    assert(v.count++==1 && !strcmp(s,"NiPSysEmitterCtlr"));
}
struct NiStream { unsigned calls=0; NiObject* linked=nullptr;
    void SaveLinkID(NiObject* p) {assert(calls++==1);linked=p;}
};
static int events=0;
struct NiInterpolator: NiObject {
    int refs=0,times=0;
    const NiRTTI* type=nullptr;
    NiObject* compared=nullptr;
    bool equality=true;
    float lo=0,hi=0;
    void IncRefCount(){++refs;}
    void DecRefCount(){assert(refs>0);--refs;}
    void GetInterpolatorTimeRange(float& a,float& b){++times; a=lo;b=hi;}
    void SetActiveTimeRange(float a,float b){assert(events++==1);lo=a;hi=b;}
    bool RegisterStreamables(NiStream& stream){assert(stream.calls++==1);return false;}
    void GetViewerStrings(NiViewerStringsArray* strings){assert(strings->count++==2);}
    bool IsEqual(NiObject* obj){compared=obj;return equality;}
    bool IsKindOfType(const NiRTTI* t){for(auto p=type;p;p=p->parent)if(p==t)return true;return false;}
};
struct NiFloatInterpolator : NiInterpolator {static inline NiRTTI ms_RTTI{};};
struct NiBoolInterpolator : NiInterpolator {static inline NiRTTI ms_RTTI{};};
struct NiBlendFloatInterpolator : NiInterpolator {static inline NiRTTI ms_RTTI{};};
struct NiBlendBoolInterpolator : NiInterpolator {static inline NiRTTI ms_RTTI{};};
#define FNV64_NIPOINTER_EXCEPTION_SPEC
template<class T> struct NiPointer {
    T* m_pObject=nullptr;
    T* operator->(){return m_pObject;}
    NiPointer& operator=(T*);
};
''',
        method(ptr, 'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)'),
        r'''
struct NiTimeController: NiObject {
    static constexpr int MANAGERCONTROLLED_MASK=32;
    unsigned m_uiObjectFlags=0;
    float m_fLoKeyTime=0,m_fHiKeyTime=0;
    void Stop(){++events;}
};
struct NiSingleInterpController: NiTimeController {
    NiPointer<NiInterpolator> m_spInterpolator;
    void SetActiveTimeRange(float,float){assert(events++==0);}
};
struct NiPSysModifierCtlr: NiSingleInterpController {
    bool parent=true;
    bool IsEqual(NiObject*) const {return parent;}
    bool RegisterStreamables(NiStream& stream){assert(stream.calls++==0);return parent;}
    void SaveBinary(NiStream& stream){assert(stream.calls++==0);}
    void GetViewerStrings(NiViewerStringsArray* v){assert(v->count++==0);}
};
struct NiPSysEmitterCtlr: NiPSysModifierCtlr {
    static inline NiRTTI ms_RTTI{nullptr,"NiPSysEmitterCtlr"};
    NiPointer<NiInterpolator> m_spEmitterActiveInterpolator;
    float m_fLastScaledTime=1;
    void Stop();
    NiInterpolator* GetInterpolator(unsigned short) const;
    void SetInterpolator(NiInterpolator*,unsigned short);
    void AdvanceControllerTime();
    void SetActiveTimeRange(float,float);
    bool ControlsTransform(NiInterpolator*,unsigned short) const;
    bool RegisterStreamables(NiStream&);
    void SaveBinary(NiStream&);
    bool IsEqual(NiObject*) const;
    void GetViewerStrings(NiViewerStringsArray*);
};
''',
        *(method(emitter, sig) for sig in (
            'void NiPSysEmitterCtlr::Stop(', 'NiInterpolator* NiPSysEmitterCtlr::GetInterpolator(',
            'void NiPSysEmitterCtlr::SetInterpolator(', 'void NiPSysEmitterCtlr::AdvanceControllerTime(',
            'void NiPSysEmitterCtlr::SetActiveTimeRange(', 'bool NiPSysEmitterCtlr::ControlsTransform(',
            'bool NiPSysEmitterCtlr::RegisterStreamables(', 'void NiPSysEmitterCtlr::SaveBinary(',
            'bool NiPSysEmitterCtlr::IsEqual(', 'void NiPSysEmitterCtlr::GetViewerStrings(')),
        r'''
int main(){
    NiPSysEmitterCtlr c,d;
    NiInterpolator a,b,r;
    assert(c.IsEqual(&d));
    c.m_uiObjectFlags=32;
    c.AdvanceControllerTime();
    assert(c.m_fLoKeyTime==0 && c.m_fHiKeyTime==0);
    c.SetInterpolator(&a,0xffff);
    assert(!c.GetInterpolator(2) && !a.refs);
    c.SetInterpolator(&r,0);
    c.SetInterpolator(&a,1);
    c.SetInterpolator(&a,1);
    assert(r.refs==1 && a.refs==1 && c.GetInterpolator(0)==&r && c.GetInterpolator(1)==&a);
    assert(!c.IsEqual(&d) && !d.IsEqual(&c));
    d.SetInterpolator(&b,1);
    c.parent=false;
    NiStream s;
    assert(!c.RegisterStreamables(s) && s.calls==1);
    assert(!c.IsEqual(&d) && !b.compared);
    c.parent=true;
    assert(c.IsEqual(&d) && b.compared==&a && !a.compared);
    b.equality=false;
    assert(!c.IsEqual(&d));
    s={};
    assert(c.RegisterStreamables(s) && s.calls==2);
    s={}; c.SaveBinary(s);
    assert(s.calls==2 && s.linked==&a);
    NiViewerStringsArray v;
    c.GetViewerStrings(&v);
    assert(v.count==3);
    c.SetActiveTimeRange(-3,5);
    assert(events==2 && a.lo==-3 && a.hi==5);
    r.lo=1; r.hi=2; c.m_uiObjectFlags=0;
    c.AdvanceControllerTime();
    assert(r.times==1 && a.times==1 && c.m_fLoKeyTime==-3 && c.m_fHiKeyTime==5);
    r.lo=-7; r.hi=8;
    c.AdvanceControllerTime();
    assert(c.m_fLoKeyTime==-7 && c.m_fHiKeyTime==8);
    c.Stop();
    assert(c.m_fLastScaledTime==-FLT_MAX && events==3);
    const NiRTTI* types[]={&NiFloatInterpolator::ms_RTTI,&NiBoolInterpolator::ms_RTTI,
                           &NiBlendFloatInterpolator::ms_RTTI,&NiBlendBoolInterpolator::ms_RTTI};
    for(int i=0;i<4;++i){
        NiRTTI derived{types[i],nullptr};
        a.type=&derived;
        assert(c.ControlsTransform(&a,i%2) && !c.ControlsTransform(&a,1-i%2));
        assert(!c.ControlsTransform(&a,2) && !c.ControlsTransform(nullptr,i%2));
    }
    c.SetInterpolator(&b,1);
    assert(a.refs==0 && b.refs==2);
    c.SetInterpolator(nullptr,1);
    s={}; c.SaveBinary(s);
    assert(s.calls==2 && !s.linked);
    s={}; assert(c.RegisterStreamables(s) && s.calls==1);
    c.SetInterpolator(nullptr,0);
    d.SetInterpolator(nullptr,1);
    assert(!r.refs && !a.refs && !b.refs);
}
''']))


if __name__ == '__main__':
    run()
