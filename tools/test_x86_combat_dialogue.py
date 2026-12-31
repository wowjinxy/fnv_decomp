"""Win32 combat-dialogue manager: exercise the lifetime and controller overload."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_combat_dialogue import COMBAT, USERS


def run():
    unit = source(USERS)
    lifetime = unit[unit.index('P029Manager* g_combatDialogue ='):unit.index('struct FUN_00984270_Class')]
    wrapper = method(source(COMBAT + 'combatdialoguemanager.cpp'), 'bool P029Manager::StartDialogue(')
    check('combat_dialogue', '\n'.join([r'''
#include <cassert>
#include "fnv_native_allocator.h"
#include "fnv_win32_combat_dialogue.h"
struct P029Actor {};
class CombatController {
public:
    char prefix[0xbc];
    P029Actor *speaker, *target;
    P029Actor* GetFieldBC() {return speaker;}
    P029Actor* CombatController_GetTarget(){return target;}
};
static_assert(offsetof(CombatController, speaker) == 0xbc);
static_assert(offsetof(CombatController, target) == 0xc0);
static CombatController c;
static int observed;
static bool reply;
bool P029Manager::TryStartDialogue(P029Actor* speaker, void* target, int group, int topic,
                                    bool interrupt, P029Input* controller)
{
    assert(this == g_combatDialogue && speaker == c.speaker && target == c.target);
    assert(controller == reinterpret_cast<P029Input*>(&c));
    assert(group == 4 && topic == 6 && interrupt == reply);
    ++observed;
    return reply;
}
''', lifetime, wrapper, r'''
int main()
{
    assert(!g_combatDialogue);
    FreeGlobalPointer();
    P029Actor a, b;
    c.speaker = &a;
    for(int i = 0; i < 4; ++i) {
        EnsureGlobalAllocated();
        auto* original = g_combatDialogue;
        // The one-byte request (0098391F) uses the pre-init heap's eight-byte minimum.
        assert(sizeof(*original) == 1 && original && FnvMemory::Size(original) == 8);
        EnsureGlobalAllocated();
        assert(g_combatDialogue == original);
        c.target = i < 2 ? &b : nullptr;
        reply = (i % 2) != 0;
        assert(original->StartDialogue(&c, 4, 6, reply) == reply);
        assert(observed == i + 1);
        FreeGlobalPointer();
        assert(!g_combatDialogue && !FnvMemory::Size(original));
        FreeGlobalPointer();
    }
}
''']), native_allocator=True, companions=('#include "fnv_native_global_new.cpp"',))


if __name__ == '__main__':
    run()
