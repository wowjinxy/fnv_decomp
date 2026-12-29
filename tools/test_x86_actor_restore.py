"""Exercise the Win32 actor value and fatigue updates with observable virtual calls."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_process_phases import ACTOR


def run():
    actor = source(ACTOR)
    formulas = source('src/fallout_shared/gameplayformulas.cpp')
    methods = '\n'.join((
        method(formulas, 'float __cdecl GamePlayFormulas_CalcFatigueReturn('),
        method(actor, 'void Actor::RestoreActorValue('),
        method(actor, 'void Actor::RestoreFatigue('),
    ))
    check('restore', r'''
#include "ActorValue.h"
#include <cassert>
#include <limits>
namespace FnvGame {
struct Setting {
    float number;
    float* Float() { return &number; }
};
Setting Float1659{1.0f}, Float1660{0.1f};
}
namespace ActorValue {
bool allow;
unsigned queries;
bool GetFlag(Index index, unsigned mask) {
    assert(index == 22 && mask == 0x200);
    ++queries;
    return allow;
}
}
struct Actor {
    float current, modifier, applied[2]{};
    int reads = 0, writes = 0;
    float GetEndurance() { return 1.0f; }
    float GetFatigue() { assert(!writes); return current; }
    float GetTemporaryActorValue(ActorValue::Index value) {
        assert(value == 22);
        ++reads;
        return modifier;
    }
    void DamageActorValue(ActorValue::Index value, float change, Actor* other) {
        assert(value == 22 && !other && writes < 2);
        applied[writes++] = change;
        modifier += change;
    }
    void RestoreActorValue(int, float);
    void RestoreFatigue(float);
};
''' + methods + r'''
int main() {
    Actor exact{-2, -7};
    exact.RestoreFatigue(1);
    assert(exact.writes == 2 && exact.reads == 3 && !ActorValue::queries);
    assert(exact.applied[0] == 2 && exact.applied[1] == 6 && exact.modifier == 1);
    Actor below{-3, -7};
    below.RestoreFatigue(1);
    assert(below.writes == 1 && below.reads == 1 && below.modifier == -5);
    Actor above{-1, -2};
    above.RestoreFatigue(1);
    assert(above.writes == 1 && above.reads == 2 && above.modifier == 0);
    Actor nonnegative{0, -6};
    nonnegative.RestoreFatigue(1);
    assert(nonnegative.writes == 1 && nonnegative.reads == 1);
    Actor gated{10, 0};
    gated.RestoreActorValue(22, 1);
    gated.RestoreActorValue(22, -1);
    assert(!gated.writes && gated.reads == 1 && ActorValue::queries == 2);
    ActorValue::allow = true;
    gated.RestoreActorValue(22, 0);
    gated.RestoreActorValue(22, std::numeric_limits<float>::quiet_NaN());
    gated.RestoreActorValue(22, -4);
    assert(gated.writes == 1 && gated.modifier == -4);
    assert(gated.reads == 1 && ActorValue::queries == 5);
}
''')
    sleep = method(source('src/fallout_shared/tesobjectrefr.cpp'), 'bool Actor::Actor_IsSleeping()')
    healing = method(formulas, 'float __cdecl GamePlayFormulas_GetHealingRate(')
    check('restore_health', r'''
#include "ActorValue.h"
#include "SIT_SLEEP_STATE.h"
#include <cassert>
namespace FnvGame {
struct Setting {
    float number;
    float* Float() { return &number; }
};
Setting Float1092{3600.0f}, Float1093{3.0f};
}
namespace fnv_00648b00 {
constexpr double secondsPerHour = 3600.0;
''' + healing + r'''
}
struct Actor {
    SIT_SLEEP_STATE cCurrentSitSleepState{};
    bool player = false;
    float applied = 0;
    unsigned calls = 0;
    bool Actor_IsSleeping();
    void RestoreHealth(float);
    float GetHealingRate() { return 7200.0f; }
    bool IsPlayerRef() { return player; }
    void RestoreActorValue(int id, float amount) {
        assert(id == 16);
        ++calls;
        applied = amount;
    }
};
Actor owner;
Actor* _g_thePlayer = &owner;
unsigned bonuses;
void ApplyPerkModifiers(int id, Actor* actor, float* bonus) {
    assert(id == 12 && actor == &owner && *bonus == 0.0f);
    ++bonuses;
    *bonus = 4.0f;
}
''' + sleep + '\n' + method(actor, 'void Actor::RestoreHealth(') + r'''
int main() {
    Actor a;
    for (int state = 0; state <= 10; ++state) {
        a.cCurrentSitSleepState = static_cast<SIT_SLEEP_STATE>(state);
        a.player = false;
        a.RestoreHealth(0.5f);
        assert(a.applied == (state == 9 ? 3.5f : 1.0f) && bonuses == state);
        a.player = true;
        a.RestoreHealth(0.5f);
        assert(a.applied == (state == 9 ? 5.5f : 3.0f) && bonuses == state + 1);
    }
    a.RestoreHealth(0.0f);
    assert(a.calls == 23 && bonuses == 12 && a.applied == 0.0f);
}
''')


if __name__ == '__main__':
    run()
