"""Win32 stream loader types, clone dispatch, viewer order and triangle addressing."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_scene_state import NI


def run():
    base, shape, screen, sdm = (source(NI + name + '.cpp') for name in (
        'nitribasedgeom_iso_variant', 'nitrishape', 'niscreenelements_o2_variant', 'nimainsdm'))
    legacy = source(NI + 'nioldscreenspace.cpp')
    for key, loader in [('NiTriShape', 'NiTriShape::CreateObject'),
                        ('NiScreenGeometry', 'NiScreenGeometry_CreateObject'),
                        ('NiScreenElements', 'NiScreenElements_CreateObject')]:
        assert sdm.count(f'NiStream::RegisterObjectLoader("{key}", {loader});') == 1
    # Instrument the parent copy and viewer sinks in an isolated hierarchy.
    check('triangle_objects', '\n'.join([r'''
#include <cassert>
#include <string>
struct NiPoint3 { float x,y,z; };
struct NiTriBasedGeomData {};
struct NiTriShapeData : NiTriBasedGeomData {
    NiPoint3* m_pkVertex;
    unsigned short* indices;
    unsigned short* GetTriangleList() {return indices;}
};
struct NiScreenElementsData : NiTriShapeData {};
struct NiRTTI {const char* m_pcName;};
using NiViewerStringsArray = std::string;
static const char* NiViewerStrings_NiGetViewerString_Title(const char* s) {return s;}
static void AppendViewerString(std::string& out, const char* s) {out+=s;}
struct CloningProcess {int copied=0;};
struct NiObject {
    virtual ~NiObject()=default;
    virtual NiObject* MakeClone(CloningProcess&)=0;
    virtual const NiRTTI* GetRTTI() const=0;
    virtual void GetViewerStrings(NiViewerStringsArray*)=0;
};
struct NiGeometry : NiObject {
    struct {NiTriBasedGeomData* m_pObject;} m_spModelData;
    NiGeometry(NiTriBasedGeomData* d=nullptr):m_spModelData{d}{}
    void CopyMemberData(NiGeometry* d, CloningProcess* c) {
        ++c->copied;
        assert(!d->m_spModelData.m_pObject);
        d->m_spModelData=m_spModelData;
    }
    void GetViewerStrings(std::string* s) override {*s+="G";}
};
#define IDENTITY(C) \
    inline static const NiRTTI ms_kRTTI{#C}; \
    C(); ~C() override; \
    const NiRTTI* GetRTTI() const override; \
    void GetViewerStrings(std::string*) override
struct NiTriBasedGeom : NiGeometry {
    IDENTITY(NiTriBasedGeom);
    NiTriBasedGeom(NiTriBasedGeomData*) throw();
    NiTriBasedGeom* IsTriBasedGeometry() const;
    void CopyMemberData(NiTriBasedGeom*,CloningProcess*);
};
struct NiTriShape : NiTriBasedGeom {
    IDENTITY(NiTriShape);
    NiTriShape(NiTriShapeData*);
    NiTriShape* IsTriShape() const;
    static NiObject* CreateObject();
    void CopyMemberData(NiTriShape*,CloningProcess*);
    NiObject* MakeClone(CloningProcess&) override;
    void GetTrianglePoints(unsigned short,NiPoint3**,NiPoint3**,NiPoint3**);
};
struct NiScreenElements : NiTriShape {
    IDENTITY(NiScreenElements);
    NiScreenElements(NiScreenElementsData*);
    NiObject* MakeClone(CloningProcess&) override;
};
struct NiScreenGeometry : NiTriShape {
    IDENTITY(NiScreenGeometry);
    NiObject* MakeClone(CloningProcess&) override;
};
''',
        *(unit[unit.index(cls+'::'+cls+'() = default;'):
               unit.index('\n}', unit.index('void '+cls+'::GetViewerStrings(')) + 2]
          for unit, cls in ((base, 'NiTriBasedGeom'), (shape, 'NiTriShape'), (screen, 'NiScreenElements'),
                            (legacy, 'NiScreenGeometry'))),
        *(unit[unit.index(ctor):unit.index('{}', unit.index(ctor)) + 2] for unit, ctor in (
            (shape, 'NiTriBasedGeom::NiTriBasedGeom(NiTriBasedGeomData*'),
            (shape, 'NiTriShape::NiTriShape(NiTriShapeData*'),
            (screen, 'NiScreenElements::NiScreenElements(NiScreenElementsData*'))),
        method(base, 'NiTriBasedGeom* NiTriBasedGeom::IsTriBasedGeometry('),
        method(base, 'void NiTriBasedGeom::CopyMemberData('),
        method(shape, 'NiTriShape* NiTriShape::IsTriShape('),
        method(shape, 'NiObject* NiTriShape::CreateObject('),
        method(shape, 'void NiTriShape::CopyMemberData('),
        method(shape, 'NiObject* NiTriShape::MakeClone('),
        method(shape, 'void NiTriShape::GetTrianglePoints('),
        method(screen, 'NiObject* __cdecl NiScreenElements_CreateObject('),
        method(screen, 'NiObject* NiScreenElements::MakeClone('),
        method(legacy, 'NiObject* __cdecl NiScreenGeometry_CreateObject('),
        method(legacy, 'NiObject* NiScreenGeometry::MakeClone('),
        r'''
int main() {
    NiScreenElementsData data;
    NiPoint3 vertices[3]{};
    static unsigned short indices[65536]{};
    indices[65535]=2; indices[0]=1; indices[1]=0;
    data.indices=indices;
    data.m_pkVertex=vertices;
    NiScreenElements screen(&data);
    NiTriShape shape(&data);
    NiPoint3 *a,*b,*c;
    screen.GetTrianglePoints(21845,&a,&b,&c);
    assert(a==vertices+2 && b==vertices+1 && c==vertices);
    CloningProcess process;
    NiScreenGeometry legacy;
    legacy.m_spModelData.m_pObject=&data;
    NiObject* objects[]={NiTriShape::CreateObject(),NiScreenElements_CreateObject(),NiScreenGeometry_CreateObject()};
    NiTriShape* originals[]={&shape,&screen,&legacy};
    const char* names[]={"","NiScreenElements","NiScreenGeometry"};
    for(int i=0;i<3;++i) {
        auto* obj=objects[i];
        auto* src=originals[i];
        assert(src->IsTriShape()==src && src->IsTriBasedGeometry()==src);
        assert(!static_cast<NiTriShape*>(obj)->m_spModelData.m_pObject);
        assert(obj->GetRTTI()==src->GetRTTI());
        auto* clone=src->MakeClone(process);
        assert(clone!=src && clone->GetRTTI()==obj->GetRTTI());
        assert(static_cast<NiTriShape*>(clone)->m_spModelData.m_pObject==&data);
        std::string text;
        clone->GetViewerStrings(&text);
        assert(text==std::string("GNiTriBasedGeomNiTriShape")+names[i]);
        delete obj;
        delete clone;
    }
    assert(process.copied==3);
}
''']))


if __name__ == '__main__':
    run()
