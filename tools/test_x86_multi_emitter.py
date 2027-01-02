"""Check PC multi-emitter control flow at isolated stream, scene and rate boundaries."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_targets import PARTICLE


def run():
    native = ROOT / 'tools/x64'
    life = (native / 'fnv_win32_multi_emitter.inl').read_text()
    emit = (native / 'fnv_win32_multi_emission.inl').read_text()
    parent = source(PARTICLE + 'nipsysemitterctlr.cpp')
    check('multi_emitter', '\n'.join([
        FIXTURE,
        *(method(parent, s) for s in (
            'static void ResizeParticleAges(', 'void NiPSysEmitterCtlr::AppendParticleAge(',
            'NiPSysEmitterCtlr::NiPSysEmitterCtlr()', 'NiPSysEmitterCtlr::NiPSysEmitterCtlr(const char*',
            'NiPSysEmitterCtlr::~NiPSysEmitterCtlr()')),
        life[life.index('const NiRTTI BSPSysMultiTargetEmitterCtlr::ms_RTTI'):],
        emit[emit.index('// @fnv 0x00c5c470'):],
        TEST,
    ]), native_allocator=True)


FIXTURE = r'''
#include <cassert>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <new>
#include "fnv_native_allocator.h"
#include "NiTListItem.h"
#include "NiMemObject.h"
struct NiObject : NiMemObject { virtual ~NiObject() = default; };
struct NiRTTI {const char* m_pcName; const NiRTTI* base;
    NiRTTI(const char* n,const NiRTTI* b):m_pcName(n),base(b){}};
struct NiAVObject {
    enum {APP_CULLED=1};
    unsigned m_uFlags=0;
    struct {float m_fScale=1;} m_kLocal;
};
class BSMasterParticleSystem : public NiObject {
public:
    struct Entry {NiAVObject* m_pObject;};
    using Cell=NiTListItem<Entry>;
    struct {Cell* m_pkHead=nullptr;} emitters;
    Cell* cursor=nullptr;
    unsigned short activeCount=0;
    NiAVObject* NextEmitter();
};
struct NiPSysVolumeEmitter {
    float m_fScale=77,time=0;
    NiAVObject* m_pkEmitterObj=nullptr;
    unsigned count=0,sets=0,steps=0;
    NiAVObject* seen[16]{};
    void vf43(NiAVObject* obj){m_pkEmitterObj=obj; ++sets;}
    void vf41(float t,unsigned short n,const float* ages){
        assert(count<16 && ages && m_pkEmitterObj && m_pkEmitterObj->m_kLocal.m_fScale==m_fScale);
        seen[count++]=m_pkEmitterObj; time=t; steps=n;
    }
};
struct NiParticleSystem {float m_fLastTime=10;};
struct NiUpdateData {float fTime;};
struct NiFloatInterpolator {
    float rate=4; bool ok=true;
    bool UpdateFloat(float t,NiParticleSystem* target,float& value){
        assert(t==0 && target); value=rate; return ok;
    }
};
NiFloatInterpolator* FnvBirthRate(NiFloatInterpolator* rate){return rate;}
unsigned short DAT_011afa9c=100;
struct NiViewerStringsArray {unsigned size=0;};
void AppendViewerString(NiViewerStringsArray& strings,const char*){++strings.size;}
const char* NiViewerStrings_NiGetViewerString_Title(const char* s){return s;}
const char* NiGetViewerString_00a7d5a0(const char* s,void*){return s;}
const char* NiGetViewerString_00a7d490(const char* s,unsigned short){return s;}
struct CloneMap {
    NiObject* key[2]; NiObject* value[2];
    bool GetAt(NiObject* k,NiObject*& v){
        for(int i=0;i<2;++i) if(k==key[i]){v=value[i];return true;}
        return false;
    }
};
struct CloningProcess {CloneMap* m_pCloneMap;};
struct Stream {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned short data=0;
    unsigned m_pfnRead(Stream* p,void* s,unsigned n,unsigned* w,unsigned k){
        assert(p==this && n==2 && *w==2 && k==1); memcpy(s,&data,2);return n;
    }
    unsigned m_pfnWrite(Stream* p,const void* s,unsigned n,unsigned* w,unsigned k){
        assert(p==this && n==2 && *w==2 && k==1); memcpy(&data,s,2);return n;
    }
};
struct NiStream {
    Stream *m_pkIstr,*m_pkOstr; NiObject* obj;
    NiObject* DeserializeObject(){return obj;}
    void SaveLinkID(NiObject* n){obj=n;}
};
struct NiTPrimitiveSet_float_ { float* m_pBase; unsigned m_uiElementCount,m_uiAllocatedCapacity; };
using NiFixedString=const char*;
struct NiPSysEmitterCtlr : NiObject {
    static inline NiRTTI ms_RTTI{"NiPSysEmitterCtlr",nullptr};
    enum {ACTIVE_MASK=8,FORCEUDPATE_MASK=128};
    unsigned m_uiObjectFlags=8;
    float m_fLastTime=0,m_fScaledTime=0,m_fStartTime=-FLT_MAX,m_fHiKeyTime=2;
    float m_fFrequency=1,m_fWeightedLastTime=0,m_fPhase=0;
    NiFixedString m_kModifierName;
    NiParticleSystem* m_pkTarget=nullptr;
    NiPSysVolumeEmitter* m_pkModifier;
    struct {NiFloatInterpolator* m_pObject=nullptr;} m_spInterpolator;
    NiFloatInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;
    bool m_bLastActive;
    NiTPrimitiveSet_float_ m_kParticleAges;
    NiPSysEmitterCtlr();
    NiPSysEmitterCtlr(const char*) throw();
    virtual ~NiPSysEmitterCtlr();
    virtual const NiRTTI* GetRTTI() const=0;
    virtual NiObject* MakeClone(CloningProcess&)=0;
    virtual void LoadBinary(NiStream&){}
    virtual void LinkObject(NiStream&){}
    virtual bool RegisterStreamables(NiStream&){return true;}
    virtual void SaveBinary(NiStream&){}
    virtual bool IsEqual(NiObject* p) const{return p!=nullptr;}
    virtual void GetViewerStrings(NiViewerStringsArray*){}
    virtual void ProcessClone(CloningProcess&){}
    virtual void Update(NiUpdateData&)=0;
    void CopyMemberData(NiPSysEmitterCtlr* p,CloningProcess& process){
        process.m_pCloneMap->key[0]=this; process.m_pCloneMap->value[0]=p;
    }
    void AppendParticleAge(float);
};
''' + source('include/BSPSysMultiTargetEmitterCtlr.h').split('#include "NiPSysEmitterCtlr.h"')[1]

TEST = r'''
int main(){
    using C=BSPSysMultiTargetEmitterCtlr;
    BSMasterParticleSystem master,other;
    NiAVObject a,b,hidden,saved;
    a.m_kLocal.m_fScale=2; b.m_kLocal.m_fScale=4; hidden.m_uFlags=1;
    BSMasterParticleSystem::Cell row[4]={{row+1,nullptr,{nullptr}},{row+2,row,{&hidden}},
        {row+3,row+1,{&a}},{nullptr,row+2,{&b}}};
    master.emitters.m_pkHead=master.cursor=row;
    C c("dust",&master,2);
    assert(c.m_pkMaster==&master && c.m_usMaxFullEmitters==2);
    auto* tmp=static_cast<C*>(BSPSysMultiTargetEmitterCtlr_CreateObject());
    assert(tmp && !tmp->m_pkMaster && !tmp->m_usMaxFullEmitters && tmp->GetRTTI()==&C::ms_RTTI);
    Stream io;
    NiStream stream{&io,&io,&other};
    tmp->LoadBinary(stream);
    assert(tmp->m_usMaxFullEmitters==1 && tmp->m_pkMaster==&other);
    c.SaveBinary(stream);
    assert(io.data==2 && stream.obj==&master);
    tmp->LoadBinary(stream);
    assert(io.m_uiAbsoluteCurrentPos==6 && tmp->IsEqual(&c));
    tmp->m_pkMaster=&other; assert(!tmp->IsEqual(&c));
    tmp->m_pkMaster=&master; tmp->m_usMaxFullEmitters=4; assert(!tmp->IsEqual(&c));
    delete tmp;
    CloneMap map{{nullptr,&master},{nullptr,&other}};
    CloningProcess process{&map};
    auto* clone=static_cast<C*>(c.MakeClone(process));
    assert(!clone->m_pkMaster && clone->m_usMaxFullEmitters==2);
    c.ProcessClone(process); assert(clone->m_pkMaster==&other);
    map.key[1]=nullptr; c.ProcessClone(process);
    assert(reinterpret_cast<void*>(clone->m_pkMaster)==clone);
    delete clone;
    NiPSysVolumeEmitter e;
    e.m_pkEmitterObj=&saved;
    NiParticleSystem target;
    NiFloatInterpolator rate;
    NiUpdateData update{5};
    c.m_fLastScaledTime=1.75f; c.m_fWeightedLastTime=.25f;
    c.Update(update);
    assert(c.m_fLastTime==5 && c.m_fLastScaledTime==1.75f && c.m_fStartTime==-FLT_MAX);
    c.m_pkModifier=&e; c.m_pkTarget=&target; c.m_spInterpolator.m_pObject=&rate;
    master.activeCount=2;
    c.Update(update); assert(!e.count);
    c.m_uiObjectFlags|=128; c.Update(update);
    assert(c.m_fStartTime==5 && c.m_fLastScaledTime==.25f);
    assert(e.count==2 && e.seen[0]==&a && e.seen[1]==&b && e.time==10.5f && e.steps==1);
    assert(master.cursor==row && e.m_fScale==77 && e.m_pkEmitterObj==&saved);
    c.m_fLastScaledTime=c.m_fWeightedLastTime=.5f;
    c.Update(update); assert(e.time==12 && e.steps==6 && e.count==4);
    rate.ok=false; c.m_fWeightedLastTime=-.25f; c.Update(update);
    assert(c.m_fLastScaledTime==1.75f && e.count==4);
    c.m_spInterpolator.m_pObject=nullptr; c.m_fHiKeyTime=0; c.Update(update);
    assert(c.m_fLastScaledTime==0 && e.count==4);
    c.m_uiObjectFlags=0; update.fTime=4; c.Update(update);
    assert(c.m_fLastScaledTime==-FLT_MAX && c.m_fLastTime==5);

    master.activeCount=4;
    e.count=0;
    c.EmitParticles(1,1,0,0,1,3);
    assert(e.count==4 && e.steps==1 && master.cursor==row);
    assert(std::fabs(c.m_kParticleAges.m_pBase[0]-2.f/3)<.00001f);
    DAT_011afa9c=0;
    c.EmitParticles(1,1,0,0,1,3);
    assert(e.count==10 && e.steps==1 && e.m_pkEmitterObj==&saved);
    DAT_011afa9c=100;
    c.m_usMaxFullEmitters=256; master.activeCount=1;
    const auto sets=e.sets;
    c.EmitParticles(1,1,0,0,1,256);
    assert(e.count==10 && e.sets==sets+1 && c.m_kParticleAges.m_uiAllocatedCapacity==1);
    c.m_usMaxFullEmitters=1; master.activeCount=65535;
    c.EmitParticles(1,1,0,0,1,65535);
    assert(e.count==11 && e.steps==1);
    assert(row[0].m_pkNext==row+1 && row[3].m_element.m_pObject==&b);
}
'''


if __name__ == '__main__':
    run()
