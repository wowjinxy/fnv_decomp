"""Isolate default particle construction and legacy stream callbacks on Win32."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_factories import MAIN, PARTICLE


def run():
    main = source(MAIN + 'nimainsdm.cpp')
    geometry = source(MAIN + 'nigeometrydata.cpp')
    particles = source(MAIN + 'niparticlesdata.cpp')
    meshes = source(MAIN + 'niparticlemeshesdata.cpp')
    pool = source(PARTICLE + 'nimeshpsysdata.cpp')
    assert 'ReadLinkIDStub' not in pool and pool.count('kStream.ReadLinkID();') == 1
    for name, factory in [('NiAutoNormalParticlesData', 'NiParticlesData_CreateObject'),
                          ('NiParticlesData', 'NiParticlesData_CreateObject'),
                          ('NiRotatingParticlesData', 'CreateOldRotatingParticlesData'),
                          ('NiParticleMeshesData', 'NiParticleMeshesData_CreateObject')]:
        assert main.count(f'NiStream::RegisterObjectLoader("{name}", {factory});') == 1
    check('particle_factories', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include <new>
#include <cstring>
alignas(16) static unsigned char storage[0x80];
static size_t requested;
static bool fail;
struct NiMemObject {
    static void* operator new(size_t n) noexcept {
        requested=n;
        assert(n<=sizeof storage);
        std::memset(storage,0xa5,sizeof storage);
        return fail ? nullptr : storage;
    }
};
struct NiObject : NiMemObject {
    unsigned m_uiRefCount=0;
    virtual void DeleteThis() { assert(false); }
};
struct NiNode : NiObject {};
static NiNode node;
struct NiStream {
    unsigned count=1, ids[3]={0x34,0,0}, step=0;
    void ReadLinkID() { assert(step==1 && count==1); ids[count++]=0x78; ++step; }
};
struct NiGeometryData : NiObject {
    unsigned short m_usVertices, id, m_usDataFlags, m_usDirtyFlags;
    unsigned char bound[16];
    void *m_pkVertex, *m_pkNormal, *m_pkColor, *m_pkTexture;
    void* additional=nullptr;
    void* m_pkBuffData;
    unsigned char m_ucKeepFlags, m_ucCompressFlags;
    bool m_bVBLocked,m_bVBLockWrite,m_bSaveVertexData;
    NiGeometryData();
    enum { MUTABLE=0 };
    void SetDataConsistency(int i) { assert(!additional && !i); m_usDirtyFlags &= 0x8fff; }
};
struct NiParticlesData : NiGeometryData {
    bool m_bIsOldRotatingParticlesObject;
    void *order, *depth, *m_pfRadii;
    unsigned short m_usActive;
    void *m_pfSizes, *m_pkRotations, *m_pfRotationAngles, *m_pkRotationAxes;
    void *m_pucTextureIndices, *m_pkSubTextureOffsets;
    unsigned char m_ucSubTextureOffsetCount;
    NiParticlesData();
    void LoadBinary(NiStream& stream) { assert(stream.step==0); ++stream.step; }
};
struct NiParticleMeshesData : NiParticlesData {
    NiNode* m_spParticleMeshes=&node;
    bool needsUpdate=false;
    void LoadBinary(NiStream&);
};
static_assert(sizeof(NiParticlesData)==0x70);
''',
        method(geometry, 'NiGeometryData::NiGeometryData()'),
        method(particles, 'NiParticlesData::NiParticlesData()'),
        method(particles, 'NiObject* __cdecl NiParticlesData_CreateObject('),
        method(particles, 'NiObject* __cdecl CreateOldRotatingParticlesData('),
        method(meshes, 'NiObject* __cdecl NiParticleMeshesData_CreateObject('),
        method(meshes, 'void NiParticleMeshesData::LoadBinary('),
        r'''
int main() {
    fail=true;
    assert(!NiParticlesData_CreateObject() && requested==0x70);
    fail=false;
    NiObject* (__cdecl* funcs[])()={NiParticlesData_CreateObject,
        CreateOldRotatingParticlesData, NiParticleMeshesData_CreateObject};
    for(unsigned i=0;i<3;i++) {
        auto* data=static_cast<NiParticlesData*>(funcs[i]());
        assert(requested==(i==2 ? 0x78u : 0x70u));
        assert(data && !data->m_bSaveVertexData && !data->m_usDirtyFlags && !data->m_usVertices);
        assert(data->m_bIsOldRotatingParticlesObject==(i!=0));
        assert(!data->m_pfRadii && !data->m_usActive && !data->m_pkSubTextureOffsets);
        assert(!data->m_pkRotationAxes && !data->m_pfSizes && !data->m_pkRotations);
        assert(!data->m_pfRotationAngles && !data->m_pucTextureIndices && !data->m_ucSubTextureOffsetCount);
        for(unsigned j=0;j<sizeof storage;++j)
            if(j==10 || j==11 || (j>=16 && j<32) || (j>=0x44 && j<0x4c) || j>=requested)
                assert(storage[j]==0xa5);
        if(i==2) {
            auto* mesh=static_cast<NiParticleMeshesData*>(data);
            NiStream stream;
            mesh->LoadBinary(stream);
            assert(stream.count==2 && stream.step==2 && stream.ids[0]==0x34 && stream.ids[1]==0x78);
        }
    }
}
''']))


if __name__ == '__main__':
    run()
