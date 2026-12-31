"""Check the generated mesh-particle methods with isolated stream and node spies."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_pools import MAIN, PARTICLE


def run():
    parent = source(MAIN + 'niparticlesdata.cpp')
    system = source(PARTICLE + 'nipsysdata_o2_variant.cpp')
    mesh = source(PARTICLE + 'nimeshpsysdata.cpp')
    assert 'FUN_00c30c00' not in mesh
    assert mesh.count('NiMemObject::operator new(sizeof(NiMeshPSysData))') == 2
    check('particle_pools', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <new>
struct NiStream;
struct CloningProcess { unsigned calls=0; };
struct NiObject {
    unsigned m_uiRefCount=0;
    int deleted=0;
    virtual void DeleteThis() { ++deleted; }
    virtual void ProcessClone(CloningProcess& c) { ++c.calls; }
    virtual bool RegisterStreamables(NiStream&) { return false; }
    virtual bool IsEqual(NiObject* o) const { return this==o; }
};
struct NiStream {
    unsigned char bytes[32]{};
    unsigned pos=0, links=0, regs=0;
    bool ok=true;
    NiObject* incoming=nullptr;
    const NiObject* saved=nullptr;
    NiStream* GetBinaryStream() { return this; }
    void Write(void* p,unsigned n) { assert(pos+n<=sizeof bytes); memcpy(bytes+pos,p,n); pos+=n; }
    void SaveLinkID(const NiObject* p) { saved=p; }
    NiObject* GetLoadedObject() { assert(links==1); ++links; return incoming; }
};
static long FnvWin32InterlockedIncrement(volatile long* v) { return ++*v; }
static long FnvWin32InterlockedDecrement(volatile long* v) { return --*v; }
template<class T> struct Ptr { T* m_pObject=nullptr; };
struct NiAVObject { unsigned m_uFlags=7; };
struct NiNode : NiObject {
    struct { Ptr<NiAVObject> m_pBase[5]; } m_kChildren;
    bool RegisterStreamables(NiStream& s) override { assert(s.regs==1); ++s.regs; return false; }
    void ProcessClone(CloningProcess& c) override { assert(c.calls==1); ++c.calls; }
};
struct NiGeometryData : NiObject {
    unsigned short m_usVertices=0;
    void LinkObject(NiStream& s) { assert(!s.links); ++s.links; }
    bool RegisterStreamables(NiStream& s) override { assert(!s.regs); ++s.regs; return s.ok; }
};
struct NiParticlesData : NiGeometryData {
    unsigned short m_usActive=0;
    void SetActiveVertexCount(unsigned short);
    void LinkObject(NiStream&);
    bool RegisterStreamables(NiStream&) override;
};
struct NiPSysData : NiParticlesData {
    unsigned short m_usAddedParticlesBase=0, m_usNumAddedParticles=0;
    bool equal=true;
    bool IsEqual(NiObject*) const override { return equal; }
    void LinkObject(NiStream&);
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream& s) { assert(!s.pos); unsigned char tag=0x80; s.Write(&tag,1); }
    void ResolveAddedParticles();
    virtual void vf43();
    virtual unsigned short GetParticleVertexCount();
    virtual void vf41(unsigned short) { assert(false); }
};
struct Pool { unsigned short m_usMaxSize; };
struct NiMeshPSysData : NiPSysData {
    Ptr<NiNode> m_spParticleMeshes;
    bool m_bFillPoolsOnLoad;
    unsigned m_uiDefaultPoolSize;
    struct { Pool* m_pBase[3]; unsigned short m_usSize; } m_kPools;
    bool RegisterStreamables(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void ProcessClone(CloningProcess&) override;
    void LinkObject(NiStream&);
    void SaveBinary(NiStream&);
    void vf43() override;
};
''',
        parent[parent.index('// 010A05E4 slots 20/21'):],
        method(system, 'unsigned int __fastcall GetAvailableParticleIndex('),
        method(system, 'void NiPSysData::ResolveAddedParticles('),
        method(system, 'void __fastcall SetActiveParticleCount('),
        system[system.index('// 010BE254 slots 20/21'):],
        *[method(mesh, prefix + 'NiMeshPSysData::' + name + '(') for prefix, name in [
            ('void __thiscall ', 'LinkObject'), ('bool ', 'RegisterStreamables'),
            ('void ', 'ProcessClone'), ('bool ', 'IsEqual'), ('void ', 'SaveBinary'),
            ('void __thiscall ', 'vf43')]],
        r'''
int main() {
    NiMeshPSysData m{}, other{};
    NiPSysData& base=m;
    NiNode first, second;
    m.m_spParticleMeshes.m_pObject=&first;
    first.m_uiRefCount=1;
    NiStream s;
    s.ok=false;
    assert(!base.RegisterStreamables(s) && s.regs==1);
    s={};
    assert(base.RegisterStreamables(s) && s.regs==2);
    s.incoming=&first;
    m.LinkObject(s);
    assert(s.links==2 && first.m_uiRefCount==1 && !first.deleted);
    s={}; s.incoming=&second;
    m.LinkObject(s);
    assert(first.deleted==1 && !first.m_uiRefCount && second.m_uiRefCount==1);
    assert(m.m_spParticleMeshes.m_pObject==&second);
    CloningProcess c;
    m.ProcessClone(c);
    assert(c.calls==2);
    m.equal=false;
    assert(!m.IsEqual(nullptr));
    m.equal=true;
    assert(!m.IsEqual(&other));
    other.m_spParticleMeshes.m_pObject=&second;
    assert(m.IsEqual(&other));
    NiAVObject a,b,d;
    second.m_kChildren.m_pBase[0].m_pObject=&a;
    second.m_kChildren.m_pBase[1].m_pObject=&b;
    second.m_kChildren.m_pBase[3].m_pObject=&d;
    assert(base.GetParticleVertexCount()==0xffff && !m.m_usNumAddedParticles);
    m.m_usVertices=4; m.m_usActive=1;
    for(unsigned i=1;i<4;i++) assert(base.GetParticleVertexCount()==i);
    assert(base.GetParticleVertexCount()==0xffff && m.m_usNumAddedParticles==3);
    base.vf43();
    assert(m.m_usActive==4 && m.m_usAddedParticlesBase==4 && !m.m_usNumAddedParticles);
    assert(a.m_uFlags==7 && b.m_uFlags==6 && d.m_uFlags==6);
    assert(base.GetParticleVertexCount()==0xffff && !m.m_usNumAddedParticles);
    NiPSysData full{};
    full.m_usActive=0xfffe; full.m_usVertices=0xffff;
    assert(full.GetParticleVertexCount()==0xfffe && full.GetParticleVertexCount()==0xffff);
    full.vf43();
    assert(full.m_usActive==0xffff && !full.m_usNumAddedParticles);
    Pool p{0x1234}, q{7};
    m.m_kPools={{&p,nullptr,&q},3};
    m.m_bFillPoolsOnLoad=true;
    m.m_uiDefaultPoolSize=0x12345678;
    m.SaveBinary(s);
    const unsigned char expected[]={0x80,0x78,0x56,0x34,0x12,1,3,0,0,0,0x34,0x12,0,0,0,0,0,0,7,0,0,0};
    assert(s.pos==sizeof expected && !memcmp(s.bytes,expected,s.pos) && s.saved==&second);
    s={}; m.LinkObject(s);
    assert(!m.m_spParticleMeshes.m_pObject && second.deleted==1 && !second.m_uiRefCount);
}
''']))


if __name__ == '__main__':
    run()
