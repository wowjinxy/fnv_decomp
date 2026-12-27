"""Exercise the actual Win32 actor cache methods with a counting owner fixture."""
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
    actor = source(AI + 'actor.cpp')
    ref = source(SHARED + 'tesobjectrefr.cpp')
    methods = '\n'.join(method(actor, signature) for signature in (
        'void FnvCachedValues::MarkValid(', 'void FnvCachedValues::MarkDirty(',
        'bool FnvCachedValues::IsDirty(', 'void FnvProcessCache::MarkDirty(',
        'bool FnvProcessCache::HasCachedValues(', 'float FnvProcessCache::GetWidth(',
        'float Actor::GetPathingWidth(',
    ))
    methods += '\n' + method(ref, 'float FnvProcessCache::GetParalysis(')
    methods += '\n' + method(ref, 'bool __fastcall Actor_IsParalyzed(::Actor*')
    methods += '\n' + method(source(AI + 'combat/combatstate.cpp'), 'float Actor::GetPathingRadius(')
    staging = source('src/staging/blk_008a0000_od.cpp')
    formulas = source(SHARED + 'gameplayformulas.cpp')
    skills = source('src/staging/blk_00640000_od.cpp')
    av = source(SHARED + 'actorvalue.cpp')
    for sig in ('bool ActorValue::GetDerivedActorValue(', 'bool ActorValue::HasActorValueChangedCallback(',
                'void ActorValue::NotifyActorValueChanged('):
        methods += '\n' + method(av, sig)
    for sig in ('GlobalObject_0066ef90::GlobalObject_0066ef90()',
                'GlobalObject_0066ef90::~GlobalObject_0066ef90()',
                'void ClearActorValueSlots()\n{', 'bool __cdecl ActorValue::GetFlag(',
                'ActorValueInfo* __cdecl ActorValue::GetActorValueInfo('):
        methods += '\n' + method(av, sig)
    mapping = source('src/staging/blk_00920000_od.cpp')
    methods += '\n' + mapping[mapping.index('int gModifierListIndex[77];'):mapping.index('// @fnv 0x00937fd0')]
    methods += '\n' + method(mapping, 'void __cdecl FastModifierCollection_CheckInitializeMapping()')
    methods += '\n' + method(av, 'float ActorValue::ClampValue(')
    methods += '\n' + method(av, 'float ActorValueOwner::GetActorValueFloatByIndex(')
    for slot, field in [(5, 'Medicine'), (6, 'Survival')]:
        methods += '\n' + method(skills, f'float __cdecl CalculateMagic{field}(')
        methods += '\n' + method(actor, f'void FnvProcessCache::Set{field}(')
        methods += '\n' + method(actor, f'float Actor::GetFloatValue{slot}(')
    for kind, slot, field in [('float', 7, 'Paralysis'), ('float', 10, 'PerceptionCondition'),
                              ('int', 12, 'Aggression'), ('int', 13, 'Assistance')]:
        callback = 'Float' if kind == 'float' else 'Integer'
        methods += '\n' + method(actor, f'{kind} Actor::Get{callback}Value{slot}(')
        methods += '\n' + method(actor, f'void FnvProcessCache::Set{field}(')
    for name in ('GetWeaponDamagePerSecond', 'GetPerceptionCondition', 'GetEyeLevel', 'GetActorAggression'):
        kind, prefix = ('int', '') if name == 'GetActorAggression' else ('float', 'Actor_')
        methods += '\n' + method(actor, f'{kind} Actor::{prefix}{name}(')
        methods += '\n' + method(actor, f'{kind} FnvProcessCache::{name}(')
    for signature in ('float Actor::GetFloatValue8(', 'float Actor::GetFloatValue9(',
                      'float Actor::GetHealingRate(', 'float Actor::GetEndurance(',
                      'float FnvProcessCache::GetHealingRate(', 'float FnvProcessCache::GetEndurance(',
                      'void FnvProcessCache::SetHealingRate(', 'void FnvProcessCache::SetEndurance('):
        methods += '\n' + method(actor, signature)
    methods += '\n' + method(formulas, 'float __cdecl GamePlayFormulas_SwimBreathTime(')
    methods += '\n' + method(formulas, 'float __cdecl GamePlayFormulas_CalcFatigueReturn(')
    methods += '\n' + method(formulas, 'constexpr double secondsPerHour')
    for unit, lhs in [(actor, 'float f = GamePlayFormulas_SwimBreathTime('),
                      (actor, 'float qBLsiu = GamePlayFormulas_SwimBreathTime('),
                      (source('src/fallout/interface/menus/hudmainmenu.cpp'),
                       'float aMaximum = GamePlayFormulas_SwimBreathTime(')]:
        assert unit.count(lhs) == 1
        expression = unit[unit.index(lhs):].split(';', 1)[0]
        assert 'static_cast<int>(' in expression and '->GetEndurance()' in expression
    methods += '\n' + method(staging, 'float FnvProcessCache::GetRadius(')
    for kind, name, unit in [('float', 'GetForwardLength', actor),
                             ('int', 'GetActorAssistance', staging),
                             ('float', 'GetMedicineEffectivenessMultiplier', staging),
                             ('float', 'GetSurvivalEffectivenessMultiplier', staging)]:
        methods += '\n' + method(unit, f'{kind} Actor::{name}(')
        methods += '\n' + method(staging, f'{kind} FnvProcessCache::{name}(')
    callbacks = []
    for slot in range(17):
        kind = 'int' if slot in (12, 13) else 'bool' if slot == 16 else 'float'
        name = {'int': 'Integer', 'bool': 'Boolean', 'float': 'Float'}[kind]
        callbacks.append(f'{kind} CachedValuesOwner::Get{name}Value{slot}() '
                         f'{{ assert({slot} == expected); ++calls; return fallback; }}')
    with TemporaryDirectory(prefix='fnv-cache-') as tmp:
        cpp = Path(tmp) / 'cache.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstring>
