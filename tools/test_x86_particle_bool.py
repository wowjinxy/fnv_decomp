"""Exercise the PC Boolean controller with the shared isolated particle boundaries."""
from pathlib import Path

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_particle_float import FIXTURE
from x86_particle_loaders import PARTICLE, SDM


INTERPOLATORS = r'''
struct NiBoolInterpolator : NiInterpolator {
    static const NiRTTI ms_RTTI;
    bool value;
    explicit NiBoolInterpolator(bool v):value(v){}
    void SetPoseValue(bool v) {value=v;}
    const NiRTTI* GetRTTI() const override {return &ms_RTTI;}
    bool IsBoolValueSupported() override {return true;}
    bool UpdateBool(float time,NiObjectNET* target,bool& out) override {
        ++calls; last=time; obj=target; out=value; return ok;
    }
};
const NiRTTI NiBoolInterpolator::ms_RTTI("bool",nullptr);
struct NiBoolTimelineInterpolator : NiBoolInterpolator {
    NiBoolData* data;
    explicit NiBoolTimelineInterpolator(NiBoolData* p):NiBoolInterpolator(false),data(p){}
};
struct NiBlendBoolInterpolator : NiBlendInterpolator {
    bool manager; float threshold; unsigned char size;
    NiBlendBoolInterpolator(bool m,float t,unsigned char n):manager(m),threshold(t),size(n){}
};
'''

TEST = r'''
int main()
{
    using namespace fnv_00c29d00;
    NiMemObject::fail=true;
    assert(!NiPSysModifierActiveCtlr_CreateObject());
    NiMemObject::fail=false;
    auto* p=static_cast<NiPSysModifierBoolCtlr*>(NiPSysModifierActiveCtlr_CreateObject());
    assert(!p->m_pkModifier && p->GetRTTI()==&NiPSysModifierActiveCtlr::ms_RTTI);
    assert(p->GetRTTI()->m_pkBaseRTTI==&NiPSysModifierBoolCtlr::ms_RTTI);
    NiPSysModifier mod{};
    NiParticleSystem system;
    p->m_pkTarget=&system;
    assert(!p->TargetIsRequired(&system) && !system.queries);
    p->m_kModifierName.m_kHandle="any";
    assert(!p->TargetIsRequired(nullptr));
    assert(!p->TargetIsRequired(&system) && system.queries==1);
    system.mod=&mod;
    assert(p->TargetIsRequired(&system) && system.queries==3);
    p->m_pkModifier=&mod;
    auto* pose=static_cast<NiBoolInterpolator*>(p->GetInterpolatorAtIndex(7));
    NiInterpolator unsupported;
    assert(!pose->value && p->ControlsTransform(pose,0) && !p->ControlsTransform(&unsupported,0));
    p->SetTargetValue(false);
    assert(!mod.changes);
    p->SetTargetValue(true); p->SetTargetValue(true);
    assert(mod.changes==1 && mod.m_bModifierActive);
    p->SetInterpolatorForTarget(pose,8);
    assert(pose->value);
    pose->value=false;
    p->m_spInterpolator=pose;
    NiUpdateData update;
    p->skip=true;
    p->Update(update);
    assert(!pose->calls && mod.changes==1);
    pose->always=true; pose->ok=false;
    p->Update(update);
    assert(pose->calls==1 && pose->last==3.5f && mod.changes==1);
    pose->always=false; pose->ok=true;
    p->m_uiObjectFlags=0x20;
    p->Update(update);
    assert(pose->calls==2 && pose->last==NiInterpController_INVALID_TIME && pose->obj==&system);
    assert(!mod.m_bModifierActive && mod.changes==2);
    p->skip=false; p->m_uiObjectFlags=0;
    p->Update(update);
    assert(pose->calls==3 && mod.changes==2);
    CloningProcess process;
    auto* copy=static_cast<NiPSysModifierBoolCtlr*>(p->MakeClone(process));
    assert(copy!=p && copy->GetRTTI()==p->GetRTTI() && process.copies==1);
    assert(!copy->m_pkModifier && copy->m_kModifierName.m_kHandle==p->m_kModifierName.m_kHandle);
    assert(copy->m_spInterpolator.m_pObject==pose);
    delete copy;
    NiViewerStringsArray viewer;
    p->GetViewerStrings(&viewer);
    assert(viewer.count==2 && !strcmp(viewer.title,"NiPSysModifierActiveCtlr"));
    auto* blend=static_cast<NiBlendBoolInterpolator*>(p->GetBlendInterpolator(5,false,true,.625f,9));
    assert(!blend->manager && blend->threshold==.625f && blend->size==9);
    delete blend;
    NiStream modern{0x0a010068},old{0x0a010067};
    p->LoadBinary(modern); p->LinkObject(modern);
    assert(!modern.ids && !modern.loaded && p->m_spInterpolator.m_pObject==pose);
    p->LoadBinary(old); p->LinkObject(old);
    auto* linked=dynamic_cast<NiBoolTimelineInterpolator*>(p->m_spInterpolator.m_pObject);
    assert(old.ids==1 && old.loaded==1 && linked && linked->data==&old.data);
    NiMemObject::fail=true;
    assert(!p->GetInterpolatorAtIndex(0) && !p->GetBlendInterpolator(0,true,false,0,1));
    p->LinkObject(old);
    assert(!p->m_spInterpolator.m_pObject && old.loaded==2);
    delete linked;
    delete pose;
    delete p;
}
'''


def run():
    root = Path(__file__).parent / 'x64'
    header = source('include/NiPSysModifierBoolCtlr.h')
    impl = (root / 'fnv_win32_particle_bool.inl').read_text()
    active = (root / 'fnv_win32_particle_active.inl').read_text()
    shared = (root / 'fnv_win32_particle_float.inl').read_text()
    assert 'fnv_00c29d00::NiPSysModifierActiveCtlr_CreateObject);' in source(SDM)
    check('particle_bool', '\n'.join([
        'struct NiBoolData {};\n#define TEST_PARTICLE_DATA NiBoolData',
        FIXTURE, INTERPOLATORS,
        method(source(PARTICLE + 'nipsysmodifierctlr.cpp'), 'bool NiPSysModifierCtlr::TargetIsRequired('),
        method(shared, 'void NiPSysModifierCtlr::CopyMemberData('),
        header[header.index('class NiPSysModifierBoolCtlr :'):],
        impl[impl.index('const NiRTTI NiPSysModifierBoolCtlr::'):],
        active[active.index('class NiPSysModifierActiveCtlr final'):active.index('static_assert(offsetof')],
        active[active.index('const NiRTTI NiPSysModifierActiveCtlr::'):], TEST,
    ]))


if __name__ == '__main__':
    run()
