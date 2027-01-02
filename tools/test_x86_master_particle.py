"""PC master system fixture used by test_x86_particle_manager.run()."""

BOUNDARIES = r'''
#include "fnv_native_pointer_pool.inl"
#include "NiTListItem.h"
#include "NiTPointerList.h"
class NiTriBasedGeom : public NiAVObject {};
#include "fnv_win32_shadow_geometry.inl"
static void __fastcall NiNode_UpdateRigidDownwardPass(NiNode*, int, NiUpdateData& d, unsigned f){
    times[2]=d.fTime; passFlags=f;
}
struct ParticleModel {
    unsigned short active=0;
    unsigned short GetVertexCount(){ return active; }
};
class NiParticles : public NiAVObject {
public:
    ParticleModel data;
    struct {ParticleModel* m_pObject;} m_spModelData{&data};
    unsigned registered=0;
    mutable unsigned equalCalls=0;
    NiParticles* IsParticlesGeom() const override {return const_cast<NiParticles*>(this);}
    bool RegisterStreamables(NiStream&) override {++registered;return false;}
    bool IsEqual(NiObject* p) const override {++equalCalls;return p==this;}
};
struct MasterIO {
    unsigned m_uiAbsoluteCurrentPos=0;
    unsigned char bytes[6]{};
    unsigned m_pfnRead(MasterIO* p,void* dest,unsigned n,unsigned* width,unsigned k){
        assert(this==p && n==2 && *width==2 && k==1 && !m_uiAbsoluteCurrentPos);
        memcpy(dest,bytes,2);return 2;
    }
    unsigned m_pfnWrite(MasterIO* p,const void* data,unsigned n,unsigned* width,unsigned k){
        assert(this==p && n==*width && k==1 && m_uiAbsoluteCurrentPos+n<=6);
        memcpy(bytes+m_uiAbsoluteCurrentPos,data,n);return n;
    }
};
struct NiStream {
    struct {unsigned uiVersion;} m_BSStreamHeader{16};
    MasterIO io;
    MasterIO *m_pkIstr=&io,*m_pkOstr=&io;
    unsigned arrays=0,links=0,next=0,written=0;
    NiObject* refs[4]{};
    void ReadLinkArray(){++arrays;}
    unsigned GetLinkID(){assert(arrays);return links;}
    NiObject* GetLoadedObject(){assert(next<links);return refs[next++];}
    void SaveLinkID(NiObject* item){assert(written<4);refs[written++]=item;}
};
static void AppendViewerString(NiViewerStringsArray& s,const char*){++s.count;}
static const char* NiViewerStrings_NiGetViewerString_Title(const char* name){return name;}
static const char* NiGetViewerString_00a7d510(const char* s,unsigned){return s;}
static const char* NiGetViewerString_00a7d490(const char* s,unsigned short){return s;}
static const char* NiGetViewerString_00a7d5a0(const char* s,void*){return s;}
'''