#include "fnv_actor_cache.h"
#include "ActorValue.h"
#include "fnv_actor_value_table.h"
#include "fnv_actor_queries.h"
#include "fnv_actor_callbacks.h"
#include "fnv_modifier_mapping.h"
static unsigned released;
class ActorValueInfo {
public:
    unsigned uFlags;
    float (*m_pDerivedValueFunction)(ActorValueOwner*, ActorValue::Index);
    void (*pModifiedCallback)(ActorValueOwner*, ActorValue::Index, float, float, ActorValueOwner*);
    ~ActorValueInfo() { ++released; }
};
bool DAT_011d6154;
extern "C" void __cdecl ClearActorValueSlots();
GlobalObject_0066ef90 g_011d61c8;
namespace FnvGame {
    struct Setting { float value; float* Float() { return &value; } };
    Setting Float861, Float862, Float1092, Float1093, Float1659, Float1660;
    Setting Float1753, Float1216, Float1754, Float1217;
}
float BSMIN(float a, float b) { return a < b ? a : b; }
float BSMAX_00404010(float a, float b) { return a > b ? a : b; }
namespace ActorValue {
    float ClampValue(Index, float);
    bool GetFlag(Index, unsigned);
}
class ActorValueOwner {
public:
    float GetActorValueFloatByIndex(ActorValue::Index);
    float stats[58]{};
    int integers[58]{};
    unsigned reads = 0;
    virtual int GetActorValue(ActorValue::Index index) {
        ++reads;
        assert(index == 0 || index == 57);
        return integers[index];
    }
    virtual float GetCurrentActorValue(ActorValue::Index index) {
        ++reads;
        assert(index == 15 || index == 25 || index == 47 || index == 37 || index == 44);
        return stats[index];
    }
};
static int expected = -1, calls;
static float fallback;
struct Actor : ActorValueOwner, CachedValuesOwner {
    FnvProcessCache* pCurrentProcess = nullptr;
    float GetFloatValue8() override;
    float GetFloatValue9() override;
    float GetFloatValue7() override;
    float GetFloatValue5() override;
    float GetFloatValue6() override;
    float GetFloatValue10() override;
    int GetIntegerValue12() override;
    int GetIntegerValue13() override;
    float GetHealingRate();
    float GetEndurance();
    float Actor_GetWeaponDamagePerSecond();
    float Actor_GetPerceptionCondition();
    float Actor_GetEyeLevel();
    int GetActorAggression();
    float GetPathingWidth();
    float GetPathingRadius();
    float GetForwardLength();
    int GetActorAssistance();
    float GetMedicineEffectivenessMultiplier();
    float GetSurvivalEffectivenessMultiplier();
};
''' + '\n'.join(callbacks) + '\n' + methods + r'''
int main() {
    for (auto* slot : g_011d61c8.values) assert(!slot);
    auto lookup = [](int i) { return ActorValue::GetActorValueInfo(static_cast<ActorValue::Index>(i)); };
    assert(!lookup(-1) && !lookup(77));
    FastModifierCollection_CheckInitializeMapping();
    assert(gFastModifierMappingReady && gFastModifierCount == 0);
    for (int key : gModifierListIndex) assert(key == 77);
    for (int i = 0; i < 77; ++i) {
        auto* slot = new ActorValueInfo{0x80000008u};
        g_011d61c8.values[i] = slot;
        assert(lookup(i) == slot);
        auto index = static_cast<ActorValue::Index>(i);
        assert(ActorValue::GetFlag(index, 0x18) && !ActorValue::GetFlag(index, 0x10));
        for (unsigned bit = 0x80; bit <= 0x4000; bit <<= 1) {
            slot->uFlags = bit;
            assert(ActorValue::GetFlag(index, bit) && !ActorValue::GetFlag(index, ~bit));
        }
        slot->uFlags = 0x80000008u;
        assert(ActorValue::GetFlag(static_cast<ActorValue::Index>(i), 0x80000000u));
    }
    g_011d61c8.values[0]->uFlags |= 1;
    g_011d61c8.values[76]->uFlags |= 1;
    FastModifierCollection_CheckInitializeMapping();
    assert(gFastModifierCount == 0); // once per process, even if flags change
    gFastModifierMappingReady = 0; // fresh fixture
    FastModifierCollection_CheckInitializeMapping();
    assert(gFastModifierCount == 2 && gModifierListIndex[0] == 0 && gModifierListIndex[76] == 1);
    for (int i = 1; i < 76; ++i) {
        assert(gModifierListIndex[i] == 77);
        g_011d61c8.values[i]->uFlags |= 1;
    }
    gFastModifierMappingReady = 0;
    FastModifierCollection_CheckInitializeMapping();
    assert(gFastModifierCount == 77);
    for (int i = 0; i < 77; ++i) assert(gModifierListIndex[i] == i);
    DAT_011d6154 = true;
    ClearActorValueSlots();
    assert(!DAT_011d6154 && released == 77);
    for (auto* slot : g_011d61c8.values) assert(!slot);
    ClearActorValueSlots();
    assert(released == 77);
    g_011d61c8.values[37] = new ActorValueInfo{0x10};
    g_011d61c8.values[44] = new ActorValueInfo{0x10};
    Actor actor;
    Actor source;
    static unsigned notified;
    static ActorValueOwner* recipient = &actor;
    static ActorValueOwner* origin = &source;
    auto skill = ActorValue::ActorValue__Index_MEDICINE;
    float result = 42;
    assert(!ActorValue::GetDerivedActorValue(&actor, skill, result) && result == 0);
    assert(!ActorValue::HasActorValueChangedCallback(skill));
    ActorValue::NotifyActorValueChanged(&actor, skill, 5, -3, &source);
    lookup(37)->m_pDerivedValueFunction = [](ActorValueOwner* who, ActorValue::Index which) {
        assert(who == recipient && which == 37);
        return 7.25f;
    };
    assert(ActorValue::GetDerivedActorValue(&actor, skill, result) && result == 7.25f);
    assert(!ActorValue::HasActorValueChangedCallback(skill));
    lookup(37)->pModifiedCallback = [](ActorValueOwner* who, ActorValue::Index which, float before,
                                       float change, ActorValueOwner* from) {
        assert(who == recipient && which == 37 && before == 5 && change == -3);
        assert(from == (notified ? nullptr : origin));
        ++notified;
    };
    assert(ActorValue::HasActorValueChangedCallback(skill));
    ActorValue::NotifyActorValueChanged(&actor, skill, 5, -3, &source);
    ActorValue::NotifyActorValueChanged(&actor, skill, 5, -3, nullptr);
    ActorValue::NotifyActorValueChanged(&actor, ActorValue::ActorValue__Index_VALUE_NONE, 5, -3, nullptr);
    assert(notified == 2);
    FnvProcessCache process{};
    FnvCachedValues values{};
    values.width = 11.5f;
    values.radius = 3.5f;
    values.forwardLength = 4.25f;
    values.assistance = -120000001;
    values.medicine = 0.625f;
    values.survival = 2.125f;
    values.paralysis = 0.25f;
    const auto original = values;
    for (int stage = 0; stage < 3; ++stage) {
        if (stage) actor.pCurrentProcess = &process;
        if (stage == 2) process.values = &values;
        assert(process.HasCachedValues() == (stage == 2));
        process.MarkDirty(~0u);
        if (!process.values) {
            assert(process.GetRadius(nullptr) == 0);
            assert(process.GetWidth(nullptr) == 0);
            assert(process.GetParalysis(nullptr) == 0);
        }
        calls = 0;
        expected = 0;
        fallback = 8.25f;
        assert(actor.GetPathingRadius() == fallback);
        expected = 1;
        fallback = 27.0f;
        assert(actor.GetPathingWidth() == fallback);
        actor.reads = 0;
        for (int v = -1; v <= 1; ++v) {
            process.MarkDirty(0x20);
            actor.stats[47] = static_cast<float>(v);
            assert(Actor_IsParalyzed(&actor) == (v > 0));
        }
        assert(calls == 2 && actor.reads == 3);
        if (stage == 2) {
            assert(values.valid == 0x20 && values.paralysis == 1);
            assert(Actor_IsParalyzed(&actor) && actor.reads == 3);
            values.paralysis = original.paralysis;
        }
    }
    expected = -1;
    for (unsigned mask = 1; mask; mask <<= 1) {
        values.MarkValid(~0u);
        process.MarkDirty(mask);
        assert(values.valid == ~mask && values.IsDirty(mask));
        assert(!values.IsDirty(~0u) && values.IsDirty(0));
        values.MarkValid(mask);
        assert(!values.IsDirty(mask) && values.valid == ~0u);
    }
    assert(actor.GetPathingWidth() == 11.5f && Actor_IsParalyzed(&actor));
    process.MarkDirty(0x3000);
    assert(values.IsDirty(0x1000) && values.IsDirty(0x2000));
    assert(actor.GetPathingWidth() == 11.5f && Actor_IsParalyzed(&actor));
    assert(actor.GetPathingRadius() == 3.5f && calls == 2);
    process.MarkDirty(1);
    expected = 0;
    fallback = 9.5f;
    assert(actor.GetPathingRadius() == fallback && calls == 3);
    assert(actor.GetPathingWidth() == 11.5f && calls == 3);
    assert(!memcmp(&values, &original, offsetof(FnvCachedValues, valid)));
    expected = -1;
    assert(actor.GetForwardLength() == 4.25f);
    assert(actor.GetActorAssistance() == -120000001);
    assert(actor.GetMedicineEffectivenessMultiplier() == 0.625f);
    assert(actor.GetSurvivalEffectivenessMultiplier() == 2.125f);
    fallback = -11;
    process.MarkDirty(0x80000000u);
    assert(actor.GetMedicineEffectivenessMultiplier() == 0.625f);
    using namespace FnvGame;
    Float1753.value = 1; Float1216.value = 0.5f;
    Float1754.value = 2; Float1217.value = 0.75f;
    actor.stats[44] = 125;
    actor.stats[37] = -5;
    assert(actor.GetSurvivalEffectivenessMultiplier() == 2.75f);
    assert(actor.GetMedicineEffectivenessMultiplier() == 0.625f);
    process.MarkDirty(0x10);
    assert(actor.GetMedicineEffectivenessMultiplier() == 1 && actor.reads == 5);
    actor.stats[44] = 50;
    actor.stats[37] = 25;
    assert(actor.GetSurvivalEffectivenessMultiplier() == 2.75f);
    assert(actor.GetMedicineEffectivenessMultiplier() == 1 && actor.reads == 5);
    process.MarkDirty(0x80000010u);
    assert(actor.GetMedicineEffectivenessMultiplier() == 1.125f);
    assert(actor.GetSurvivalEffectivenessMultiplier() == 2.375f && actor.reads == 7);
    process.MarkDirty(0x8000);
    expected = 3;
    assert(actor.GetForwardLength() == fallback);
    process.MarkDirty(0x800);
    actor.integers[57] = -120000003;
    const auto beforeAssistance = values.valid;
    assert(actor.GetActorAssistance() == -120000003 && calls == 4);
    assert(values.valid == (beforeAssistance | 0x800));
    assert(actor.GetActorAssistance() == -120000003 && actor.reads == 8);
    actor.reads = 0;
    process.values = nullptr;
    assert(process.GetForwardLength(nullptr) == 0 && process.GetActorAssistance(nullptr) == 0);
    assert(process.GetMedicineEffectivenessMultiplier(nullptr) == 0);
    assert(process.GetSurvivalEffectivenessMultiplier(nullptr) == 0);
    actor.stats[ActorValue::ActorValue__Index_ENDURANCE] = 9.0f;
    actor.stats[ActorValue::ActorValue__Index_HEALING_RATE] = 6.75f;
    actor.pCurrentProcess = nullptr;
    assert(actor.GetEndurance() == 6.75f && actor.reads == 1);
    actor.pCurrentProcess = &process;
    assert(actor.GetHealingRate() == 6.75f && actor.reads == 2);
    assert(process.GetEndurance(nullptr) == 0 && process.GetHealingRate(nullptr) == 0);
    process.SetEndurance(1);
    process.SetHealingRate(2);
    process.values = &values;
    values.valid = 0x80000000u;
    assert(actor.GetEndurance() == 6.75f && values.valid == 0x80000080u);
    actor.stats[15] = -4.875f;
    assert(actor.GetHealingRate() == -4.875f && values.valid == 0x800000c0u);
    assert(actor.GetEndurance() == 6.75f && actor.reads == 4);
    process.MarkDirty(0x80);
    actor.stats[15] = -2.75f;
    assert(actor.GetEndurance() == -2.75f && actor.GetHealingRate() == -4.875f);
    assert(actor.reads == 5 && values.valid == 0x800000c0u);
    Float861.value = 10;
    Float862.value = 0.5f;
    assert(GamePlayFormulas_SwimBreathTime(static_cast<int>(actor.GetEndurance())) == 9);
    Float861.value = Float862.value = 0.1f;
    assert(GamePlayFormulas_SwimBreathTime(6) == 0.7f);
    Float1659.value = 2;
    Float1660.value = 0.25f;
    assert(GamePlayFormulas_CalcFatigueReturn(6.75f) == 18.875f);
    Float1092.value = 1800;
    Float1093.value = 3;
    assert(GamePlayFormulas_GetHealingRate(900, false) == 0.25f);
    assert(GamePlayFormulas_GetHealingRate(900, true) == 1.25f);
    values.weaponDps = 52.25f;
    values.perceptionCondition = 0.5f;
    values.eyeLevel = 77;
    values.aggression = 123456789;
    values.MarkValid(0x708);
    expected = -1;
    assert(actor.Actor_GetWeaponDamagePerSecond() == 52.25f);
    assert(actor.Actor_GetPerceptionCondition() == 0.5f);
    assert(actor.Actor_GetEyeLevel() == 77);
    assert(actor.GetActorAggression() == 123456789);
    fallback = 3;
    process.MarkDirty(0x400);
    actor.integers[0] = 123456787;
    const auto beforeAggression = values.valid;
    assert(actor.GetActorAggression() == 123456787);
    assert(values.valid == (beforeAggression | 0x400));
    assert(actor.GetActorAggression() == 123456787 && actor.reads == 6);
    assert(actor.Actor_GetEyeLevel() == 77);
    process.MarkDirty(0x308);
    expected = 4;
    assert(actor.Actor_GetWeaponDamagePerSecond() == fallback);
    actor.stats[25] = 0.375f;
    const auto beforePerception = values.valid;
    assert(actor.Actor_GetPerceptionCondition() == 0.375f);
    assert(values.valid == (beforePerception | 0x100));
    assert(actor.Actor_GetPerceptionCondition() == 0.375f && actor.reads == 7);
    expected = 11;
    assert(actor.Actor_GetEyeLevel() == fallback);
    assert(calls == 6);
    process.values = nullptr;
    assert(process.GetWeaponDamagePerSecond(nullptr) == 0);
    assert(process.GetEyeLevel(nullptr) == 0);
    assert(process.GetPerceptionCondition(nullptr) == 0);
    assert(process.GetActorAggression(nullptr) == 0);
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 cache test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: cache flags, 13 actor queries, breath, healing and fatigue passed')


if __name__ == '__main__':
    run()
