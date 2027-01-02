"""Exercise actual shader factory bodies with recording stream and interpolation peers."""
from pathlib import Path
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shader_controllers import UNIT, MANAGER, POWER, TEXTURE


def run():
    transform = source(TEXTURE)
    member = method(source('include/NiTextureTransformController.h'),
                    'enum NiTextureTransformController__TransformMember\n')
    check('texture_controller_pose', '\n'.join(['#include <cassert>', member + ';', r'''
struct Pair { float x,y; };
struct Transform { Pair translate; float rotate; Pair scale; };
struct Map { Transform* transform; };
struct NiTextureTransformController {
    Map* m_pkMap;
    unsigned m_eMember;
    bool IsTextureMapValid() const { return m_pkMap!=nullptr; }
    void UpdateFloatValue(float*);
};
''', method(transform, 'void NiTextureTransformController::UpdateFloatValue('), r'''
int main() {
    float output=42.f;
    NiTextureTransformController controller{};
    controller.UpdateFloatValue(&output);
    assert(output==42.f);
    Map map{};
    controller.m_pkMap=&map;
    controller.UpdateFloatValue(&output);
    assert(output==0.f);
    Transform tr{{1,2},3,{4,5}};
    map.transform=&tr;
    for(unsigned i=0;i<6;++i) {
        controller.m_eMember=i;
        output=99.f;
        controller.UpdateFloatValue(&output);
        assert(output==(i==5 ? 99.f : float(i+1)));
    }
}
''']))
    unit = source(UNIT)
    registration = source(MANAGER)
    name = 'fnv_win32_shader_controllers.inl'
    assert f'#include "{name}"' in unit
    body = (Path(__file__).parent / 'x64' / name).read_text(encoding='ascii')
    # Use the production classes, including their virtual dispatch, but keep
    # their instrumented peers compact. Production offsets compile in UNIT.
    body = body[body.index('namespace {'):]
    for key, cls in [('01201fa8', 'BSRefractionStrengthController'),
                     ('01201f9c', 'BSRefractionFirePeriodController'),
                     ('01201f90', 'BSMaterialEmittanceMultController')]:
        assert f'NiStream::RegisterObjectLoader(g_{key}_arg0, {cls}_CreateObject);' in registration
    check('shader_controllers', '\n'.join([r'''
#include <cassert>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <new>
#include <limits>
struct NiRTTI {
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
    NiRTTI(const char* name, const NiRTTI* parent=nullptr): m_pcName(name), m_pkBaseRTTI(parent) {}
};
namespace FnvControllerTypes { const NiRTTI Float{"NiFloatInterpController"}; }
struct NiObject { virtual ~NiObject() = default; };
struct NiObjectNET : NiObject {
    const NiRTTI* type=nullptr;
    const NiRTTI* GetRTTI() const { return type; }
};
struct NiMaterialProperty : NiObjectNET {
    static inline const NiRTTI ms_RTTI{"NiMaterialProperty"};
    float m_fAlpha=7, m_fEmitMult=5;
    unsigned m_uiRevID=12;
};
struct BSShaderPPLightingProperty : NiObjectNET {
    static inline const NiRTTI ms_RTTI{"BSShaderPPLightingProperty"};
    int head=30;
    float fRefractionPower=0.25f;
    int iRefractionFirePeriod=4, tail=50;
    void SetRefractionPower(float);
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
    explicit NiFloatInterpolator(NiFloatData* d): data(d) {}
    float value=0, last=0;
    int updates=0, collapses=0;
    bool success=false, always=false;
    void Collapse() { ++collapses; }
    bool AlwaysUpdate() { return always; }
    bool UpdateFloat(float t, NiObjectNET* target, float& out) {
        assert(target); ++updates; last=t; out=value; return success;
    }
};
struct CloningProcess { NiObject* dest=nullptr; unsigned calls=0; };
struct NiViewerStringsArray { int count=0; const char* title=nullptr; };
const char* NiViewerStrings_NiGetViewerString_Title(const char* s) { return s; }
void AppendViewerString(NiViewerStringsArray& a, const char* name) {
    assert(a.count++==1); a.title=name;
}
struct NiMemObject {
    static inline bool fail=false;
    static void* operator new(size_t n) noexcept { return fail ? nullptr : ::operator new(n); }
};
struct NiFloatInterpController : NiObject {
    NiObjectNET* m_pkTarget=nullptr;
    unsigned m_uiObjectFlags=0;
    float m_fScaledTime=42;
    bool skip=false;
    unsigned queries=0;
    struct Ptr {
        NiFloatInterpolator* m_pObject=nullptr;
        void operator=(NiFloatInterpolator* p) { m_pObject=p; }
    } m_spInterpolator;
    char reserved[28]{};
    bool DontDoUpdate(float t) { assert(t==7); ++queries; return skip; }
    virtual const NiRTTI* GetRTTI() const=0;
    virtual NiObject* MakeClone(CloningProcess&)=0;
    virtual void LoadBinary(NiStream& s) { assert(s.reads++==0); }
    virtual void LinkObject(NiStream& s) { assert(s.links++==0); }
    virtual void GetViewerStrings(NiViewerStringsArray* a) { assert(a->count++==0); }
    virtual bool TargetIsRequired(NiObjectNET*) const=0;
    virtual void UpdateFloatValue(float*)=0;
    virtual void Update(NiUpdateData&)=0;
    void CopyMemberData(NiFloatInterpController* d, CloningProcess* cp) { cp->dest=d; ++cp->calls; }
};
''', method(unit, 'bool HasControllerProperty('),
        method(source(POWER), 'void BSShaderPPLightingProperty::SetRefractionPower('), body, r'''
int main()
{
    using Maker = NiObject* (__cdecl*)();
    Maker makers[] = {BSMaterialEmittanceMultController_CreateObject,
                      BSRefractionFirePeriodController_CreateObject,
                      BSRefractionStrengthController_CreateObject};
    const char* names[] = {"BSMaterialEmittanceMultController",
                           "BSRefractionFirePeriodController", "BSRefractionStrengthController"};
    NiUpdateData update{7};
    for (int i=0; i<3; ++i) {
        auto* c=static_cast<NiFloatInterpController*>(makers[i]());
        assert(c && !strcmp(c->GetRTTI()->m_pcName,names[i]));
        assert(c->GetRTTI()->m_pkBaseRTTI==&FnvControllerTypes::Float);
        NiViewerStringsArray strings;
        c->GetViewerStrings(&strings);
        assert(strings.count==2 && !strcmp(strings.title,names[i]));
        CloningProcess cp;
        auto* clone=static_cast<NiFloatInterpController*>(c->MakeClone(cp));
        assert(clone && clone!=c && cp.calls==1 && cp.dest==clone && clone->GetRTTI()==c->GetRTTI());
        delete clone;
        NiMemObject::fail=true;
        assert(!makers[i]() && !c->MakeClone(cp) && cp.calls==2 && !cp.dest);
        NiMemObject::fail=false;
        for(unsigned ver=0x0a010067;ver<=0x0a010069;++ver) {
            NiStream s{ver};
            c->LoadBinary(s);
            c->LinkObject(s);
            auto*& p=c->m_spInterpolator.m_pObject;
            if(ver<0x0a010068) {
                assert(s.reads==(i ? 2:1) && s.links==2);
                assert(p && p->data==&s.data && p->collapses==1);
                delete p; p=nullptr;
            } else assert(s.reads==1 && s.links==1 && !p);
        }
        NiMaterialProperty material;
        BSShaderPPLightingProperty shader;
        auto& target=i ? static_cast<NiObjectNET&>(shader) : static_cast<NiObjectNET&>(material);
        const auto* type=i ? &shader.ms_RTTI : &material.ms_RTTI;
        NiRTTI child{"child", type}, wrong{type->m_pcName};
        assert(!c->TargetIsRequired(nullptr) && !c->TargetIsRequired(&target));
        target.type=&wrong;
        assert(!c->TargetIsRequired(&target));
        target.type=i ? &material.ms_RTTI : &shader.ms_RTTI;
        assert(!c->TargetIsRequired(&target));
        target.type=type;
        assert(c->TargetIsRequired(&target));
        target.type=&child;
        assert(c->TargetIsRequired(&target));
        c->m_pkTarget=&target;
        c->skip=true;
        c->Update(update);
        NiFloatInterpolator sample(nullptr);
        c->m_spInterpolator=&sample;
        c->Update(update);
        assert(!sample.updates);
        sample.always=true;
        c->Update(update);
        assert(sample.updates==1 && sample.last==42 && c->queries==3);
        float pose=0;
        c->UpdateFloatValue(&pose);
        assert(pose==(i==0 ? 5.f : i==1 ? 4.f : 0.25f));
        sample.success=true;
        c->m_uiObjectFlags=0x20;
        auto apply=[&](float v) {
            sample.value=v;
            c->Update(update);
            assert(sample.last==-FLT_MAX && c->queries==3);
            c->UpdateFloatValue(&pose);
            return pose;
        };
        if(!i) {
            assert(apply(5)==5 && material.m_uiRevID==13);
            assert(apply(-7)==-7 && material.m_uiRevID==14 && material.m_fAlpha==7);
        } else if(i==1) {
            assert(apply(1.49f)==1 && apply(1.5f)==2 && apply(-1.5f)==-2);
            assert(apply(-0.49f)==0 && apply(0)==0 && apply(-0.5f)==-1 && apply(0.5f)==1);
            assert(shader.fRefractionPower==0.25f);
        } else {
            assert(apply(-1)==0 && std::signbit(apply(-0.f)) && apply(0.5f)==0.5f);
            assert(apply(1)==1 && apply(2)==1 && apply(std::numeric_limits<float>::quiet_NaN())==1);
            assert(shader.iRefractionFirePeriod==4);
        }
        assert(shader.head==30 && shader.tail==50);
        c->m_spInterpolator=nullptr;
        delete c;
    }
}
''']))


if __name__ == '__main__':
    run()
