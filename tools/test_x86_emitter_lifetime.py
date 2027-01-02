"""Exercise PC emitter timing and particle age storage at isolated boundaries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_targets import PARTICLE


def run():
    text = source(PARTICLE + 'nipsysemitterctlr.cpp')
    check('emitter_lifetime', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#include <cstring>
#include <new>
#include "fnv_native_allocator.h"
static unsigned released=0;
static void* lastFree=nullptr;
static void noteFree(void* p) {
    lastFree=p;
    if(p) ++released;
    _NiFree_00aa10f0(p);
}
#define _NiFree_00aa10f0 noteFree

struct NiTPrimitiveSet_float_ {
    float* m_pBase;
    unsigned m_uiElementCount,m_uiAllocatedCapacity;
};
struct NiPSysEmitter {
    float m_fLifeSpan=5, time=0;
    unsigned calls=0,count=0;
    const float* data=nullptr;
    void vf41(float t,unsigned short n,const float* p){++calls;time=t;count=n;data=p;}
};
struct NiFixedString {const char* name; NiFixedString(const char* n=nullptr):name(n){}};
struct NiParticleSystem {float m_fLastTime=10;};
struct NiUpdateData {float fTime;};
struct NiBoolData {unsigned m_uiNumKeys,m_eType; unsigned char m_ucKeySize; void* m_pkKeys;};
struct NiInterpolator {
    const int* type=nullptr;
    bool IsKindOfType(const int* test) const {return type==test;}
};
struct NiBlendInterpolator : NiInterpolator {
    NiInterpolator* channel;
    unsigned char index;
    float at;
    void NormalizeWeights(){}
    unsigned char FindHighestWeightIndex(){return index;}
    float GetEvaluationTime(unsigned char i){assert(i==index);return at;}
};
struct NiBlendFloatInterpolator : NiBlendInterpolator {static inline int ms_RTTI;};
struct NiBlendBoolInterpolator : NiBlendInterpolator {static inline int ms_RTTI;};
struct NiBoolInterpolator : NiInterpolator {
    struct {NiBoolData* m_pObject=nullptr;} m_spBoolData;
    bool enabled=true;
    float sample=-1;
    void UpdateBool(float t,NiParticleSystem*,bool& out){sample=t;out=enabled;}
    bool ChannelPosed(int) const {return !m_spBoolData.m_pObject;}
};
struct NiFloatInterpolator : NiInterpolator {
    float rate=4,sample=-1;
    bool posed=true,ok=true;
    float keys[2]={0,2};
    bool UpdateFloat(float t,NiParticleSystem*,float& out){sample=t;out=rate;return ok;}
    bool ChannelPosed(int) const {return posed;}
    unsigned GetColorKeyCount(int){return 2;}
    unsigned ChannelType(int){return 0;}
    unsigned char GetColorKeySize(int){return sizeof(float);}
    float* GetChannelKeys(int){return keys;}
};
static NiBoolInterpolator* EmitterActiveInterpolator(NiInterpolator* i){
    return static_cast<NiBoolInterpolator*>(i);
}
static NiFloatInterpolator* FnvBirthRate(NiInterpolator* i){
    if(i->type==&NiBlendFloatInterpolator::ms_RTTI)
        i=static_cast<NiBlendFloatInterpolator*>(i)->channel;
    return static_cast<NiFloatInterpolator*>(i);
}
struct NiAnimationKey {float time;bool value;};
static bool NiBoolKey_GenInterp(float t,const NiAnimationKey* keys,unsigned,unsigned n,
                                unsigned* index,unsigned char stride){
    assert(n && stride==sizeof(NiAnimationKey));
    *index=0;
    while(*index+1<n && keys[*index+1].time<=t)++*index;
    return keys[*index].value;
}
const float NiInterpController_INVALID_TIME=-FLT_MAX;
struct NiPSysEmitterCtlr {
    enum { MANAGERCONTROLLED_MASK=32 };
    unsigned m_uiObjectFlags=0;
    float m_fLastTime=0,m_fScaledTime=0,m_fLoKeyTime=0,m_fHiKeyTime=2;
    NiFixedString m_kModifierName;
    NiParticleSystem* m_pkTarget=nullptr;
    NiPSysEmitter* m_pkModifier;
    struct {NiInterpolator* m_pObject=nullptr;} m_spInterpolator,m_spEmitterActiveInterpolator;
    NiInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;
    bool m_bLastActive;
    NiTPrimitiveSet_float_ m_kParticleAges;
    bool skip=false;
    bool DontDoUpdate(float){return skip;}
    NiPSysEmitterCtlr();
    NiPSysEmitterCtlr(const char*) throw();
    ~NiPSysEmitterCtlr();
    void Update(NiUpdateData&);
    void EmitParticles(float,float,float,float,float,float);
    void AppendParticleAge(float);
};
''',
        text[text.index('struct ActiveKey\n'):text.index('// Updates the particle controller time')],
        next(s for s in text.splitlines() if s.startswith('unsigned short DAT_011ae75c =')),
        *(method(text, s) for s in (
            'static void ResizeParticleAges(', 'void NiPSysEmitterCtlr::AppendParticleAge(',
            'NiPSysEmitterCtlr::NiPSysEmitterCtlr()', 'NiPSysEmitterCtlr::NiPSysEmitterCtlr(const char*',
            'NiPSysEmitterCtlr::~NiPSysEmitterCtlr()', 'void NiPSysEmitterCtlr::EmitParticles(',
            'void NiPSysEmitterCtlr::Update(')),
        r'''
int main(){
    { NiPSysEmitterCtlr def;
      assert(!def.m_kParticleAges.m_pBase && !def.m_pkModifier && !def.m_bLastActive);
      assert(def.m_fLastScaledTime==-FLT_MAX); }
    NiPSysEmitter emitter;
    NiParticleSystem system;
    NiFloatInterpolator rate;
    NiBoolInterpolator active;
    NiUpdateData data{1};
    unsigned before;
    void* ages;
    {
        NiPSysEmitterCtlr c("smoke");
        assert(!c.m_pkLastBirthRateInterpolator && !strcmp(c.m_kModifierName.name,"smoke"));
        c.m_fLastTime=2; c.m_fLastScaledTime=1;
        c.Update(data);
        assert(c.m_fLastScaledTime==-FLT_MAX);
        c.m_pkTarget=&system;
        c.m_pkModifier=&emitter;
        c.m_spInterpolator.m_pObject=&rate;
        c.m_spEmitterActiveInterpolator.m_pObject=&active;
        c.m_fLastTime=0; c.m_fLastScaledTime=0; c.m_fScaledTime=1;
        c.Update(data);
        assert(c.m_pkLastBirthRateInterpolator==&rate && c.m_fLastScaledTime==1);
        assert(emitter.calls==1 && emitter.count==4 && emitter.time==11);
        for(int i=0;i<4;++i)assert(emitter.data[i]==.75f-.25f*i);
        auto& a=c.m_kParticleAges;
        assert(a.m_uiElementCount==4 && a.m_uiAllocatedCapacity==4);
        active.enabled=false;
        c.m_fScaledTime=1.5f;
        c.Update(data);
        assert(c.m_fLastScaledTime==1 && emitter.calls==1);
        active.enabled=true;
        c.m_fScaledTime=.5f; c.Update(data);
        assert(emitter.calls==2 && emitter.time==10.5f && emitter.count==2);
        assert(a.m_uiElementCount==4 && a.m_uiAllocatedCapacity==2);
        rate.posed=false;
        c.m_fLastScaledTime=1.5f; c.Update(data);
        assert(emitter.calls==4 && emitter.time==11 && rate.sample==.25f);
        rate.posed=true;
        c.m_uiObjectFlags=32;
        NiFloatInterpolator next;
        NiBlendFloatInterpolator blend;
        blend.type=&NiBlendFloatInterpolator::ms_RTTI;
        blend.channel=&next; blend.index=0; blend.at=.75f;
        c.m_spInterpolator.m_pObject=&blend;
        c.Update(data);
        assert(c.m_pkLastBirthRateInterpolator==&next && c.m_bLastActive);
        assert(active.sample==.75f && c.m_fLastScaledTime==.75f && emitter.calls==4);
        blend.at=1.25f; c.Update(data);
        assert(emitter.count==2 && emitter.calls==5 && emitter.time==10.5f);
        data.fTime=8; c.m_uiObjectFlags=0; c.skip=true; c.Update(data);
        assert(c.m_fLastTime==8 && emitter.calls==5);
        c.EmitParticles(6,1,0,0,1,0);
        c.EmitParticles(6,1,0,1,1,1);
        c.EmitParticles(6,1,0,1,2,1);
        c.EmitParticles(6,2,1,0,1,1);
        assert(emitter.calls==5);
        c.EmitParticles(7,1,0,0,1,32);
        assert(emitter.calls==6 && emitter.count==15 && emitter.time==7);
        assert(a.m_uiElementCount==16 && a.m_uiAllocatedCapacity==15);
        for(int i=0;i<15;++i)assert(emitter.data[i]==1-(i+1)/32.f);
        ages=a.m_pBase; before=released;
        DAT_011ae75c=0;
        c.EmitParticles(9,1,0,0,1,4);
        assert(emitter.calls==7 && !emitter.count && emitter.data==ages && !a.m_uiAllocatedCapacity);
        assert(released==before);
    }
    assert(lastFree==ages && released==before+1);
}
''']), native_allocator=True)


if __name__ == '__main__':
    run()
