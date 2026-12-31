"""Exercise actual mesh emitter construction, slot retention, clone, stream and dispatch."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_loaders import PARTICLE


def run():
    unit = source(PARTICLE + 'nipsysmeshemitter.cpp')
    include = ROOT / 'tools/x64'
    header = (include / 'fnv_win32_mesh_emitter.h').read_text()
    methods = (include / 'fnv_win32_mesh_emitter.inl').read_text()
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "fnv_win32_screen_arrays.h"

MemoryManager g_memoryManager;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() {}
MemoryManager::~MemoryManager() {}
int live, objects, route, builds, calls, observed, linked, processed;
void* MemoryManager::Allocate(unsigned size) {
    ++live;
    auto* p=malloc(size);
    memset(p,0xdd,size);
    return p;
}
void MemoryManager::Deallocate(void* ptr) { assert(ptr && live>0); --live; free(ptr); }
struct NiRefObject {
    unsigned refs=0;
    NiRefObject(){++objects;}
    virtual ~NiRefObject(){--objects;}
    void IncRefCount(){++refs;}
    void DecRefCount(){assert(refs); if(!--refs)delete this;}
};
struct NiRTTI {const char* m_pcName; NiRTTI(const char* s="",const NiRTTI* p=nullptr):m_pcName(s){}};
struct NiObject:NiRefObject {};
struct NiAVObject;
struct NiSkinInstance {NiPointer<NiObject> m_pkSkinMeshPartition;};
struct Model {unsigned char m_ucKeepFlags;};
struct NiGeometry:NiObject {
    struct {NiSkinInstance* m_pObject;} m_spSkinInstance{};
    struct {Model* m_pObject;} m_spModelData{};
    struct {const char* m_kHandle;} m_kName{};
    bool IsEqual(NiGeometry* other){++calls; return other==this;}
};
struct NiStream {
    unsigned count=0, pos=0, cursor=0, words[8]{};
    NiObject* links[5]{};
    void ReadLinkArray(){++observed;}
    unsigned GetLinkID(){return count;}
    NiObject* GetLoadedObject(){return links[pos++];}
    void SaveLinkID(NiObject* p){links[pos++]=p;}
};
namespace FnvStartup {
    void WriteStreamValue(NiStream& s,unsigned x){s.words[s.cursor++]=x;}
    void ReadStreamValue(NiStream& s,unsigned& x){x=s.words[s.cursor++];}
}
struct NiPoint3 {
    float x,y,z;
    void LoadBinary(NiStream& s){memcpy(this,s.words+s.cursor,12);s.cursor+=3;}
    void SaveBinary(NiStream* s){memcpy(s->words+s->cursor,this,12);s->cursor+=3;}
    bool operator!=(const NiPoint3& v)const{return x!=v.x || y!=v.y || z!=v.z;}
};
struct Map {
    NiObject *from,*to,*child,*replacement;
    bool GetAt(NiObject* a,NiObject*& b) {
        if(a==from){b=to;return true;}
        if(a==child){b=replacement;return true;}
        return false;
    }
};
struct CloningProcess {Map* m_pCloneMap;};
struct NiPSysModifier:NiObject {
    void LinkObject(NiStream&){++linked;}
    void ProcessClone(CloningProcess&){++processed;}
};
struct NiPSysEmitter:NiPSysModifier {
    static const NiRTTI ms_RTTI;
    void LoadBinary(NiStream&){}
    void SaveBinary(NiStream&){}
    bool IsEqual(NiObject*)const{return true;}
};
const NiRTTI NiPSysEmitter::ms_RTTI;
void CopyEmitterMembers(NiPSysEmitter* p,NiPSysEmitter* q,CloningProcess& c){
    c.m_pCloneMap->from=p;
    c.m_pCloneMap->to=q;
}
'''
    arrays = source('src/unmapped/nitarray.cpp')
    code += header[header.index('class NiPSysMeshEmitter :'):header.index('static_assert(')].replace(
        ' override', '').replace('    void GetViewerStrings(NiViewerStringsArray*);', '')
    code += header[header.index('template<class T>'):]
    code += unit[unit.index('using EmitterGeometryPtr'):unit.index('#include "fnv_win32_mesh_emitter.inl"')]
    code += '\n'.join((
        'typedef NiPointer<NiGeometry> GeometryPtr;',
        method(arrays, 'template <> void NiTArray<GeometryPtr, NiTNewInterface<GeometryPtr> >::SetSize('),
        method(arrays, 'template <class T, class TAlloc>\ninline unsigned int NiTArray<T, TAlloc>::SetAtGrow('),
        method(arrays, 'template <> unsigned int NiTArray<GeometryPtr, NiTNewInterface<GeometryPtr> >::AddFirstEmpty('),
        methods[:methods.index('// @fnv 0x00c1f050')],
        methods[methods.index('// @fnv 0x00c1f5f0'):],
    ))
    for i, kind in enumerate(('Vertex','Face','Edge')):
        for skin in (False,True):
            name = ('Skinned' if skin else '') + kind
            args = 'NiSkinnedEmitterData* entry, ' if skin else ''
            code += 'bool NiPSysMeshEmitter::EmitFrom' + name + '(' + args + 'NiGeometry*,NiPoint3&,NiPoint3&){'
            if skin:
                code += 'assert(entry==records.m_pBase[0].m_pObject);'
            code += 'route=' + str(i+1+3*skin) + ';return true;}\n'
    check('mesh_emitter', code + r'''
bool NiPSysMeshEmitter::NiSkinnedEmitterData::EnsureSkinPartition(NiGeometry*) {
    ++builds; return false;
}
int main() {
    {
        NiPointer<NiGeometry> a(new NiGeometry),b(new NiGeometry),c(new NiGeometry);
        auto* first=a.m_pObject;
        auto* second=b.m_pObject;
        Model model{0x80};
        first->m_spModelData.m_pObject=&model;
        NiSkinInstance skin;
        NiPointer<NiObject> part(new NiObject);
        NiPoint3 p{},v{};
        {
            auto* e=static_cast<NiPSysMeshEmitter*>(CreateNiPSysMeshEmitterObject());
            assert(e->geometry.m_usMaxSize==1 && e->geometry.m_usGrowBy==2);
            assert(e->records.m_usMaxSize==0 && e->records.m_usGrowBy==1);
            assert(e->direction.x==1 && !e->direction.y && !e->direction.z);
            e->AddGeometryEmitter(nullptr);
            e->GetPositionAndDirection(p,v);
            assert(!route && !e->geometry.m_usESize && !e->records.m_usSize);
            e->AddGeometryEmitter(first);
            assert(first->refs==2 && model.m_ucKeepFlags==0xb3);
            assert(e->records.m_pBase[0].m_pObject->refs==1);
            unsigned expected[]={1,2,3,2,3,1};
            for(unsigned i=0;i<6;i++){
                e->emissionMode=i;
                e->GetPositionAndDirection(p,v);
                assert(route==expected[i] && !builds);
            }
            first->m_spSkinInstance.m_pObject=&skin;
            e->GetPositionAndDirection(p,v);
            assert(builds==1 && route==4);
            delete e;
            assert(first->refs==1 && !live);
        }

        skin.m_pkSkinMeshPartition=part;
        {
            NiPSysMeshEmitter e;
            NiStream s{};
            s.count=1; s.links[0]=first;
            e.LinkObject(s);
            assert(linked==1 && s.pos==1 && part.m_pObject->refs==3);
            unsigned expected[]={4,5,6,5,6,4};
            for(unsigned i=0;i<6;i++) {
                e.emissionMode=i;
                e.GetPositionAndDirection(p,v);
                assert(route==expected[i] && builds==1);
            }
            e.AddGeometryEmitter(second);
            assert(e.geometry.m_usMaxSize==3 && e.records.m_usMaxSize==2);
            assert(first->refs==2 && second->refs==2);
            e.geometry.SetAt(0,NiPointer<NiGeometry>());
            e.records.SetAt(0,NiPointer<NiPSysMeshEmitter::NiSkinnedEmitterData>());
            assert(first->refs==1 && part.m_pObject->refs==2);
            e.velocityMode=2;
            e.SaveBinary(s);
            assert(s.pos==3 && !s.links[1] && s.links[2]==second);
            assert(s.words[0]==2 && s.words[1]==2 && s.words[2]==5 && s.cursor==6);
            s.cursor=1;
            e.velocityMode=e.emissionMode=0;
            e.direction.x=9;
            e.LoadBinary(s);
            assert(s.cursor==6 && observed==1 && e.direction.x==1);
            assert(e.velocityMode==2 && e.emissionMode==5);
            e.AddGeometryEmitter(first);
            assert(e.geometry.m_usESize==2 && e.geometry.m_usSize==2 && first->refs==2);
            assert(e.records.m_usESize==2 && part.m_pObject->refs==3);
            assert(e.IsEqual(&e) && calls==2);
            Map m{nullptr,nullptr,second,c.m_pObject};
            CloningProcess proc{&m};
            auto* copy=static_cast<NiPSysMeshEmitter*>(e.MakeClone(proc));
            assert(copy->geometry.m_usMaxSize==2 && !copy->geometry.m_usSize);
            assert(copy->velocityMode==2 && copy->emissionMode==5);
            e.ProcessClone(proc);
            assert(processed==1 && first->refs==3 && c.m_pObject->refs==2 && second->refs==2);
            assert(part.m_pObject->refs==4 && !e.IsEqual(copy));
            delete copy;
            e.geometry.SetSize(1);
            assert(second->refs==1 && e.geometry.m_usESize==1);
        }
        assert(!live && first->refs==1 && second->refs==1 && part.m_pObject->refs==2);
    }
    assert(!live && !objects);
}
''', headers=('include/NiTArray.h','include/NiPointer.h','include/NiTObjectArray.h'))


if __name__ == '__main__':
    run()
