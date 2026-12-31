"""Exercise the visibility methods, legacy links and single-interpolator copy."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_visibility_controller import VIS, BOOL


def run():
    vis, boolean = source(VIS), source(BOOL)
    assert 'DAT_01097e8c' not in vis and 'DAT_0109ac54' not in vis
    methods = [method(vis, sig) for sig in (
        'void NiVisController::GetPoseValue(', 'static bool IsSceneTarget(',
        'bool NiVisController::TargetIsRequired(', 'void NiVisController::LoadBinary(',
        'void NiVisController::LinkObject(', 'void NiInterpController::CopyMemberData(',
        'void NiSingleInterpController::CopyMemberData(',
        'inline bool GetVisManagerControlled(', 'inline bool GetVisAppCulled(',
        'inline void SetVisAppCulled(', 'void NiVisController::Update(')]
    check('visibility_controller', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
struct NiRTTI { const NiRTTI* m_pkBaseRTTI; };
namespace FnvStartup { const NiRTTI NiAVObjectRTTI{}; }
struct NiObject {};
struct NiObjectNET : NiObject {
    const NiRTTI* type=nullptr;
    const NiRTTI* GetRTTI() { return type; }
};
struct NiAVObject : NiObjectNET { unsigned m_uFlags; };
struct NiUpdateData { float fTime=99; unsigned before=0x12345678; char pad5=0; char after=77; };
static constexpr float NiInterpController_INVALID_TIME=-FLT_MAX;
struct CloningProcess { int step=0; };
struct NiStream {
    unsigned m_uiNifFileVersion;
    int steps=0;
    NiObject data;
    void ReadLinkID() { assert(steps++==1); }
    NiObject* GetLoadedObject() { assert(steps++==1); return &data; }
};
struct NiInterpolator : NiObject {
    int refs=0, calls=0, collapses=0;
    bool always=false, ok=true, value=true;
    float last=0;
    NiObject* clone=nullptr;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs>0); --refs; }
    bool AlwaysUpdate() { return always; }
    void Collapse() { ++collapses; }
    bool UpdateBool(float t,NiObjectNET*,bool& v) { last=t; ++calls; v=value; return ok; }
    NiObject* CloneObject(CloningProcess& c) { assert(c.step++==1); return clone; }
    bool IsBoolValueSupported() { return ok; }
};
struct NiBoolInterpolator : NiInterpolator {
    NiObject* data;
    explicit NiBoolInterpolator(NiObject* p):data(p) {}
};
struct NiInterpController {
    unsigned short m_uiObjectFlags=0;
    float m_fScaledTime=4;
    NiObjectNET* m_pkTarget=nullptr;
    bool skip=false;
    bool DontDoUpdate(float t) { assert(t==99); return skip; }
    void CopyMemberData(NiInterpController*,CloningProcess&);
};
struct NiSingleInterpController : NiInterpController {
    NiPointer<NiInterpolator> m_spInterpolator;
    void CopyMemberData(NiSingleInterpController*,CloningProcess&);
};
void CopyTimeControllerMembers(NiInterpController* src,int,NiInterpController* dest,CloningProcess& p)
{
    assert(p.step++==0);
    dest->m_fScaledTime=src->m_fScaledTime;
}
struct NiBoolInterpController : NiSingleInterpController {
    void LoadBinary(NiStream& s) { assert(s.steps++==0); }
    void LinkObject(NiStream& s) { assert(s.steps++==0); }
    bool ControlsTransform(NiInterpolator*,unsigned short) const;
};
struct NiVisController : NiBoolInterpController {
    void GetPoseValue(bool&);
    bool TargetIsRequired(NiObjectNET*) const;
    void Update(NiUpdateData&);
    void LoadBinary(NiStream&);
    void LinkObject(NiStream&);
};
''', *methods, method(boolean, 'bool NiBoolInterpController::ControlsTransform('), r'''
int main()
{
    NiInterpolator a, copy, other;
    NiVisController c, d;
    NiAVObject node;
    NiRTTI unrelated{}, child{&FnvStartup::NiAVObjectRTTI};
    assert(!c.TargetIsRequired(nullptr) && !c.TargetIsRequired(&node));
    node.type=&unrelated;
    assert(!c.TargetIsRequired(&node));
    node.type=&child;
    assert(c.TargetIsRequired(&node));
    node.type=&FnvStartup::NiAVObjectRTTI;
    assert(c.TargetIsRequired(&node));

    NiStream old{0x0a010067}, modern{0x0a010068};
    c.LoadBinary(old);
    assert(old.steps==2);
    old.steps=0;
    c.LinkObject(old);
    auto* legacy=static_cast<NiBoolInterpolator*>(c.m_spInterpolator.m_pObject);
    assert(old.steps==2 && legacy && legacy->data==&old.data);
    assert(legacy->refs==1 && legacy->collapses==1);
    c.LoadBinary(modern);
    assert(modern.steps==1);
    modern.steps=0;
    c.LinkObject(modern);
    assert(modern.steps==1 && c.m_spInterpolator.m_pObject==legacy);
    c.m_spInterpolator=static_cast<NiInterpolator*>(nullptr);
    assert(legacy->refs==0);
    delete legacy;

    CloningProcess p;
    d.m_spInterpolator=&other;
    c.CopyMemberData(&d,p);
    assert(p.step==1 && d.m_spInterpolator.m_pObject==&other && other.refs==1);
    p.step=0;
    a.clone=&copy;
    c.m_spInterpolator=&a;
    c.m_fScaledTime=17;
    c.CopyMemberData(&d,p);
    assert(p.step==2 && d.m_fScaledTime==17 && d.m_spInterpolator.m_pObject==&copy);
    assert(other.refs==0 && a.refs==1 && copy.refs==1);

    c.m_pkTarget=&node;
    node.m_uFlags=0xa4;
    NiUpdateData u;
    bool visible=false;
    c.GetPoseValue(visible);
    assert(visible && c.ControlsTransform(&a,0));
    a.value=false;
    c.Update(u);
    c.GetPoseValue(visible);
    assert(!visible && node.m_uFlags==0xa5 && !u.pad5 && a.last==17);
    a.value=true;
    c.Update(u);
    assert(node.m_uFlags==0xa4 && u.pad5==1);
    u.pad5=0;
    c.Update(u);
    assert(node.m_uFlags==0xa4 && !u.pad5 && a.calls==3);
    a.value=a.ok=false;
    assert(!c.ControlsTransform(&a,0));
    c.Update(u);
    assert(node.m_uFlags==0xa4 && !u.pad5 && a.calls==4);
    a.ok=c.skip=true;
    c.Update(u);
    assert(a.calls==4);
    a.always=true;
    c.Update(u);
    assert(node.m_uFlags==0xa5 && !u.pad5 && a.calls==5);
    a.always=false;
    c.m_uiObjectFlags=0x20;
    c.Update(u);
    assert(c.m_fScaledTime==-FLT_MAX && a.last==-FLT_MAX && a.calls==6);
    assert(u.before==0x12345678 && u.after==77);
    return 0;
}
''']), headers=['include/NiPointer.h'])


if __name__ == '__main__':
    run()
