"""Win32: distinguish text, interned target IDs and borrowed controller IDs."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_targets import ANIM, PARTICLE


def check_properties():
    texturing = source(ANIM + 'nitexturetransformcontroller.cpp')
    lighting = source('src/staging/blk_00bc0000_o2.cpp')
    predicate = method(texturing, 'bool HasControllerProperty(')
    assert predicate == method(lighting, 'bool HasControllerProperty(')
    assert 'TargetIsRequired(NiObjectNET* object) const = 0;' in source('include/NiSingleInterpController.h')
    check('controller_properties', '\n'.join([r'''
#include <cassert>
struct NiRTTI { const NiRTTI* m_pkBaseRTTI = nullptr; };
struct NiObjectNET {
    const NiRTTI* type;
    virtual const NiRTTI* GetRTTI() const { return type; }
};
struct NiFloatInterpController {
    virtual bool TargetIsRequired(NiObjectNET*) const = 0;
};
struct NiTextureTransformController : NiFloatInterpController {
    bool TargetIsRequired(NiObjectNET*) const override;
};
const NiRTTI NiTexturingProperty_ms_RTTI;
struct NiMaterialProperty { static inline const NiRTTI ms_RTTI{}; };
struct BSShaderPPLightingProperty { static inline const NiRTTI ms_RTTI{}; };
''', predicate, method(texturing, 'bool NiTextureTransformController::TargetIsRequired('),
        method(lighting, 'struct InterpDerivedBc36 :') + ';',
        method(lighting, 'struct BSMaterialEmittanceMultController :') + ';', r'''
int main() {
    NiTextureTransformController a;
    InterpDerivedBc36 b;
    BSMaterialEmittanceMultController c;
    NiFloatInterpController* controllers[] = {&a, &b, &c};
    const NiRTTI* props[] = {&NiTexturingProperty_ms_RTTI, &BSShaderPPLightingProperty::ms_RTTI,
                              &NiMaterialProperty::ms_RTTI};
    NiObjectNET obj;
    for (int i=0; i<3; ++i) {
        obj.type = nullptr;
        assert(!controllers[i]->TargetIsRequired(nullptr) && !controllers[i]->TargetIsRequired(&obj));
        for (int j=0; j<3; ++j) {
            obj.type = props[j];
            assert(controllers[i]->TargetIsRequired(&obj) == (i==j));
            const NiRTTI derived{props[j]};
            obj.type = &derived;
            assert(controllers[i]->TargetIsRequired(&obj) == (i==j));
        }
    }
}
''']))


def run():
    check_properties()
    base = source(ANIM + 'niinterpcontroller.cpp')
    single = source(ANIM + 'nisingleinterpcontroller.cpp')
    modifier = source(PARTICLE + 'nipsysmodifierctlr.cpp')
    emitter = source(PARTICLE + 'nipsysemitterctlr.cpp')
    header = source('include/NiInterpController.h')
    overloads = [s for s in header.splitlines() if ' GetTargetIndex(' in s]
    assert len(overloads) == 2 and 'NiFixedString' in overloads[0]
    assert all(s.endswith(' = 0;') for s in overloads)
    overrides = [s for s in source('include/NiSingleInterpController.h').splitlines() if ' GetTargetIndex(' in s]
    assert len(overrides) == 2
    check('controller_targets', '\n'.join([r'''
#include <cassert>
#include <cstring>
struct NiFixedString { const char* m_kHandle; };
struct NiObjectNET { NiFixedString m_kName; };
struct NiStream {};
static NiStream* forwarded;
struct NiInterpController {
    unsigned short m_uiObjectFlags;
    float m_fLoKeyTime, m_fHiKeyTime;
    NiObjectNET* m_pkTarget;
    static const unsigned short INVALID_INDEX;
    virtual const char* GetControllerID() const;
    virtual void AdvanceControllerTime();
    virtual void LinkObject(NiStream& stream) { forwarded=&stream; }
''', *overloads, r'''
};
struct NiSingleInterpController : NiInterpController {
    unsigned short GetTargetCount() const;
    const char* GetTargetName(unsigned short) const;
    void LinkObject(NiStream&) override;
''',
        *overrides,
        r'''
};
struct NiPSysModifierCtlr : NiSingleInterpController {
    NiFixedString m_kModifierName;
    const char* GetControllerID() const override;
    virtual void vf59();
};
static int NiStricmp(const char* x,const char* y) { return _stricmp(x,y); }
static const char *DAT_011ae754="First", *DAT_011ae758="Second";
''',
        base[base.index('const unsigned short NiInterpController::INVALID_INDEX'):base.index('// The shared controller headers do not declare')],
        single[single.index('// 01096BD4: slots 45..48.'):],
        method(single, 'unsigned short NiSingleInterpController::GetTargetIndex(const NiFixedString&'),
        modifier[modifier.index('// 010C08AC slots 52 and 59:'):],
        method(emitter, 'unsigned short __stdcall GetInterpControllerIndex('),
        r'''
int main() {
    NiPSysModifierCtlr m{};
    NiInterpController& base=m;
    char name[]="Color", other[]="Color";
    NiObjectNET owner{{name}};
    m.m_pkTarget=&owner;
    m.m_kModifierName.m_kHandle=other;
    assert(!m.NiInterpController::GetControllerID());
    assert(base.GetControllerID()==other);
    assert(m.GetTargetCount()==1 && !m.GetTargetName(0) && !m.GetTargetName(0xffff));
    assert(!base.GetTargetIndex("unrelated") && !base.GetTargetIndex(nullptr));
    assert(!base.GetTargetIndex(NiFixedString{name}));
    assert(m.GetTargetIndex(NiFixedString{other})==0xffff);
    assert(m.GetTargetIndex(NiFixedString{nullptr})==0xffff);
    assert(GetInterpControllerIndex("FIRST")==0 && GetInterpControllerIndex("Second")==1);
    assert(GetInterpControllerIndex("unknown")==0xffff);
    NiStream stream;
    base.LinkObject(stream);
    assert(forwarded==&stream);
    for(unsigned flags=0;flags<=0xffff;++flags) {
        m.m_uiObjectFlags=static_cast<unsigned short>(flags);
        m.m_fLoKeyTime=-2; m.m_fHiKeyTime=10;
        base.AdvanceControllerTime();
        assert(m.m_fLoKeyTime==((flags&32)?-2:0));
        assert(m.m_fHiKeyTime==((flags&32)?10:0));
        assert(m.m_uiObjectFlags==flags && base.GetControllerID()==other);
    }
}
''']))


if __name__ == '__main__':
    run()
