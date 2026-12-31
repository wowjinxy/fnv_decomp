"""Exercise production emitter methods with recording modifiers, stream and position callback."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_loaders import PARTICLE


def run():
    unit = source(PARTICLE + 'nipsysemitter.cpp')
    system = source(PARTICLE + 'niparticlesystem.cpp')
    check('particle_emission', '\n'.join([r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
struct NiPoint3 {
    float x,y,z;
    NiPoint3()=default;
    NiPoint3(float,float,float);
    NiPoint3 operator*(float) const;
};
struct NiStream {
    float f[14]; unsigned cursor,m_uiNifFileVersion;
};
void ReadFloat(NiStream& s,float& v){v=s.f[s.cursor++];}
namespace FnvStartup {
    void WriteStreamValue(NiStream& s,const float& v){s.f[s.cursor++]=v;}
}
struct NiColorA {
    float r,g,b,a;
    void SaveBinary(NiStream& s){memcpy(s.f+s.cursor,this,16);s.cursor+=4;}
    void LoadBinary(NiStream& s){memcpy(this,s.f+s.cursor,16);s.cursor+=4;}
};
struct Point3ParameterData;
struct NiPSysData {
    NiPoint3* m_pkVertex;
    NiColorA* m_pkColor;
    float *m_pfRadii,*m_pfSizes;
    unsigned char* m_pucTextureIndices;
    unsigned char m_ucSubTextureOffsetCount;
    Point3ParameterData* m_pkParticleInfo;
    unsigned requests=0;
    unsigned short GetParticleVertexCount(){return requests++ ? 0xffff : 2;}
};
struct NiObject {};
struct NiPSysModifier:NiObject {
    bool same=true;
    void LoadBinary(NiStream& s){s.cursor=0;}
    void SaveBinary(NiStream& s){s.cursor=0;}
    bool IsEqual(NiObject*)const{return same;}
    virtual void Initialize(NiPSysData*,unsigned short)=0;
};
struct Item {Item* m_pkNext;struct {NiPSysModifier* m_pObject;}m_element;};
struct NiParticleSystem {
    struct {NiPSysData* m_pObject;}m_spModelData;
    struct {Item* m_pkHead;}m_kModifiers;
    void InitializeNewParticle(unsigned);
};
float DAT_011f52e0[512], DAT_011f4ae0[512];
struct NiPSysEmitter:NiPSysModifier {
    NiParticleSystem* m_pkTarget;
    float m_fSpeed,m_fSpeedVar,m_fDeclination,m_fDeclinationVar,m_fPlanarAngle,m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius,m_fRadiusVar,m_fLifeSpan,m_fLifeSpanVar,m_fScale;
    void Initialize(NiPSysData*,unsigned short) override {}
    virtual void GetPositionAndDirection(NiPoint3&,NiPoint3&)=0;
    void vf41(float,unsigned short,const float*);
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
    bool IsEqual(NiObject*) const;
};
''',
        method(system, 'void NiParticleSystem::InitializeNewParticle('),
        method(unit, 'void NiPSysEmitter::LoadBinary('),
        method(unit, 'void NiPSysEmitter::SaveBinary('),
        method(unit, 'bool NiPSysEmitter::IsEqual('),
        unit[unit.index('static constexpr float kEmitterTwoPi'):unit.index('char* __cdecl FUN_00a5b690')],
        r'''
struct Emitter:NiPSysEmitter {
    int samples=0;
    void GetPositionAndDirection(NiPoint3& p,NiPoint3& v) override {
        assert(v.x==0 && v.y==0 && v.z==4);
        p.x=7;
        ++samples;
    }
};
struct Recorder:NiPSysModifier {
    Item* current;
    int count=0;
    void Initialize(NiPSysData* d,unsigned short i) override {
        assert(i==2 && d->m_pkVertex[i].x==7 && d->m_pkParticleInfo[i].m_fZValue==6);
        current->m_pkNext=nullptr;
        ++count;
    }
};
int main(){
    Emitter e{};
    e.m_fSpeed=4;
    e.m_fScale=2;
    e.m_fInitialRadius=3;
    e.m_kInitialColor={1,2,3,4};
    e.m_fLifeSpan=4;
    DAT_011f4ae0[0]=1;
    NiPoint3 points[3]{};
    NiColorA colors[3]{};
    float radii[3]{},sizes[3]{};
    unsigned char tex[3]{0,0,255};
    Point3ParameterData info[3]{};
    info[2].m_usFirstValue=777;
    info[2].m_usFlags=0xffff;
    NiPSysData data{points,colors,radii,sizes,tex,5,info};
    Recorder a{},b{};
    Item y{nullptr,{&b}},x{&y,{&a}};
    a.current=&x;
    b.current=&y;
    NiParticleSystem sys{{&data},{&x}};
    e.m_pkTarget=&sys;
    float ages[]{5,4,1,0};
    e.vf41(10,4,ages);
    assert(data.requests==2 && e.samples==1 && a.count==1 && b.count==1);
    assert(radii[2]==6 && sizes[2]==1 && tex[2]<5 && colors[2].a==4);
    assert(info[2].m_fXValue==4 && info[2].m_fYValue==4);
    assert(info[2].m_usFlags==0 && info[2].m_usFirstValue==777);
    assert(!points[1].x && !radii[1] && !sizes[1] && !info[1].m_fYValue);
    NiStream s{};
    for(int i=0;i<14;++i) s.f[i]=float(i+1);
    s.m_uiNifFileVersion=0x0A030002;
    e.LoadBinary(s);
    assert(s.cursor==14 && e.m_fSpeed==1 && e.m_kInitialColor.a==10);
    assert(e.m_fRadiusVar==12 && e.m_fLifeSpanVar==14);
    NiStream out{};
    e.SaveBinary(out);
    assert(out.cursor==14 && memcmp(out.f,s.f,sizeof(s.f))==0);
    Emitter other=e;
    other.m_fScale+=1;
    assert(e.IsEqual(&other));
    other.m_kInitialColor.a+=1;
    assert(!e.IsEqual(&other));
    other=e;
    e.same=false;
    assert(!e.IsEqual(&other));
    --s.m_uiNifFileVersion;
    e.m_fRadiusVar=55;
    e.LoadBinary(s);
    assert(s.cursor==13 && e.m_fRadiusVar==55 && e.m_fLifeSpan==12 && e.m_fLifeSpanVar==13);
}
''']))


if __name__ == '__main__':
    run()
