"""Win32 light dimmer controller: null targets, revision and callback order."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_light_controllers import ANIM


def run():
    sdm = source(ANIM + 'nianimationsdm.cpp')
    assert 'NiStream::RegisterObjectLoader(s_sz38, NiLightDimmerController_CreateObject);' in sdm
    assert 'NiStream::UnregisterObjectLoader(s_sz38);' in sdm
    unit = source(ANIM + 'nilightdimmercontroller.cpp')
    assert 'DAT_01098ccc' not in unit and 'ReadLinkID' not in unit
    bodies = [method(unit, 'NiObject* __cdecl NiLightDimmerController_CreateObject(')]
    for ret, name in [('const NiRTTI*', 'GetRTTI'), ('NiObject*', 'MakeClone'), ('void', 'GetViewerStrings'),
                      ('void', 'Update'), ('bool', 'TargetIsRequired'), ('void', 'UpdateFloatValue')]:
        bodies.append(method(unit, f'{ret} NiLightDimmerController::{name}('))
    check('light_dimmer', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#include <new>
struct NiRTTI { const char* m_pcName; const NiRTTI* m_pkBaseRTTI; };
namespace FnvLightTypes { const NiRTTI Light{"Light",nullptr}; }
namespace FnvControllerTypes { const NiRTTI Dimmer{"Dimmer",nullptr}; }
struct NiObject {};
struct NiObjectNET : NiObject {
    const NiRTTI* type=nullptr;
    unsigned casts=0;
    const NiRTTI* GetRTTI() const { return type; }
    NiObject* DynamicCast(const NiRTTI* t) {
        assert(t==&FnvLightTypes::Light); ++casts; return this;
    }
};
struct NiLight : NiObjectNET {
    float m_fDimmer=1.25f;
    unsigned revID=0xffffffffu;
};
struct NiUpdateData { float fTime; };
constexpr float NiInterpController_INVALID_TIME=-FLT_MAX;
struct CloningProcess { NiObject* dest=nullptr; int copies=0; };
struct NiViewerStringsArray { int count=0; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
void AppendViewerString(NiViewerStringsArray& a, const char* s) {
    assert(a.count++==1 && s==FnvControllerTypes::Dimmer.m_pcName);
}
struct NiMemObject {
    static inline bool fail=false;
    static void* operator new(size_t n) noexcept { return fail ? nullptr : ::operator new(n); }
};
struct Sample {
    bool always=false, success=false;
    int calls=0, checks=0;
    NiObjectNET* seen=nullptr;
    NiObjectNET** slot=nullptr;
    NiObjectNET* replace=nullptr;
    float time=0;
    bool AlwaysUpdate() { ++checks; return always; }
    bool UpdateFloat(float t, NiObjectNET* p, float& f) {
        ++calls; seen=p; time=t; f=2.f;
        if (slot) *slot=replace;
        return success;
    }
};
struct NiFloatInterpController : NiObject {
    NiObjectNET* m_pkTarget=nullptr;
    unsigned m_uiObjectFlags=0;
    float m_fScaledTime=18.f;
    struct { Sample* m_pObject=nullptr; } m_spInterpolator;
    bool skip=false;
    int queries=0;
    bool DontDoUpdate(float f) { assert(f==3.f); ++queries; return skip; }
    void CopyMemberData(NiFloatInterpController* d, CloningProcess* c) { ++c->copies; c->dest=d; }
    void GetViewerStrings(NiViewerStringsArray* a) { assert(a->count++==0); }
};
struct NiLightDimmerController : NiFloatInterpController {
    const NiRTTI* GetRTTI() const;
    NiObject* MakeClone(CloningProcess&);
    void GetViewerStrings(NiViewerStringsArray*);
    void Update(NiUpdateData&);
    bool TargetIsRequired(NiObjectNET*) const;
    void UpdateFloatValue(float*);
};
''', *bodies, r'''
int main() {
    auto* c=static_cast<NiLightDimmerController*>(NiLightDimmerController_CreateObject());
    assert(c && c->GetRTTI()==&FnvControllerTypes::Dimmer);
    NiViewerStringsArray viewer;
    c->GetViewerStrings(&viewer);
    assert(viewer.count==2);
    CloningProcess process;
    auto* other=static_cast<NiLightDimmerController*>(c->MakeClone(process));
    assert(other && other!=c && process.dest==other && process.copies==1);
    delete other;
    NiMemObject::fail=true;
    assert(!c->MakeClone(process) && !process.dest && process.copies==2);
    NiLight a,b;
    float value=-1.f;
    c->UpdateFloatValue(&value);
    assert(value==-1.f && !c->TargetIsRequired(nullptr) && !c->TargetIsRequired(&a));
    NiRTTI derived{"spot",&FnvLightTypes::Light}, wrong{"Light",nullptr};
    a.type=&derived; b.type=&wrong;
    assert(c->TargetIsRequired(&a) && !c->TargetIsRequired(&b));
    b.type=&FnvLightTypes::Light;
    assert(c->TargetIsRequired(&b));
    c->m_pkTarget=&a;
    c->UpdateFloatValue(&value);
    assert(value==1.25f);
    NiUpdateData now{3.f};
    c->skip=true;
    c->Update(now);
    Sample sample;
    c->m_spInterpolator.m_pObject=&sample;
    c->Update(now);
    assert(!sample.calls && sample.checks==1);
    sample.always=true;
    c->Update(now);
    assert(sample.calls==1 && sample.time==18.f && !a.casts);
    c->skip=false;
    sample.success=true;
    sample.slot=&c->m_pkTarget;
    c->Update(now);
    assert(sample.seen==&a && !c->m_pkTarget && !a.casts);
    c->Update(now);
    assert(!sample.seen && sample.calls==3);
    c->m_pkTarget=&a;
    sample.replace=&b;
    c->m_uiObjectFlags=0x20;
    c->Update(now);
    assert(sample.seen==&a && !a.casts && a.m_fDimmer==1.25f && sample.time==-FLT_MAX);
    assert(b.casts==1 && !b.revID && b.m_fDimmer==2.f);
    c->Update(now);
    assert(b.casts==2 && b.revID==1 && sample.checks==2 && c->queries==5);
    delete c;
}
''']))


if __name__ == '__main__':
    run()
