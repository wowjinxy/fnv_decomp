"""Win32 geometry copy order, callback-visible releases and owned slots."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_geometry_lifetime import GEOMETRY


def run():
    geom = source(GEOMETRY)
    assert 'NiGeometry* IsGeometry() const override' in source('include/NiGeometry.h')
    check('geometry_lifetime', '\n'.join([r'''
#include <cassert>
#include <intrin.h>
#include <new>
#define FNV_X86_POINTER_DTOR
#include "NiPointer.h"
#define FnvWin32InterlockedIncrement _InterlockedIncrement
#define FnvWin32InterlockedDecrement _InterlockedDecrement
static unsigned trace;
static void event(unsigned n) { trace = 10*trace+n; }
struct NiGeometry;
static NiGeometry* owner;
struct NiGeometryData {
    unsigned m_uiRefCount=0;
    int tag;
    void DeleteThis();
    void DecRefCount() { if(!--m_uiRefCount) DeleteThis(); }
};
static NiGeometryData restored{0,3};
struct NiSkinInstance {
    unsigned m_uiRefCount=0;
    void DeleteThis();
    void DecRefCount() { if(!--m_uiRefCount) DeleteThis(); }
};
struct CloningProcess {};
struct NiAVObject {
    virtual ~NiAVObject() {event(5);}
    void CopyMembers_00a5ac90(NiAVObject*, CloningProcess&) {event(7);}
};
struct NiPropertyState {
    void NiPropertyState_dtor() {event(4);}
};
''',
        geom[geom.index('template <class T> inline NiPointer<T>::NiPointer()'):geom.index('class NiPropertyNode')],
        r'''
struct NiGeometry : NiAVObject {
    struct PropertySlots : NiPropertyState { ~PropertySlots(); };
    PropertySlots m_PropertyState;
    NiPointer<NiGeometryData> m_spModelData;
    NiPointer<NiSkinInstance> m_spSkinInstance;
    void* m_spShader;
    NiGeometry(NiGeometryData*);
    ~NiGeometry() override;
    void CopyMemberData(NiGeometry*, CloningProcess*);
    virtual void ReplaceModelData(NiGeometryData* p) { event(6); m_spModelData=p; }
};
void NiGeometryData::DeleteThis() {
    assert(owner->m_spModelData.m_pObject==this);
    event(tag);
}
void NiSkinInstance::DeleteThis() {
    assert(!owner->m_spModelData.m_pObject && owner->m_spSkinInstance.m_pObject==this);
    event(2);
    owner->m_spModelData=&restored;
}
''',
        *(method(geom, sig) for sig in ('NiGeometry::NiGeometry(NiGeometryData*',
            'NiGeometry::~NiGeometry()', 'NiGeometry::PropertySlots::~PropertySlots()',
            'void NiGeometry::CopyMemberData(')),
        r'''
int main() {
    NiGeometryData model{0,1};
    NiSkinInstance skin{};
    {
        NiGeometry src(&model);
        owner=&src;
        assert(!src.m_spSkinInstance.m_pObject && !src.m_spShader && model.m_uiRefCount==1);
        {
            NiGeometry dest(nullptr);
            CloningProcess process;
            src.CopyMemberData(&dest,&process);
            assert(trace==67 && model.m_uiRefCount==2 && dest.m_spModelData.m_pObject==&model);
        }
        assert(trace==6745 && model.m_uiRefCount==1);
        trace=0;
        src.m_spSkinInstance=&skin;
    }
    assert(trace==12345 && !model.m_uiRefCount && !skin.m_uiRefCount && !restored.m_uiRefCount);
    trace=0;
    { NiGeometry empty(nullptr); }
    assert(trace==45);
}
''']), ('include/NiPointer.h',))


if __name__ == '__main__':
    run()
