"""Win32 particle-system lifecycle, deferred passes, viewer fields and strip dispatch."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_loaders import PARTICLE


def run():
    system = source(PARTICLE + 'niparticlesystem.cpp')
    strip = source(PARTICLE + 'bsstripparticlesystem.cpp')
    assert 'BSFadeNode' not in strip
    check('particle_system_passes', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#include <cstring>
#include <initializer_list>
struct NiUpdateData {float fTime; char pad1,pad2,pad3;};
struct NiRenderer {void* table; int m_eFrameState; unsigned char m_bRenderTargetGroupActive;};
struct NiCullingProcess {};
struct CloningProcess {};
struct NiRTTI {const char* m_pcName;};
struct NiViewerStringsArray {const char* values[7]; int count;};
static const char* NiViewerStrings_NiGetViewerString_Title(const char* s){return s;}
static const char* NiGetViewerString(const char* s,bool b){assert(b);return s;}
static const char* NiGetViewerString_00a7d510(const char* s,unsigned n){assert(n==2);return s;}
static const char* NiGetViewerString_00a7d490(const char* s,unsigned short n){
    assert(n==(!strcmp(s,"NumParticles")?3:50000));return s;
}
static void AppendViewerString(NiViewerStringsArray& a,const char* title){a.values[a.count++]=title;}
static int step, draws, visible, world, selected, full;
struct NiRefObject {int refs; void DecRefCount(){assert(step==0);++step;--refs;}};
struct NiPSysModifier : NiRefObject {};
template<class T>struct NiPointer {T* m_pObject;};
template<class T>struct NiTListItem {NiTListItem *m_pkNext,*m_pkPrev; T m_element;};
template<class T>struct NiTPointerAllocator {
    void Deallocate(NiTListItem<NiPointer<NiPSysModifier>>* p) {
        assert(!p->m_element.m_pObject);
        assert(step==1 || step==2); ++step;
    }
};
template<class A,class T>struct NiTPointerListBase {
    NiTListItem<T> *m_pkHead,*m_pkTail;
    struct {unsigned m_uiCount;} m_kItemCount;
};
#include "fnv_win32_shadow_entries.inl"
struct NiParticlesData {unsigned short m_usActive, m_usVertices;};
struct NiObject {virtual ~NiObject()=default;};
struct NiAVObject:NiObject {
    unsigned m_uFlags=0;
    void UpdateDownwardPass(NiUpdateData&,unsigned f){full=f;}
    void UpdateSelectedDownwardPass(NiUpdateData&,unsigned f){selected=f;}
};
struct NiGeometry:NiAVObject {
    void OnVisible(NiCullingProcess&){++visible;}
    void RenderImmediate(NiRenderer*){draws=1;}
};
struct NiParticles:NiGeometry {
    struct {NiParticlesData* m_pObject;} m_spModelData{};
    void GetViewerStrings(NiViewerStringsArray* a){AppendViewerString(*a,"parent");}
};
struct NiParticleSystem:NiParticles {
    static inline NiRTTI ms_kRTTI{"system"};
    NiParticleSystem();
    ~NiParticleSystem();
    virtual const NiRTTI* GetRTTI() const;
    virtual void GetViewerStrings(NiViewerStringsArray*);
    virtual void UpdateDownwardPass(NiUpdateData&,unsigned);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&,unsigned);
    virtual void UpdateRigidDownwardPass(NiUpdateData&,unsigned);
    virtual void UpdateWorldData(NiUpdateData&){++world;}
    virtual void OnVisible(NiCullingProcess&){assert(false);}
    virtual void RenderImmediate(NiRenderer*){assert(false);}
    virtual NiObject* MakeClone(CloningProcess&);
    void CopyMembers_00c1b6f0(NiParticleSystem* dst,CloningProcess&){dst->m_bFlag=m_bFlag;}
    bool m_bFlag;
    NiTPointerListBase<NiTPointerAllocator<unsigned>,NiPointer<NiPSysModifier>> m_kModifiers;
    float m_fLastTime;
    bool m_bHasAccumulation,m_bD9;
};
const NiRTTI StripSystemRTTI{"strip"};
''',
        system[system.index('NiParticleSystem::NiParticleSystem()'):system.index('#include "fnv_win32_particle_cloning.h"')],
        method(system, 'NiObject* __cdecl NiParticleSystem_CreateObject('),
        method(system, 'NiObject* NiParticleSystem::MakeClone('),
        strip[strip.index('struct BSStripParticleSystem :'):].replace('static_assert(sizeof(BSStripParticleSystem) == 0x110);', ''),
        r'''
static void __fastcall submit(NiRenderer*,void*,BSStripParticleSystem*) {assert(draws==1);++draws;}
int main() {
    auto* m=static_cast<NiParticleSystem*>(NiParticleSystem_CreateObject());
    assert(m->m_bFlag && !m->m_kModifiers.m_pkHead && !m->m_kModifiers.m_pkTail);
    assert(!m->m_kModifiers.m_kItemCount.m_uiCount && m->m_fLastTime==-FLT_MAX);
    assert(!m->m_bHasAccumulation && !m->m_bD9 && m->GetRTTI()==&NiParticleSystem::ms_kRTTI);
    NiUpdateData d{2,7,1,0};
    m->UpdateDownwardPass(d,11);assert(d.pad3==1);d.pad3=0;
    m->UpdateSelectedDownwardPass(d,12);assert(d.pad3==1);d.pad3=0;
    m->UpdateRigidDownwardPass(d,13);
    assert(d.pad3==1 && d.pad1==7 && !full && !world && !selected);
    d.pad2=d.pad3=0;
    m->UpdateDownwardPass(d,21);assert(full==21 && world==1 && d.pad3==0);
    m->UpdateSelectedDownwardPass(d,22);assert(selected==22 && world==1);
    m->m_uFlags=4;
    m->UpdateRigidDownwardPass(d,23);assert(selected==23 && world==2);
    delete m;
    auto* obj=static_cast<BSStripParticleSystem*>(BSStripParticleSystem_CreateObject());
    assert(obj->GetRTTI()==&StripSystemRTTI);
    CloningProcess process;
    obj->m_bFlag=false;
    auto* clone=static_cast<NiParticleSystem*>(obj->MakeClone(process));
    assert(!clone->m_bFlag && clone->GetRTTI()==&StripSystemRTTI);
    delete clone;
    obj->m_bFlag=true;
    NiCullingProcess c;
    obj->OnVisible(c);
    assert(visible==1);
    void* table[113]={};
    table[112]=(void*)&submit;
    NiRenderer r{table};
    for(int state:{0,1,2,3}) for(int active:{0,1,2}) {
        r.m_eFrameState=state; r.m_bRenderTargetGroupActive=(unsigned char)active;
        draws=0;
        obj->RenderImmediate(&r);
        assert(draws==(((state==1 || state==2) && active==1)?2:1));
    }
    NiPSysModifier modifier{{2}};
    NiTListItem<NiPointer<NiPSysModifier>> a{},b{};
    a.m_pkNext=&b; b.m_pkPrev=&a; a.m_element.m_pObject=&modifier;
    obj->m_kModifiers={&a,&b,{2}};
    NiParticlesData data{3,50000};
    obj->m_spModelData.m_pObject=&data;
    NiViewerStringsArray lines{};
    obj->GetViewerStrings(&lines);
    assert(lines.count==7 && lines.values[1]==NiParticleSystem::ms_kRTTI.m_pcName);
    assert(!strcmp(lines.values[2],"World Space") && !strcmp(lines.values[3],"NumMods"));
    assert(lines.values[6]==StripSystemRTTI.m_pcName);
    delete obj;
    assert(step==3 && modifier.refs==1 && !a.m_element.m_pObject);
}
''']))


if __name__ == '__main__':
    run()
