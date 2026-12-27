"""Native Win32 skill calculation with fixture actor state and settings."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_doors import AI, SHARED


def run():
    cl, env = find_msvc('x86')
    formulas = source(SHARED + 'aiformulas.cpp')
    npc = source(SHARED + 'tesnpc.cpp')
    conditions = source(SHARED + 'tesconditionfunctions.cpp')
    bodies = '\n'.join((
        method(source(SHARED + 'tesaiform.cpp'), 'bool __cdecl ActorValue::IsSkill('),
        method(conditions, 'bool TESClass::IsTagSkill('),
        method(npc, 'TESClass* TESNPC::GetClass('),
        method(npc, 'void TESNPC::SetClass('),
        method(conditions, 'bool __cdecl Script_GetIsClassConditionFunction(TESObjectREFR* apRefObject'),
        method(conditions, 'bool __cdecl Script_IsGuardConditionFunction(TESObjectREFR* apRefObject'),
        method(source(SHARED + 'tesclass.cpp'), 'void TESClass::SetClassSkillAtIndex('),
        method(source(SHARED + 'magic/ingredientitem_h_unit.cpp'), 'bool TESClass::IsGuard('),
        method(source(AI + 'actor.cpp'), 'void* Actor::Actor_GetClass('),
        method(formulas, 'float __cdecl AIFormulas::CalculateSkillValue('),
        method(formulas, 'void __cdecl GetSkillAttributeAndBase(ActorValue::Index skill,'),
        method(formulas, 'float AiFormulas_AVDeriveBodyPartCondition('),
        method(formulas, 'float __cdecl callback4C('),
        method(formulas, 'float __cdecl AiFormulas_AVDeriveSkill(ActorValueOwner* apActor,'),
    ))
    with TemporaryDirectory(prefix='fnv-skills-') as tmp:
        cpp = Path(tmp) / 'skills.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cmath>
#include "ActorValue.h"
#include "TESClassData.h"
#include "fnv_actor_skills.h"
using Index = ActorValue::Index;
namespace FnvGame {
    struct Setting { float f; float* Float() { return &f; } };
    Setting Float310{100}, Float326{2}, Float314{0.5f}, Float327{10};
    Setting Float315{32}, Float1539{33}, Float1540{34}, Float316{35}, Float317{36},
            Float318{37}, Float319{38}, Float320{39}, Float321{40}, Float322{41},
            Float323{42}, Float324{43}, Float1541{44}, Float325{45};
}
struct AIFormulas { static float CalculateSkillValue(float, float, float); };
struct TESForm {
    int type = 0;
    bool reference = true, actor = true;
    int GetFormType() { return type; }
    bool GetIsReference() { return reference; }
    bool IsActor() { return actor; }
};
struct TESClass : TESForm {
    TESClass() { type = 7; }
    TESClassData data{};
    bool IsGuard();
    bool IsTagSkill(Index) const;
    void SetClassSkillAtIndex(int, Index);
    int changes = 0;
    void MarkAsModified(int mask) { assert(mask == 2); ++changes; }
};
struct TESNPC : TESForm {
    explicit TESNPC(TESClass* value) : m_pClass(value) { type = 42; }
    TESClass* m_pClass;
    TESClass* observed = nullptr;
    int changes = 0;
    TESClass* GetClass();
    void SetClass(TESClass*);
    void MarkAsModified(unsigned int mask) {
        assert(mask == 0x400);
        observed = m_pClass;
        ++changes;
    }
};
struct TESObjectREFR {
    TESForm* base;
    TESForm* GetObjectReference() { return base; }
};
unsigned char FUN_0059f180_tls[0x269]{};
bool tls_conditionEcho = false;
void _DebugLog(const char*, double) { assert(false); }
void Interface_PrintLine(const char*, double) { assert(false); }
struct Actor : TESForm {
    struct { TESNPC* m_pPlacedObject; } data{};
    bool character = true;
    bool IsCharacter() { return character; }
    void* Actor_GetClass();
};
class ActorValueOwner {
public:
    TESForm* form = nullptr;
    TESForm* GetActorValueOwnerForm() { return form; }
    float GetActorValueFloatByIndex(Index i) { return i == 11 ? 5 : 6.25f; }
    float GetBaseActorValueFloat(Index i) { return i == 11 ? 8 : 5; }
    float GetDamageActorValue(Index) { return -1; }
};
float ActorValue::ClampValue(Index, float v) { return v; }
''' + bodies + r'''
int main() {
    for (int i = -1; i <= 77; ++i)
        assert(ActorValue::IsSkill(static_cast<Index>(i)) == (i >= 32 && i < 46));
    ActorValueOwner owner;
    auto skill = ActorValue::ActorValue__Index_MEDICINE;
    assert(AiFormulas_AVDeriveBodyPartCondition(nullptr, skill) == 100);
    FnvGame::Float310.f = 17;
    assert(AiFormulas_AVDeriveBodyPartCondition(&owner, skill) == 17);
    assert(!AiFormulas_AVDeriveSkill(&owner, 31, true));
    assert(!AiFormulas_AVDeriveSkill(&owner, 46, false));
    for (int i = 32; i < 46; ++i) {
        const int expected[] = {8,7,6,6,6,9,5,9,9,10,10,8,7,7};
        int attribute = -1;
        float base = -1;
        GetSkillAttributeAndBase(static_cast<Index>(i), &attribute, &base);
        assert(attribute == expected[i - 32] && base == i);
        assert(callback4C(&owner, static_cast<Index>(i)) == i + 15);
        assert(AiFormulas_AVDeriveSkill(&owner, i, true) == i + 12);
    }
    FnvGame::Float318.f = 2;
    assert(callback4C(&owner, skill) == 17);
    Actor actor;
    owner.form = &actor;
    assert(!actor.Actor_GetClass());
    TESClass klass{};
    TESNPC npc{&klass};
    TESObjectREFR ref{&npc};
    TESClass other{};
    assert(!other.IsGuard());
    double result = -1;
    auto check = [&](TESObjectREFR* r, TESForm* requested, bool same, bool guard) {
        assert(Script_GetIsClassConditionFunction(r, requested, nullptr, result) && result == (same ? 1.0 : 0.0));
        assert(Script_IsGuardConditionFunction(r, nullptr, nullptr, result) && result == (guard ? 1.0 : 0.0));
    };
    klass.data.m_ucClassFlags = 2;
    check(&ref, &klass, true, true);
    check(&ref, &other, false, true);
    check(&ref, &npc, false, true);
    check(&ref, nullptr, false, true);
    check(nullptr, &klass, false, false);
    ref.base = &other;
    check(&ref, &klass, false, false);
    ref.base = &npc;
    assert(npc.changes == 0);
    npc.SetClass(nullptr);
    check(&ref, &klass, false, false);
    assert(!npc.GetClass() && npc.changes == 1);
    npc.SetClass(&other);
    assert(npc.observed == &other && npc.changes == 2);
    check(&ref, &other, true, false);
    npc.SetClass(&klass);
    assert(npc.observed == &klass && npc.changes == 3);
    npc.SetClass(&klass);
    assert(npc.observed == &klass && npc.changes == 4);
    actor.data.m_pPlacedObject = &npc;
    assert(actor.Actor_GetClass() == &klass);
    for (int flags = 0; flags < 256; ++flags) {
        klass.data.m_ucClassFlags = static_cast<char>(flags);
        assert(static_cast<TESClass*>(actor.Actor_GetClass())->IsGuard() == ((flags & 2) != 0));
        assert(static_cast<unsigned char>(klass.data.m_ucClassFlags) == flags);
    }
    for (int i = 0; i != 4; ++i) {
        auto* current = static_cast<TESClass*>(actor.Actor_GetClass());
        current->SetClassSkillAtIndex(i, skill);
        for (int j = 0; j != 4; ++j)
            assert((klass.data.m_aeTaggedSkills[j] == skill) == (i == j));
        current->SetClassSkillAtIndex(i, static_cast<Index>(46));
        assert(klass.IsTagSkill(skill) && klass.changes == 2*i + 1);
        current->SetClassSkillAtIndex(i, ActorValue::ActorValue__Index_VALUE_NONE);
        assert(!klass.IsTagSkill(skill) && klass.changes == 2*i + 2);
        assert(klass.data.m_aeTaggedSkills[i] == ActorValue::ActorValue__Index_VALUE_NONE);
    }
    assert(callback4C(&owner, skill) == 17);
    for (auto& tag : klass.data.m_aeTaggedSkills) {
        tag = skill;
        assert(callback4C(&owner, skill) == 27);
        assert(AiFormulas_AVDeriveSkill(&owner, skill, true) == 24);
        tag = static_cast<Index>(0);
    }
    klass.data.m_aeTaggedSkills[0] = skill;
    actor.character = false;
    assert(!actor.Actor_GetClass() && callback4C(&owner, skill) == 17);
    actor.character = true;
    actor.actor = false;
    assert(callback4C(&owner, skill) == 17);
    actor.actor = true;
    actor.reference = false;
    assert(callback4C(&owner, skill) == 17);
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected Win32 skill test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: skill modes, rounding, tags, guard flags, class and condition reads passed')


if __name__ == '__main__':
    run()
