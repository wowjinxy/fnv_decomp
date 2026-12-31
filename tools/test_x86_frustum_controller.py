"""Win32 FOV virtuals: apply production methods to recording camera/stream peers."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_targets import ANIM


def run():
    fov = source(ANIM + 'bsfrustumfovcontroller.cpp')
    base = source(ANIM + 'nifloatinterpcontroller.cpp')
    assert 'DAT_0109780c' not in fov and 'pkCamera->UpdateViewFrustum(kFrustum);' in fov
    assert 'new (p) BSFrustumFOVController' in fov
    bodies = []
    for unit, cls in ((base, 'NiFloatInterpController'), (fov, 'BSFrustumFOVController')):
        for result, name in (('bool', 'RegisterStreamables'), ('void', 'SaveBinary'), ('bool', 'IsEqual'),
                             ('void', 'LoadBinary'), ('void', 'GetViewerStrings'), ('const NiRTTI*', 'GetRTTI')):
            bodies.append(method(unit, f'{result} {cls}::{name}('))
    check('fov_controller', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
struct NiRTTI { const char* m_pcName; const NiRTTI* m_pkBaseRTTI; };
namespace FnvControllerTypes { const NiRTTI Float{"Float",nullptr}; }
const NiRTTI BSFrustumFOVController_ms_RTTI{"FOV",&FnvControllerTypes::Float};
struct NiObject {};
struct NiObjectNET : NiObject {
    const NiRTTI* type=nullptr;
    const NiRTTI* GetRTTI() { return type; }
};
struct NiCamera : NiObjectNET {
    static inline const NiRTTI ms_kRTTI{"Camera",nullptr};
    struct { float m_fRightBound; } m_kViewFrustum;
};
struct NiStream {
    unsigned m_uiNifFileVersion;
    int step=0;
    void ReadLinkID() { assert(step++==1); }
};
struct NiViewerStringsArray { unsigned count=0; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
void AppendViewerString(NiViewerStringsArray& v,const char* s) {
    const char* expected[]={"Single","Float","FOV"};
    assert(v.count<3 && !strcmp(s,expected[v.count++]));
}
struct NiSingleInterpController : NiObject {
    NiObjectNET* m_pkTarget=nullptr;
    bool allow=false;
    void LoadBinary(NiStream& stream) { assert(stream.step++==0); }
    void SaveBinary(NiStream& stream) { assert(stream.step++==0); }
    bool IsEqual(NiObject* obj) const { return obj==this; }
    bool RegisterStreamables(NiStream&) { return allow; }
    void GetViewerStrings(NiViewerStringsArray* v) { AppendViewerString(*v,"Single"); }
};
#define STREAM_SLOTS \
    void LoadBinary(NiStream&); void SaveBinary(NiStream&); bool IsEqual(NiObject*) const; \
    bool RegisterStreamables(NiStream&); void GetViewerStrings(NiViewerStringsArray*); const NiRTTI* GetRTTI() const;
struct NiFloatInterpController : NiSingleInterpController { STREAM_SLOTS };
struct BSFrustumFOVController : NiFloatInterpController {
    STREAM_SLOTS
    void UpdateFloatValue(float*);
    bool TargetIsRequired(NiObjectNET*) const;
};
''', *bodies, method(fov, 'void BSFrustumFOVController::UpdateFloatValue('),
        method(fov, 'bool BSFrustumFOVController::TargetIsRequired('), r'''
int main() {
    BSFrustumFOVController c;
    for(unsigned version=0x0a010067;version<=0x0a010069;++version) {
        NiStream s{version};
        c.LoadBinary(s);
        assert(s.step==(version==0x0a010067 ? 2 : 1));
        s.step=0;
        c.SaveBinary(s);
        assert(s.step==1);
        c.allow=false; assert(!c.RegisterStreamables(s));
        c.allow=true; assert(c.RegisterStreamables(s));
    }
    assert(c.IsEqual(&c) && !c.IsEqual(nullptr));
    NiViewerStringsArray lines;
    c.GetViewerStrings(&lines);
    assert(lines.count==3 && c.GetRTTI()->m_pkBaseRTTI==c.NiFloatInterpController::GetRTTI());
    NiCamera camera;
    NiRTTI derived{"Child",&NiCamera::ms_kRTTI}, impostor{"Camera",nullptr};
    assert(!c.TargetIsRequired(nullptr) && !c.TargetIsRequired(&camera));
    camera.type=&impostor; assert(!c.TargetIsRequired(&camera));
    camera.type=&NiCamera::ms_kRTTI; assert(c.TargetIsRequired(&camera));
    camera.type=&derived; assert(c.TargetIsRequired(&camera));
    c.m_pkTarget=&camera;
    float out[]={-7,0,9}, in[]={0,1,-1,.5f,2.0f};
    for(float bound:in) {
        camera.m_kViewFrustum.m_fRightBound=bound;
        c.UpdateFloatValue(&out[1]);
        assert(out[0]==-7 && out[2]==9);
        assert(fabs(out[1]-2.0*atan(double(bound)))<2e-7);
    }
}
''']))


if __name__ == '__main__':
    run()
