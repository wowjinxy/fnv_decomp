"""Win32 exercise of production particle mesh methods with recording scene neighbors."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_particle_mesh_objects import NI


def run():
    mesh = source(NI + 'niparticlemeshes.cpp')
    sdm = source(NI + 'nimainsdm.cpp')
    assert sdm.count('NiStream::RegisterObjectLoader("NiParticleMeshes", NiParticleMeshes_CreateObject);') == 1
    assert sdm.count('NiStream::UnregisterObjectLoader("NiParticleMeshes");') == 1
    check('particle_mesh_passes', r'''
#include <cassert>
#include <cmath>
struct NiUpdateData {float fTime; char pad1;};
struct NiCullingProcess {};
struct NiRenderer {};
struct CloningProcess {};
struct NiPropertyState {};
struct NiRTTI {const char* m_pcName;};
struct NiViewerStringsArray {const char* titles[2]; int size;};
static const char* NiViewerStrings_NiGetViewerString_Title(const char* name) {return name;}
static void AppendViewerString(NiViewerStringsArray& s, const char* title) {s.titles[s.size++]=title;}
struct Transform {int m_Rotate, m_Translate; float m_fScale;};
static int step, basePurges, refreshed;
struct NiNode {
    unsigned m_uFlags=0xffff;
    Transform m_kLocal{};
    NiPropertyState* props=nullptr;
    NiCullingProcess* visible=nullptr;
    NiRenderer* purged=nullptr;
    void SetSelectiveUpdateFlags(bool& selective,bool transform,bool& rigid) {
        assert(selective && transform && step==1);
        step=2; rigid=true;
    }
    void UpdatePropertiesDownwardPass(NiPropertyState* p) {assert(step==3);props=p;}
    void UpdateDownwardPass(NiUpdateData& d,unsigned flags) {
        assert(step==5 && !flags && d.fTime==42 && m_kLocal.m_Rotate==7);
        step=6;
    }
    void OnVisible(NiCullingProcess& c) {visible=&c;}
    void PurgeRendererData(NiRenderer* r) {assert(basePurges==3);purged=r;}
};
struct NiParticleMeshesData {
    struct {NiNode* m_pObject;} m_spParticleMeshes;
    bool m_bNeedsPropertyEffectUpdate;
    void UpdateParticleMeshes(){assert(step==4);step=5;}
};
struct NiObject {virtual ~NiObject()=default;};
struct NiAVObject : NiObject {
    unsigned full=0,selected=0;
    Transform m_kWorld{7,8,-3};
    void UpdateDownwardPass(NiUpdateData&,unsigned f){full=f;}
    void UpdateSelectedDownwardPass(NiUpdateData&,unsigned f){selected=f;}
    void UpdateWorldData(NiUpdateData&){step=4;}
};
struct NiGeometry : NiAVObject {
    struct {NiParticleMeshesData* m_pObject;} m_spModelData{};
    NiPropertyState m_PropertyState;
    void CopyMemberData(NiGeometry* dst,CloningProcess*) {dst->m_spModelData=m_spModelData;}
    void UpdateProperties(){assert(step==6 && m_spModelData.m_pObject->m_bNeedsPropertyEffectUpdate);++refreshed;}
    void SetSelectiveUpdateFlags(bool& s,bool t,bool&){assert(t);s=true;step=1;}
    void UpdatePropertiesDownwardPass(NiPropertyState*){step=3;}
    void PurgeRendererData(NiRenderer*){++basePurges;}
};
struct NiParticles : NiGeometry {
    static inline NiRTTI ms_kRTTI{"parent"};
    void GetViewerStrings(NiViewerStringsArray* s){AppendViewerString(*s,ms_kRTTI.m_pcName);}
};
struct NiParticleMeshes : NiParticles {
    NiParticleMeshes();
    ~NiParticleMeshes();
    static inline NiRTTI ms_kRTTI{"mesh"};
    const NiRTTI* GetRTTI() const;
    NiObject* MakeClone(CloningProcess&);
    void GetViewerStrings(NiViewerStringsArray*);
    void SetSelectiveUpdateFlags(bool&,bool,bool&);
    void UpdateDownwardPass(NiUpdateData&,unsigned);
    void UpdateSelectedDownwardPass(NiUpdateData&,unsigned);
    void UpdateRigidDownwardPass(NiUpdateData&,unsigned);
    void UpdatePropertiesDownwardPass(NiPropertyState*);
    void UpdateWorldData(NiUpdateData&);
    void OnVisible(NiCullingProcess&);
    void PurgeRendererData(NiRenderer*);
    float m_fLastTime;
    unsigned char m_bUpdate;
};
''' + mesh[mesh.index('NiParticleMeshes::NiParticleMeshes()'):] + r'''
int main() {
    auto* m=static_cast<NiParticleMeshes*>(NiParticleMeshes_CreateObject());
    assert(m->GetRTTI()==&NiParticleMeshes::ms_kRTTI && m->m_bUpdate==1);
    NiRenderer renderer;
    m->PurgeRendererData(&renderer);
    NiParticleMeshesData data{};
    m->m_spModelData.m_pObject=&data;
    m->PurgeRendererData(&renderer);
    NiNode node;
    data.m_spParticleMeshes.m_pObject=&node;
    m->PurgeRendererData(&renderer);
    assert(node.purged==&renderer);
    NiUpdateData d{1,-1};
    m->UpdateDownwardPass(d,50);
    assert(m->full==50 && m->m_bUpdate==255 && m->m_fLastTime==1);
    d={2,0};
    m->UpdateSelectedDownwardPass(d,51);
    assert(m->selected==51 && m->m_bUpdate==255 && m->m_fLastTime==2);
    d.fTime=42;
    m->UpdateRigidDownwardPass(d,52);
    assert(m->selected==52 && m->full==50 && m->m_bUpdate==255 && m->m_fLastTime==42);
    bool selective=false,rigid=true;
    m->SetSelectiveUpdateFlags(selective,false,rigid);
    assert(step==2 && selective && !rigid && node.m_uFlags==0xffef);
    NiPropertyState parent;
    m->UpdatePropertiesDownwardPass(&parent);
    assert(node.props==&m->m_PropertyState);
    NiCullingProcess culler;
    m->OnVisible(culler);
    assert(node.visible==&culler);
    data.m_bNeedsPropertyEffectUpdate=true;
    m->UpdateWorldData(d);
    assert(step==6 && refreshed==1 && !data.m_bNeedsPropertyEffectUpdate);
    assert(node.m_kLocal.m_Translate==8 && node.m_kLocal.m_fScale==3);
    m->m_kWorld.m_fScale=-0.0f;
    m->UpdateWorldData(d);
    assert(refreshed==1 && node.m_kLocal.m_fScale==0 && !std::signbit(node.m_kLocal.m_fScale));
    NiViewerStringsArray s{};
    m->GetViewerStrings(&s);
    assert(s.size==2 && s.titles[0]==NiParticles::ms_kRTTI.m_pcName && s.titles[0]==s.titles[1]);
    CloningProcess process;
    auto* clone=static_cast<NiParticleMeshes*>(m->MakeClone(process));
    assert(clone!=m && clone->m_spModelData.m_pObject==&data && clone->m_bUpdate==1);
    delete clone;
    delete m;
}
''')


if __name__ == '__main__':
    run()
