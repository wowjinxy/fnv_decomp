"""Dynamic list and strip tails with sentinel parent stream events and active counts."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_dynamic_triangles import LIST, STRIPS, LIST_HEADER, STRIP_HEADER, NI, SHAPE


def run():
    registry = source(NI + 'nimainsdm.cpp')
    parts = [FIXTURE]
    for kind, unit, header in [('Shape', LIST, LIST_HEADER), ('Strips', STRIPS, STRIP_HEADER)]:
        name = 'NiTri' + kind + 'DynamicData'
        assert f'NiStream::RegisterObjectLoader("{name}", {name}_CreateObject);' in registry
        decl = source(header).split('class ' + name + ' : ', 1)[1]
        parts.append('class ' + name + ' : ' + decl[:decl.index('};') + 2])
        body = source(unit)
        parts.append(body[body.index('const NiRTTI ' + name + '::ms_kRTTI'):])
    assert 'new NiTriShapeDynamicData(' in source(SHAPE)
    check('dynamic_triangles', '\n'.join([*parts, TEST]))


FIXTURE = r'''
#include <cassert>
#include <cstring>
using U = unsigned short;
struct NiPoint3 {};
struct NiColorA {};
struct NiPoint2 {};
enum NiGeometryData__DataFlags { None };
struct NiRTTI { const char* m_pcName; const NiRTTI* parent; NiRTTI(const char* n, const NiRTTI* p):m_pcName(n),parent(p){} };
struct NiViewerStringsArray { int entries; };
void AppendViewerString(NiViewerStringsArray& a, const char*) { ++a.entries; }
const char* NiViewerStrings_NiGetViewerString_Title(const char* t) { return t; }
const char* NiGetViewerString_00a7d490(const char* name, U) {return name;}
struct Binary {
    unsigned m_uiAbsoluteCurrentPos;
    U values[2];
    static unsigned m_pfnRead(Binary* p, void* dst, unsigned n, unsigned* size, unsigned count) {
        assert(n==2 && *size==2 && count==1 && p->m_uiAbsoluteCurrentPos<4);
        std::memcpy(dst,&p->values[p->m_uiAbsoluteCurrentPos/2],2);
        return 2;
    }
    static unsigned m_pfnWrite(Binary* p, const void* src, unsigned n, unsigned* size, unsigned count) {
        assert(n==2 && *size==2 && count==1 && p->m_uiAbsoluteCurrentPos<4);
        std::memcpy(&p->values[p->m_uiAbsoluteCurrentPos/2],src,2);
        return 2;
    }
};
struct NiStream { Binary *m_pkIstr, *m_pkOstr; };
struct NiObject {
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const=0;
    virtual bool IsEqual(NiObject* p) const {return p && GetRTTI()==p->GetRTTI();}
    virtual void GetViewerStrings(NiViewerStringsArray* s) { ++s->entries; }
    virtual void LoadBinary(NiStream& stream) {assert(stream.m_pkIstr->m_uiAbsoluteCurrentPos==0);}
    virtual void SaveBinary(NiStream& stream) {assert(stream.m_pkOstr->m_uiAbsoluteCurrentPos==0);}
};
struct NiGeometryData : NiObject {
    U m_usVertices=0, m_usTriangles=0;
    virtual void SetActiveVertexCount(U)=0;
    virtual U GetVertexCount()=0;
    virtual void SetActiveTriangleCount(U)=0;
    virtual U GetNumTriangles()=0;
    virtual void GetStripData(U*, const U**, const U**, unsigned*)=0;
};
struct NiTriShapeData : NiGeometryData {
    static const NiRTTI ms_kRTTI;
    U *m_pusTriList=nullptr, parentV=0, parentT=0;
    unsigned m_uiTriListLength=0;
    NiTriShapeData() = default;
    NiTriShapeData(U v, NiPoint3*, NiPoint3*, NiColorA*, NiPoint2*, U, NiGeometryData__DataFlags, U t, U* p)
      :m_pusTriList(p),parentV(v),parentT(t) {}
};
struct NiTriStripsData : NiGeometryData {
    static const NiRTTI ms_kRTTI;
    U m_usStrips=0, *m_pusStripLengths=nullptr, *m_pusStripLists=nullptr;
    NiTriStripsData() = default;
    NiTriStripsData(U v, NiPoint3*, NiPoint3*, NiColorA*, NiPoint2*, U, NiGeometryData__DataFlags, U t, U n, U* l, U* p)
      :m_usStrips(n),m_pusStripLengths(l),m_pusStripLists(p) { m_usVertices=v; m_usTriangles=t; }
};
const NiRTTI NiTriShapeData::ms_kRTTI("shape",nullptr);
const NiRTTI NiTriStripsData::ms_kRTTI("strips",nullptr);
'''

TEST = r'''
void exercise(NiGeometryData* src, NiGeometryData* dst, const NiRTTI* parent) {
    assert(!dst->GetNumTriangles() && !dst->GetVertexCount());
    assert(!src->IsEqual(nullptr) && !src->IsEqual(dst));
    assert(src->GetRTTI()->parent==parent);
    Binary buf{};
    NiStream stream{&buf,&buf};
    src->SaveBinary(stream);
    assert(buf.m_uiAbsoluteCurrentPos==4 && buf.values[0]==9 && buf.values[1]==4);
    buf.m_uiAbsoluteCurrentPos=0;
    dst->LoadBinary(stream);
    assert(buf.m_uiAbsoluteCurrentPos==4 && dst->GetVertexCount()==9 && dst->GetNumTriangles()==4);
    assert(src->IsEqual(dst));
    dst->SetActiveVertexCount(8);
    assert(!src->IsEqual(dst));
    dst->SetActiveVertexCount(9);
    NiViewerStringsArray lines{};
    dst->GetViewerStrings(&lines);
    assert(lines.entries==4);
}
int main() {
    U lengths[]={8,6}, indices[18]{};
    NiTriShapeDynamicData a(13,nullptr,nullptr,nullptr,nullptr,1,None,6,indices,9,4);
    assert(a.parentV==9 && a.parentT==4 && a.m_usVertices==13 && a.m_usTriangles==6);
    assert(a.m_uiTriListLength==18 && a.m_pusTriList==indices);
    NiTriStripsDynamicData b(13,nullptr,nullptr,nullptr,nullptr,1,None,6,2,lengths,indices,9,4);
    assert(b.m_usVertices==13 && b.m_usTriangles==6 && b.m_pusStripLists==indices);
    assert(!a.IsEqual(&b));
    auto list=static_cast<NiTriShapeDynamicData*>(NiTriShapeDynamicData_CreateObject());
    auto strip=static_cast<NiTriStripsDynamicData*>(NiTriStripsDynamicData_CreateObject());
    exercise(&a,list,&NiTriShapeData::ms_kRTTI);
    strip->m_usStrips=2;
    strip->m_pusStripLengths=lengths;
    exercise(&b,strip,&NiTriStripsData::ms_kRTTI);
    assert(lengths[0]==8 && lengths[1]==6);
    strip->SetActiveTriangleCount(3);
    assert(lengths[0]==3 && lengths[1]==6 && !b.IsEqual(strip));
    delete list;
    delete strip;
}
'''


if __name__ == '__main__':
    run()
