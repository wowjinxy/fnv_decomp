"""Win32: verify modifier clone-map order and the four PC null/fallback paths."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_loaders import PARTICLE


def run():
    units = ('modifier', 'agedeathmodifier', 'bombmodifier', 'volumeemitter', 'vortexfieldmodifier')
    entry = ('NiPSysModifier::ProcessClone(', '__thiscall NiPSysAgeDeathModifier::ProcessClone_00c2f1a0(',
             'NiPSysBombModifier::ProcessClone_00c2e610(', 'NiPSysVolumeEmitter::ProcessClone(',
             'ParticleDragCloneOwner::RemapDragObject(')
    check('particle_clone_map', '\n'.join([r'''
#include <cassert>
class CloningProcess;
struct NiObject { void ProcessClone(CloningProcess&); };
struct NiParticleSystem:NiObject {};
struct NiPSysSpawnModifier:NiObject {};
struct NiAVObject:NiObject {};
struct NiPSysModifier:NiObject {
    NiParticleSystem* m_pkTarget;
    void ProcessClone(CloningProcess&);
};
struct NiPSysAgeDeathModifier:NiPSysModifier {
    NiPSysSpawnModifier* m_pkSpawnModifier;
    void ProcessClone_00c2f1a0(CloningProcess&);
};
struct NiPSysBombModifier:NiPSysModifier {
    NiObject* m_pkBombObj;
    void ProcessClone_00c2e610(CloningProcess&);
};
struct NiPSysVolumeEmitter:NiPSysModifier {
    NiAVObject* m_pkEmitterObj;
    void ProcessClone(CloningProcess&);
};
struct ParticleDragCloneOwner:NiPSysModifier {
    NiObject* m_pkDragObject;
    void RemapDragObject(CloningProcess&);
};
struct Map {
    NiObject *src,*dst,*system,*newSystem,*child,*newChild;
    bool known;
    unsigned reads;
    bool GetAt(NiObject* key,NiObject*& result) {
        switch (++reads) {
        case 1: case 3: assert(key==src);result=dst;return true;
        case 2: assert(key==system);result=newSystem;return true;
        case 4: assert(key==child);
            if(known) result=newChild;
            return known;
        default: assert(false);return false;
        }
    }
};
class CloningProcess {public: Map* m_pCloneMap;};
void NiObject::ProcessClone(CloningProcess& c){
    assert(c.m_pCloneMap->src==this && !c.m_pCloneMap->reads);
}
''',
        *(method(source(PARTICLE + 'nipsys' + unit + '.cpp'), 'void ' + sig)
          for unit, sig in zip(units, entry)),
        r'''
template<class T,class Child>
void exercise(Child* T::*field,void (T::*call)(CloningProcess&),bool lookupNull) {
    NiParticleSystem system{},newSystem{};
    for (int i=0;i<4;++i) {
        T a{},b{};
        a.m_pkTarget=&system;
        Child first{},second{},initial{};
        a.*field=i<2 ? &first : nullptr;
        b.*field=&initial;
        Map map{&a,&b,&system,&newSystem,a.*field,&second,(i%2)==0,0};
        CloningProcess proc{&map};
        (a.*call)(proc);
        assert(b.m_pkTarget==&newSystem && a.m_pkTarget==&system);
        if(i>=2 && !lookupNull) {
            assert(map.reads==3 && b.*field==&initial);
        } else {
            assert(map.reads==4 && b.*field==(map.known ? &second : a.*field));
        }
    }
}
int main(){
    exercise(&NiPSysAgeDeathModifier::m_pkSpawnModifier,&NiPSysAgeDeathModifier::ProcessClone_00c2f1a0,false);
    exercise(&NiPSysBombModifier::m_pkBombObj,&NiPSysBombModifier::ProcessClone_00c2e610,true);
    exercise(&NiPSysVolumeEmitter::m_pkEmitterObj,&NiPSysVolumeEmitter::ProcessClone,false);
    exercise(&ParticleDragCloneOwner::m_pkDragObject,&ParticleDragCloneOwner::RemapDragObject,false);
}
''']))


if __name__ == '__main__':
    run()
