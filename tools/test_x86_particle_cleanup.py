"""Check Win32 destruction order with allocator and reference-count observers."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_cleanup import MAIN, PARTICLE


def run():
    geometry = source(MAIN + 'nigeometrydata.cpp')
    particles = source(MAIN + 'niparticlesdata.cpp')
    system = source(PARTICLE + 'nipsysdata_o2_variant.cpp')
    check('particle_cleanup', '\n'.join([r'''
#include <cassert>
#include <cstring>
struct NiGeometryData;
static char logbuf[64];
static int pos;
static char tokens[]="ABCDEFGHIKLMNOP";
void record(char c) { assert(pos<63); logbuf[pos++]=c; logbuf[pos]=0; }
void _NiFree_00aa10f0(void* p) { record(p ? *static_cast<char*>(p) : '-'); }
struct Extra {
    int refs=1;
    Extra** owner=nullptr;
    void DecRefCount() { assert(*owner==this && refs==1); --refs; record('x'); }
};
struct Holder {
    Extra* m_pObject=nullptr;
    ~Holder() { if(m_pObject) m_pObject->DecRefCount(); }
};
struct NiObjectGroup {
    unsigned refs=4;
    void DecRefCount(){ assert(refs); --refs; record('g'); }
};
static NiObjectGroup* geometryGroup;
struct NiRenderer {
    static NiRenderer* ms_pRenderer;
    void PurgeGeometryData(NiGeometryData*);
};
NiRenderer* NiRenderer::ms_pRenderer;
struct Memory {
    void Deallocate(void* p);
} g_memoryManager;
static Holder* current;
static Extra* replacement;
struct NiGeometryData {
    Holder m_spAdditionalGeomData;
    void *m_pkVertex=nullptr,*m_pkNormal=nullptr,*m_pkColor=nullptr,*m_pkTexture=nullptr;
    virtual ~NiGeometryData();
};
void NiRenderer::PurgeGeometryData(NiGeometryData* d) {
    assert(d->m_spAdditionalGeomData.m_pObject);
    record('r');
}
void Memory::Deallocate(void* p) {
    if (current && p==tokens+11) {
        assert(!current->m_pObject);
        current->m_pObject=replacement;
        replacement->owner=&current->m_pObject;
    }
    record(p ? *static_cast<char*>(p)-'A'+'a' : '_');
}
struct NiParticlesData : NiGeometryData {
    void *m_pfRadii=nullptr,*m_pfSizes=nullptr,*m_pkRotations=nullptr,*m_pfRotationAngles=nullptr;
    void *m_pkRotationAxes=nullptr,*m_ausRenderOrder=nullptr,*m_afDepths=nullptr;
    void *m_pucTextureIndices=nullptr,*m_pkSubTextureOffsets=nullptr;
    ~NiParticlesData() override;
};
struct NiPSysData : NiParticlesData {
    void *m_pkParticleInfo=nullptr,*m_pfRotationSpeeds=nullptr;
    ~NiPSysData() override;
};
''',
        method(geometry, 'NiObjectGroup* __cdecl NiGeometryData_GetGroup()'),
        method(geometry, 'void __stdcall NiGeometryData_SetGroup('),
        method(geometry, 'NiGeometryData::~NiGeometryData()'),
        method(particles, 'NiParticlesData::~NiParticlesData()'),
        method(system, 'NiPSysData::~NiPSysData()'),
        r'''
int main() {
    NiRenderer renderer;
    NiRenderer::ms_pRenderer=&renderer;
    Extra a,b;
    {
        NiPSysData d;
        d.m_pkParticleInfo=tokens; d.m_pfRotationSpeeds=tokens+1;
        d.m_pfRadii=tokens+2; d.m_pfSizes=tokens+3; d.m_pkRotations=tokens+4;
        d.m_pfRotationAngles=tokens+5; d.m_pkRotationAxes=tokens+6;
        d.m_ausRenderOrder=tokens+7; d.m_afDepths=tokens+8;
        d.m_pucTextureIndices=tokens+9; d.m_pkSubTextureOffsets=tokens+10;
        d.m_pkVertex=tokens+11; d.m_pkNormal=tokens+12;
        d.m_pkColor=tokens+13; d.m_pkTexture=tokens+14;
        current=&d.m_spAdditionalGeomData;
        current->m_pObject=&a;
        a.owner=&current->m_pObject;
        replacement=&b;
    }
    assert(!a.refs && !b.refs && !strcmp(logbuf,"aBCDeFghiKLrxmnopx"));
    NiRenderer::ms_pRenderer=nullptr;
    current=nullptr;
    for(unsigned mask=0;mask<16;++mask) {
        NiObjectGroup group;
        NiGeometryData_SetGroup(&group);
        assert(NiGeometryData_GetGroup()==&group);
        pos=0;
        {
            NiGeometryData d;
            if(mask&1) d.m_pkVertex=tokens;
            if(mask&2) d.m_pkNormal=tokens+1;
            if(mask&4) d.m_pkColor=tokens+2;
            if(mask&8) d.m_pkTexture=tokens+3;
        }
        unsigned n=(mask&1)+((mask>>1)&1)+((mask>>2)&1)+((mask>>3)&1);
        assert(group.refs==4-n && pos==n);
        for(unsigned i=0;i<n;i++) assert(logbuf[i]=='g');
        NiGeometryData_SetGroup(nullptr);
    }
    pos=0;
    { NiPSysData empty; }
    assert(!strcmp(logbuf,"_---_-_____"));
}
''']))


if __name__ == '__main__':
    run()
