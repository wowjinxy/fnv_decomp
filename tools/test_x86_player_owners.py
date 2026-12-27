"""Exercise the mapped player's modifier loop with a recorded effect query."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    text = source('src/fallout/ai/playercharacter.h')
    code = r'''
#include <cassert>
#include <cstddef>
#include <cmath>
struct ActorCombatGroup {};
namespace ActorValue { enum Index : int { Last = 76 }; }
static int calls[77];
static void* expected;
struct Prefix { char pad[0x94]; };
struct MagicTarget {
    char pad[0x244 - 0x94];
    bool HasRecoverableActorValueEffect(ActorValue::Index i) {
        assert(this == expected && i >= 0 && i <= 76);
        ++calls[i];
        return i % 2 != 0;
    }
};
struct PlayerCharacter : Prefix, MagicTarget {
    float ActorValueModifierData[77];
    char tail[0xd64 - 0x244 - 77 * sizeof(float)];
    ActorCombatGroup* m_pCombatData;
    void ResetActorValueModifiers();
    ActorCombatGroup* GetCombatGroup();
};
static_assert(offsetof(PlayerCharacter, ActorValueModifierData) == 0x244);
static_assert(offsetof(PlayerCharacter, m_pCombatData) == 0xd64);
''' + method(text, 'void PlayerCharacter::ResetActorValueModifiers()') + '\n' + method(
        text, 'ActorCombatGroup* PlayerCharacter::GetCombatGroup()') + r'''
int main() {
    PlayerCharacter p{};
    expected = reinterpret_cast<char*>(&p) + 0x94;
    assert(!p.GetCombatGroup());
    ActorCombatGroup group;
    p.m_pCombatData = &group;
    p.tail[0] = 12;
    for (int i = 0; i < 77; ++i)
        p.ActorValueModifierData[i] = i % 3 ? float(i - 20) : -0.f;
    for (int pass = 1; pass <= 2; ++pass) {
        p.ResetActorValueModifiers();
        assert(p.GetCombatGroup() == &group && p.tail[0] == 12);
        for (int i = 0; i < 77; ++i) {
            bool queried = i % 3 && i != 20;
            assert(calls[i] == (queried ? (i % 2 ? pass : 1) : 0));
            assert(p.ActorValueModifierData[i] == (queried && i % 2 ? float(i - 20) : 0.f));
            if (!(i % 3)) assert(std::signbit(p.ActorValueModifierData[i]));
        }
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-player-') as tmp:
        cpp = Path(tmp) / 'player.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: player combat group and modifier reset passed')


if __name__ == '__main__':
    run()
