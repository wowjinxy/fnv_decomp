"""Win32 modifier target: test the real getter, controller, clone and post-link bodies."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_particle_loaders import PARTICLE


def run():
    system = source(PARTICLE + 'niparticlesystem.cpp')
    unit = source(PARTICLE + 'nipsysmodifierctlr.cpp')
    lookup = source(PARTICLE + 'niparticlesystem.inl')
    check('modifier_binding', '\n'.join([r'''
#include <cassert>
#include <cstring>
struct NiRTTI {const NiRTTI* m_pkBaseRTTI;};
struct NiFixedString {const char* m_kHandle;};
namespace NiGlobalStringTable {const char* ms_pcEmptyString=nullptr;}
struct NiStream {};
int linked, posted, copies, compared;
struct NiObject {void PostLinkObject(NiStream&){++posted;}};
struct NiObjectNET:NiObject {
    const NiRTTI* type=nullptr;
    const NiRTTI* GetRTTI() const {return type;}
};
struct NiPSysModifier:NiObject {
    NiFixedString m_kName;
    bool IsEqual(NiPSysModifier* m){++compared;return m==this;}
};
template<class T> struct NiPointer {
    T* m_pObject;
    operator T*()const;
};
template<class T> struct NiTListItem {NiTListItem* m_pkNext;T m_element;};
using Row=NiTListItem<NiPointer<NiPSysModifier>>;
struct NiParticleSystem:NiObjectNET {
    static const NiRTTI ms_kRTTI;
    struct {Row* m_pkHead;} m_kModifiers{};
    NiPSysModifier* GetModifier(const NiFixedString&);
};
const NiRTTI NiParticleSystem::ms_kRTTI{};
struct Map {
    NiObject *src,*dest,*item,*replacement;
    int count;
    bool GetAt(NiObject* key,NiObject*& out){
        if(++count==1){assert(key==src);out=dest;}
        else {assert(key==item);out=replacement;}
        return true;
    }
};
struct CloningProcess {Map* m_pCloneMap;};
struct NiTimeController:NiObject {
    NiObjectNET* m_pkTarget=nullptr;
    void SetTarget(NiObjectNET* t){m_pkTarget=t;}
};
struct NiSingleInterpController:NiTimeController {
    void LinkObject(NiStream&){++linked;}
    bool equal=true;
    bool IsEqual(NiObject*)const{return equal;}
    void ProcessClone(CloningProcess&){++copies;}
};
struct NiPSysModifierCtlr:NiSingleInterpController {
    NiFixedString m_kModifierName{};
    NiPSysModifier* m_pkModifier=nullptr;
    void ProcessClone(CloningProcess&);
    void SetTarget(NiObjectNET*);
    bool TargetIsRequired(NiObjectNET*)const;
    void LinkObject(NiStream&);
    void PostLinkObject(NiStream&);
    bool IsEqual(NiObject*)const;
};
''', lookup, method(system,'NiPSysModifier* NiParticleSystem::GetModifier('),
        method(unit,'void NiPSysModifierCtlr::LinkObject('),
        method(unit,'void NiPSysModifierCtlr::PostLinkObject('),
        method(unit,'void NiPSysModifierCtlr::SetTarget('),
        method(unit,'bool NiPSysModifierCtlr::TargetIsRequired('),
        method(unit,'bool NiPSysModifierCtlr::IsEqual('),
        method(unit,'void NiPSysModifierCtlr::ProcessClone('), r'''
int main() {
    char first[]="name", other[]="name";
    assert(first!=other && !strcmp(first,other));
    NiPSysModifier a{},b{},c{};
    a.m_kName={other};
    b.m_kName=c.m_kName={first};
    Row last{nullptr,{&c}}, hit{&last,{&b}}, gap{&hit,{nullptr}}, head{&gap,{&a}};
    NiParticleSystem system;
    NiRTTI derived{&NiParticleSystem::ms_kRTTI}, unrelated{};
    system.type=&derived;
    system.m_kModifiers.m_pkHead=&head;
    NiPSysModifierCtlr controller,copy;
    controller.m_kModifierName=copy.m_kModifierName={first};
    assert(!controller.TargetIsRequired(&system));
    NiStream stream;
    controller.m_pkTarget=&system;
    controller.LinkObject(stream);
    assert(linked==1 && !posted && !controller.m_pkModifier);
    controller.PostLinkObject(stream);
    assert(posted==1 && controller.m_pkModifier==&b);
    assert(controller.TargetIsRequired(&system) && !controller.TargetIsRequired(nullptr));
    system.type=&unrelated;
    assert(!controller.TargetIsRequired(&system));
    system.type=&NiParticleSystem::ms_kRTTI;
    controller.m_kModifierName={nullptr};
    assert(!controller.TargetIsRequired(&system));
    controller.SetTarget(&system);
    assert(!controller.m_pkModifier);
    controller.m_kModifierName={first};
    controller.SetTarget(&system);
    assert(controller.m_pkModifier==&b);
    Map m{&controller,&copy,&b,&c,0};
    CloningProcess process{&m};
    controller.ProcessClone(process);
    assert(copies==1 && m.count==1 && !copy.m_pkModifier && !controller.IsEqual(&copy));
    copy.m_pkTarget=&system;
    m.count=0;
    controller.ProcessClone(process);
    assert(copies==2 && m.count==2 && copy.m_pkModifier==&c);
    assert(!controller.IsEqual(&copy) && compared==1);
    copy.m_pkModifier=&b;
    assert(controller.IsEqual(&copy) && compared==2);
    copy.m_kModifierName={other};
    assert(!controller.IsEqual(&copy));
    controller.SetTarget(nullptr);
    assert(!controller.m_pkTarget && !controller.m_pkModifier);
}
''']))


if __name__ == '__main__':
    run()