MASTER_TEST = r'''
static void testMaster(){
    using Master=BSMasterParticleSystem;
    ChildPointer a(new NiAVObject), b(new NiAVObject), c(new NiAVObject), orphan(new NiAVObject);
    NiPointer<NiParticles> p(new NiParticles),q(new NiParticles);
    auto* m=static_cast<Master*>(BSMasterParticleSystem_CreateObject());
    assert(m->GetRTTI()==&masterParticleSystemType && m->id==~0u && m->index==~0u);
    assert(m->maxCount==20 && !m->addonIndex && !m->activeCount && !m->elapsed);
    assert(!m->cursor && !m->emitters.m_pkHead && !m->emitters.m_pkTail);
    assert(!m->systems.m_usSize && !m->systems.m_usESize && !m->systems.m_pBase);
    assert(m->systems.m_usGrowBy==1);

    m->maxCount=1;
    m->AddEmitterObj(a.m_pObject); m->AddEmitterObj(a.m_pObject);
    m->AddEmitterObj(orphan.m_pObject); m->AddEmitterObj(b.m_pObject); m->AddEmitterObj(c.m_pObject);
    assert(m->emitters.m_kItemCount.m_uiCount==4 && !m->cursor && a->GetRefCount()==2);
    orphan=static_cast<NiAVObject*>(nullptr);
    const auto live=NiRefObject::ms_lObjectCount;
    b->m_uFlags=1;
    m->ClearUnreferencedEmitters();
    assert(NiRefObject::ms_lObjectCount+1==live && b->GetRefCount()==1);
    assert(m->activeCount==1 && m->emitters.m_kItemCount.m_uiCount==2);
    assert(m->cursor==m->emitters.m_pkTail && m->NextEmitter()==c.m_pObject);
    assert(m->cursor==m->emitters.m_pkHead && m->NextEmitter()==a.m_pObject);
    NiViewerStringsArray info;
    m->GetViewerStrings(&info); assert(info.count==6);
    NiUpdateData data{2};
    m->UpdateDownwardPass(data,3); assert(times[0]==2 && data.fTime==2 && passFlags==3);
    m->UpdateSelectedDownwardPass(data,4); assert(times[1]==4 && data.fTime==2 && passFlags==4);
    m->UpdateRigidDownwardPass(data,5); assert(times[2]==6 && data.fTime==2 && passFlags==5);
    m->id=5; m->index=2; m->addonIndex=11;
    CloningProcess process;
    auto* copy=static_cast<Master*>(m->MakeClone(process));
    assert(copy->maxCount==1 && copy->id==~0u && copy->index==~0u && !copy->addonIndex);
    assert(!copy->elapsed && !copy->activeCount && !copy->emitters.m_pkHead && !copy->cursor);
    m->ClearAllEmitterObj();
    assert(a->GetRefCount()==1 && c->GetRefCount()==1 && !m->cursor && !m->activeCount);
    m->UpdateDownwardPass(data,0);
    assert(m->elapsed==6 && passFlags==5);

    NiStream s;
    s.links=3; s.refs[0]=p.m_pObject; s.refs[2]=q.m_pObject;
    m->LoadBinary(s); assert(s.arrays==1 && m->maxCount==0 && s.io.m_uiAbsoluteCurrentPos==2);
    m->LinkObject(s);m->PostLinkObject(s);
    assert(s.next==3 && m->systems.m_usSize==3 && m->systems.m_usESize==2);
    assert(p->GetRefCount()==1 && q->GetRefCount()==1 && !m->systems.m_pBase[1]);
    assert(m->RegisterStreamables(s) && p->registered==1 && q->registered==1);
    q->data.active=1;
    m->UpdateDownwardPass(data,6);assert(m->elapsed==8 && times[0]==8 && passFlags==6);
    m->maxCount=0x4321;
    NiStream save;
    m->SaveBinary(save);
    unsigned char expected[]={0x21,0x43,3,0,0,0};
    assert(!memcmp(save.io.bytes,expected,6) && save.written==3 && save.refs[0]==s.refs[0]);
    assert(!save.refs[1] && save.refs[2]==s.refs[2]);

    save.io.m_uiAbsoluteCurrentPos=0; save.links=3;
    copy->LoadBinary(save); copy->LinkObject(save);
    copy->id=m->id; copy->addonIndex=m->addonIndex;
    assert(m->IsEqual(copy) && p->equalCalls==1 && q->equalCalls==1);
    copy->systems.SetAt(1,q.m_pObject); assert(!m->IsEqual(copy)); delete copy;

    auto** old=m->systems.m_pBase;
    NiStream legacy; legacy.m_BSStreamHeader.uiVersion=15;
    auto* child=new NiNode(0);
    m->AddObjectAt(1,child); child->AddObjectAt(0,q.m_pObject); child->AddObjectAt(2,p.m_pObject);
    m->LoadBinary(legacy); m->LinkObject(legacy); m->PostLinkObject(legacy);
    assert(!legacy.arrays && !legacy.next && m->systems.m_usSize==2 && m->systems.m_usESize==2);
    assert(m->systems.m_pBase==old && old[0]==q.m_pObject && old[1]==p.m_pObject && !old[2]);
    m->AddEmitterObj(a.m_pObject);
    delete m;
    assert(a->GetRefCount()==1 && p->GetRefCount()==1 && q->GetRefCount()==1);
}
'''


if __name__ == '__main__':
    from test_x86_particle_manager import run
    run()
