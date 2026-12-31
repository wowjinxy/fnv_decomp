"""Exercise the generated alpha methods with recording Win32 stream and animation peers."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_float_slots import ALPHA, ANIM


def run():
    sdm = source(ANIM + 'nianimationsdm.cpp')
    assert 'NiStream::RegisterObjectLoader(s_sz00, NiAlphaController_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader(s_sz00);' in sdm
    unit = source(ALPHA)
    assert 'DAT_0109a76c' not in unit and 'NiTransformController' not in unit
    assert 'NiAlphaController::ms_RTTI("NiAlphaController", &FnvControllerTypes::Float)' in unit
    assert 'NiMaterialProperty::ms_RTTI("NiMaterialProperty", &NiProperty::ms_RTTI)' in source(
        'src/gamebryo2.2/corelibs/nimain/niloddata.cpp')
    bodies = [method(unit, 'NiObject* __cdecl NiAlphaController_CreateObject(')]
    for ret, name in [('const NiRTTI*', 'GetRTTI'), ('NiObject*', 'MakeClone'), ('void', 'LoadBinary'),
                      ('void', 'LinkObject'), ('void', 'GetViewerStrings'), ('void', 'Update'),
                      ('bool', 'TargetIsRequired'), ('void', 'UpdateFloatValue')]:
        bodies.append(method(unit, f'{ret} NiAlphaController::{name}('))
    check('alpha_loader', '\n'.join([r'''
#include <cassert>
#include <new>
#include <cfloat>
#include <cstring>
struct NiRTTI { const char* m_pcName; const NiRTTI* m_pkBaseRTTI; };
struct NiObject {};
struct NiObjectNET : NiObject {
    const NiRTTI* type=nullptr;
    const NiRTTI* GetRTTI() const { return type; }
};
struct NiMaterialProperty : NiObjectNET {
    static inline const NiRTTI ms_RTTI{"NiMaterialProperty", nullptr};
    float m_fAlpha=0.625f;
    unsigned m_uiRevID=9;
};
struct NiFloatData : NiObject {};
struct NiUpdateData { float fTime; };
constexpr float NiInterpController_INVALID_TIME=-FLT_MAX;
struct NiStream {
    unsigned m_uiNifFileVersion;
    int reads=0, links=0;
    NiFloatData data;
    void ReadLinkID() { assert(reads++==1); }
    NiObject* GetLoadedObject() { assert(links++==1); return &data; }
};
struct NiFloatInterpolator {
    NiFloatData* data;
    int collapses=0, updates=0, checks=0;
    bool always=false, success=false;
    float time=0;
    NiObjectNET* target=nullptr;
    explicit NiFloatInterpolator(NiFloatData* d): data(d) {}
    void Collapse() { ++collapses; }
    bool AlwaysUpdate() { ++checks; return always; }
    bool UpdateFloat(float t, NiObjectNET* obj, float& value) {
        ++updates; time=t; target=obj; value=0.25f; return success;
    }
};
struct CloningProcess { NiObject* dest=nullptr; unsigned calls=0; };
struct NiViewerStringsArray { int count=0; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
void AppendViewerString(NiViewerStringsArray& array,const char* name) {
    assert(array.count++==1 && !strcmp(name,"NiAlphaController"));
}
struct NiMemObject {
    static inline bool fail=false;
    static void* operator new(size_t n) noexcept { return fail ? nullptr : ::operator new(n); }
};
struct NiFloatInterpController : NiObject {
    NiObjectNET* m_pkTarget=nullptr;
    unsigned m_uiObjectFlags=0;
    float m_fScaledTime=42.f;
    bool skip=false;
    int queries=0;
    struct Ptr {
        NiFloatInterpolator* m_pObject=nullptr;
        void operator=(NiFloatInterpolator* p) { m_pObject=p; }
    } m_spInterpolator;
    bool DontDoUpdate(float t) { ++queries; assert(t==7.f); return skip; }
    void LoadBinary(NiStream& s) { assert(s.reads++==0); }
    void LinkObject(NiStream& s) { assert(s.links++==0); }
    void CopyMemberData(NiFloatInterpController* d, CloningProcess* cp) { cp->dest=d; ++cp->calls; }
    void GetViewerStrings(NiViewerStringsArray* a) { assert(a->count++==0); }
};
struct NiAlphaController : NiFloatInterpController {
    static inline const NiRTTI ms_RTTI{"NiAlphaController",nullptr};
    const NiRTTI* GetRTTI() const;
    NiObject* MakeClone(CloningProcess&);
    void LoadBinary(NiStream&);
    void LinkObject(NiStream&);
    void GetViewerStrings(NiViewerStringsArray*);
    bool TargetIsRequired(NiObjectNET*) const;
    void UpdateFloatValue(float*);
    void Update(NiUpdateData&);
};
''', *bodies, r'''
int main() {
    auto* c=static_cast<NiAlphaController*>(NiAlphaController_CreateObject());
    assert(c && c->GetRTTI()==&NiAlphaController::ms_RTTI);
    NiViewerStringsArray array;
    c->GetViewerStrings(&array);
    assert(array.count==2);
    CloningProcess cp;
    auto* clone=static_cast<NiAlphaController*>(c->MakeClone(cp));
    assert(clone && clone!=c && cp.dest==clone && cp.calls==1);
    delete clone;
    NiMemObject::fail=true;
    assert(!NiAlphaController_CreateObject());
    assert(!c->MakeClone(cp) && cp.calls==2 && !cp.dest);
    NiMemObject::fail=false;
    for (unsigned version=0xa010067;version<=0xa010069;++version) {
        NiStream s{version};
        c->LoadBinary(s);
        c->LinkObject(s);
        auto*& p=c->m_spInterpolator.m_pObject;
        if(version==0xa010067) {
            assert(s.reads==2 && s.links==2 && p && p->data==&s.data && p->collapses==1);
            delete p; p=nullptr;
        } else assert(s.reads==1 && s.links==1 && !p);
    }
    NiMaterialProperty m;
    NiRTTI child{"child",&m.ms_RTTI}, wrong{"NiMaterialProperty",nullptr};
    assert(!c->TargetIsRequired(nullptr) && !c->TargetIsRequired(&m));
    m.type=&wrong;
    assert(!c->TargetIsRequired(&m));
    m.type=&m.ms_RTTI;
    assert(c->TargetIsRequired(&m));
    m.type=&child;
    assert(c->TargetIsRequired(&m));
    c->m_pkTarget=&m;
    float value=0;
    c->UpdateFloatValue(&value);
    assert(value==0.625f && m.m_uiRevID==9);
    NiUpdateData update{7.f};
    c->skip=true;
    c->Update(update);
    NiFloatInterpolator sample(nullptr);
    c->m_spInterpolator=&sample;
    c->Update(update);
    assert(!sample.updates && sample.checks==1);
    sample.always=true;
    c->Update(update);
    assert(sample.updates==1 && sample.time==42.f && sample.target==&m);
    assert(m.m_uiRevID==9 && m.m_fAlpha==value);
    c->skip=false;
    sample.success=true;
    c->Update(update);
    assert(m.m_uiRevID==10 && m.m_fAlpha==0.25f && sample.checks==2);
    c->m_uiObjectFlags=0x20;
    c->Update(update);
    assert(m.m_uiRevID==11 && sample.time==-FLT_MAX && c->queries==4 && sample.updates==3);
    delete c;
}
''']))


if __name__ == '__main__':
    run()
