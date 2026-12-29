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


if __name__ == '__main__':
    run()
