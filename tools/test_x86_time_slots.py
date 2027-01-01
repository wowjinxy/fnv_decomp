"""Win32 slot 42 pre-display work and slot 44 current-target validation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_time_slots import ANIM, PARTICLE, TIME, MORPH, EMITTER, DOOR


def run():
    base = source(TIME)
    emitter = source(EMITTER)
    slot = 'bool TargetIsRequiredType() const'
    assert slot + ' = 0;' in source('include/NiTimeController.h')
    for name in ('NiGeomMorpherController', 'NiUVController'):
        assert 'void OnPreDisplay() override;' in source(f'include/{name}.h')
        assert slot + ' override { return IsGeometryTarget(); }' in source(f'include/{name}.h')
    check('time_slots', '\n'.join([r'''
#include <cassert>
struct NiRTTI { const NiRTTI* m_pkBaseRTTI=nullptr; };
struct NiObjectNET {
    const NiRTTI* type=nullptr;
    virtual const NiRTTI* GetRTTI() const { return type; }
};
namespace FnvStartup { const NiRTTI NiAVObjectRTTI{}; }
struct NiNode { static inline const NiRTTI ms_kRTTI{&FnvStartup::NiAVObjectRTTI}; };
struct Data {
    void* m_pkNormal;
    int dirty=0,normal=0;
    void SetDirtyFlags(int flag) {assert(flag==1); ++dirty;}
    virtual void RecalculateNormals() {assert(dirty); ++normal;}
};
struct NiGeometry : NiObjectNET {
    static inline const NiRTTI ms_kRTTI{&FnvStartup::NiAVObjectRTTI};
    struct { Data* m_pObject; } m_spModelData;
};
struct NiTimeController {
    NiObjectNET* m_pkTarget=nullptr;
    virtual void OnPreDisplay();
    bool HasAVObjectTarget() const;
    bool IsNodeTarget() const;
    bool IsGeometryTarget() const;
    virtual bool TargetIsRequiredType() const=0;
};
struct NiBoneLODController : NiTimeController { bool TargetIsRequiredType() const override; };
struct BSPlayerDistanceCheckController : NiTimeController { bool TargetIsRequiredType() const override; };
struct NiGeomMorpherController : NiTimeController {
    bool m_bNeedPreDisplay; unsigned short m_uFlags;
    bool TargetIsRequiredType() const override { return IsGeometryTarget(); }
    void OnPreDisplay() override;
};
struct NiSingleInterpController : NiTimeController {
    bool TargetIsRequiredType() const override;
    virtual bool TargetIsRequired(NiObjectNET*) const=0;
};
struct NiGlobalStringTable { static inline const char* ms_pcEmptyString=nullptr; };
struct NiFixedString {const char* m_kHandle="emitter";};
struct NiPSysEmitter {
    static inline const NiRTTI ms_RTTI{};
    bool matches;
    bool IsKindOfType(const NiRTTI* type) {assert(type==&ms_RTTI);return matches;}
};
struct NiParticleSystem : NiObjectNET {
    static inline const NiRTTI ms_kRTTI{};
    int lookups=0; NiPSysEmitter* results[3];
    NiPSysEmitter* GetModifier(NiFixedString name) {
        assert(name.m_kHandle && lookups<3); return results[lookups++];
    }
};
struct NiPSysModifierCtlr : NiSingleInterpController {
    NiFixedString m_kModifierName;
    bool TargetIsRequired(NiObjectNET*) const override;
};
struct NiPSysEmitterCtlr : NiPSysModifierCtlr {
    bool TargetIsRequired(NiObjectNET*) const override;
    bool TargetIsRequiredType() const override;
};
''',
        base[base.index('void NiTimeController::OnPreDisplay()'):],
        method(source(DOOR), 'bool BSPlayerDistanceCheckController::TargetIsRequiredType('),
        method(source(ANIM + 'nibonelodcontroller.cpp'), 'bool NiBoneLODController::TargetIsRequiredType('),
        method(source(MORPH), 'void NiGeomMorpherController::OnPreDisplay('),
        method(source(ANIM + 'nisingleinterpcontroller.cpp'), 'bool NiSingleInterpController::TargetIsRequiredType('),
        method(source(PARTICLE + 'nipsysmodifierctlr.cpp'), 'bool NiPSysModifierCtlr::TargetIsRequired('),
        method(emitter, 'bool NiPSysEmitterCtlr::TargetIsRequiredType('),
        method(emitter, 'bool NiPSysEmitterCtlr::TargetIsRequired('),
        r'''
int main() {
    NiGeomMorpherController morph;
    BSPlayerDistanceCheckController door;
    NiBoneLODController bone;
    NiGeometry geom;
    NiRTTI derived{&NiGeometry::ms_kRTTI};
    assert(!door.TargetIsRequiredType() && !bone.TargetIsRequiredType());
    morph.m_bNeedPreDisplay=true;
    morph.OnPreDisplay();
    assert(morph.m_bNeedPreDisplay);
    bone.m_pkTarget=door.m_pkTarget=morph.m_pkTarget=&geom;
    assert(!door.TargetIsRequiredType() && !morph.TargetIsRequiredType());
    geom.type=&NiNode::ms_kRTTI;
    assert(door.TargetIsRequiredType() && bone.TargetIsRequiredType() && !morph.TargetIsRequiredType());
    geom.type=&derived;
    assert(door.TargetIsRequiredType() && !bone.TargetIsRequiredType() && morph.TargetIsRequiredType());
    for (int i=0;i<8;++i) {
        Data data{};
        geom.m_spModelData.m_pObject=&data;
        data.m_pkNormal=(i&1)?&data:nullptr;
        morph.m_uFlags=(i&2)?3:2;
        morph.m_bNeedPreDisplay=!!(i&4);
        NiTimeController* c=&morph;
        c->OnPreDisplay();
        c->OnPreDisplay();
        assert(!morph.m_bNeedPreDisplay && data.dirty==!!(i&4) && data.normal==(i==7));
    }
    NiPSysEmitterCtlr emitter;
    NiParticleSystem sys;
    NiPSysEmitter yes{true},no{false};
    sys.type=&NiParticleSystem::ms_kRTTI;
    emitter.m_pkTarget=&sys;
    for (int i=0;i<5;++i) {
        sys.lookups=0;
        sys.results[0]=i==0?nullptr:&yes;
        sys.results[1]=i==1?&no:&yes;
        sys.results[2]=i==2?nullptr:i==3?&no:&yes;
        assert(emitter.TargetIsRequiredType()==(i==4));
        assert(sys.lookups==(i==0?1:i==1?2:3));
    }
    emitter.m_pkTarget=&geom;
    assert(!emitter.TargetIsRequiredType());
}
''']))


if __name__ == '__main__':
    run()
