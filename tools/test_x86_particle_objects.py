"""Win32 particle sort, culling gate, camera orientation and renderer slot."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_objects import NI


def run():
    particle, data, sdm = (source(NI + name + '.cpp') for name in ('niparticles', 'niparticlesdata', 'nimainsdm'))
    for key in ('NiParticles', 'NiAutoNormalParticles', 'NiRotatingParticles'):
        assert sdm.count(f'NiStream::RegisterObjectLoader("{key}", NiParticles_CreateObject);') == 1
    check('particle_order', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <new>
#include <initializer_list>
struct NiPoint3 {
    float x,y,z;
    float Dot(const NiPoint3& d) const {return x*d.x+y*d.y+z*d.z;}
};
struct NiCamera {struct {struct {float m_pEntry[3][3];} m_Rotate;} m_kWorld;};
struct NiCullingProcess {NiCamera* m_pkCamera;};
struct MemoryManager {
    int allocations=0;
    void* Allocate(size_t n) {++allocations; return malloc(n);}
} g_memoryManager;
struct NiGeometryData {
    enum Consistency {Initial=0, Other=1};
    Consistency value=Other;
    void SetDataConsistency(Consistency c){value=c;}
};
struct NiParticlesData : NiGeometryData {
    NiPoint3* m_pkVertex;
    unsigned short m_usVertices, m_usActive;
    unsigned short* m_ausRenderOrder;
    float* m_afDepths;
    void SortParticles(const NiCamera*);
    void QuickSortParticles(int,int);
};
struct NiAlphaProperty {unsigned short m_uFlags;};
struct NiRenderer {void* slots; int m_eFrameState; unsigned char m_bRenderTargetGroupActive;};
static int visible,draw;
struct NiObject {virtual ~NiObject()=default;};
struct CloningProcess {};
struct NiGeometry : NiObject {
    struct {NiAlphaProperty* m_aspProps[7];} m_PropertyState{};
    struct {NiGeometryData* m_pObject;} m_spModelData{};
    void CopyMemberData(NiGeometry* dst, CloningProcess*) {dst->m_spModelData=m_spModelData;}
    void OnVisible(NiCullingProcess&) {++visible;}
    void RenderImmediate(NiRenderer*) {draw=1;}
};
struct NiParticles : NiGeometry {
    void OnVisible(NiCullingProcess&);
    void RenderImmediate(NiRenderer*);
    void CalculateConsistency(bool);
    NiObject* MakeClone(CloningProcess&);
};
static void __fastcall submit(NiRenderer*,void*,NiParticles*) {assert(draw==1);draw=2;}
''',
        method(data, 'inline void* operator new[](size_t bytes, MemoryManager&'),
        method(data, 'void NiParticlesData::QuickSortParticles('),
        method(data, 'void NiParticlesData::SortParticles('),
        *(method(particle, sig) for sig in (
            'NiObject* __cdecl NiParticles_CreateObject(', 'NiObject* NiParticles::MakeClone(',
            'void NiParticles::OnVisible(', 'void NiParticles::RenderImmediate(',
            'void NiParticles::CalculateConsistency(')),
        r'''
int main() {
    NiPoint3 points[]={{0,0,0},{1,2,3},{3,0,1},{1,2,3},{100,100,100}};
    NiCamera camera{};
    auto& matrix=camera.m_kWorld.m_Rotate.m_pEntry;
    matrix[0][0]=2; matrix[1][0]=-3; matrix[2][0]=4;
    matrix[0][1]=-1; matrix[0][2]=-5;
    NiCullingProcess culler{&camera};
    NiParticlesData d{};
    d.m_pkVertex=points;
    d.m_usVertices=5;
    d.m_usActive=4;
    auto* obj=static_cast<NiParticles*>(NiParticles_CreateObject());
    obj->m_spModelData.m_pObject=&d;
    obj->OnVisible(culler);
    NiAlphaProperty alpha{};
    obj->m_PropertyState.m_aspProps[0]=&alpha;
    for(unsigned flags:{0u,1u,31u,32u,0x1e0u,0x201u}) {
        alpha.m_uFlags=flags;
        obj->OnVisible(culler);
    }
    assert(visible==7 && !d.m_ausRenderOrder);
    for(unsigned bit=5;bit<9;++bit) {
        alpha.m_uFlags=1|(1<<bit);
        obj->OnVisible(culler);
        auto* order=d.m_ausRenderOrder;
        assert(d.m_afDepths[0]==0 && d.m_afDepths[1]==8 && d.m_afDepths[2]==10 && d.m_afDepths[3]==8);
        assert(order[0]==2 && order[3]==0 && order[1]+order[2]==4);
        order[0]=4;
    }
    assert(visible==11 && g_memoryManager.allocations==2);
    d.m_usActive=0;
    d.SortParticles(nullptr);
    assert(d.m_ausRenderOrder[0]==4);
    d.m_usActive=1;
    d.SortParticles(nullptr);
    assert(d.m_ausRenderOrder[0]==0);
    obj->CalculateConsistency(true);
    assert(d.value==NiGeometryData::Initial);
    void* slots[112]{};
    slots[111]=reinterpret_cast<void*>(&submit);
    NiRenderer renderer{slots,1,1};
    obj->RenderImmediate(&renderer);
    assert(draw==2);
    renderer.m_bRenderTargetGroupActive=0;
    obj->RenderImmediate(&renderer);
    assert(draw==1);
    CloningProcess process;
    auto* clone=static_cast<NiParticles*>(obj->MakeClone(process));
    assert(clone!=obj && clone->m_spModelData.m_pObject==&d);
    delete clone;
    delete obj;
    free(d.m_ausRenderOrder);
    free(d.m_afDepths);
}
''']))


if __name__ == '__main__':
    run()
