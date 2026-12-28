"""Exercise the Win32 Say gate, including its two earlier exit conditions."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_say_command import SAY, SIG, RTTI


def run():
    say = definition(unit(SAY), SIG)
    assert SIG not in unit(RTTI)
    assert say.count('->TESObjectREFR_SetSayToTopic(idleVal)') == 3
    start = say.index('if (DAT_011dea3c->FUN_0094df60()')
    condition = say[start:say.index('\n                {', start)]
    code = r'''
#include <cassert>
#include "ACTOR_LIFE_STATE.h"
struct Process {
    int state;
    int FUN_0045cd60() { return state; }
};
struct Subject {
    bool flag;
    bool FUN_0094df60() { return flag; }
} player, *DAT_011dea3c = &player;
struct Actor {
    Process process;
    bool essential;
    ACTOR_LIFE_STATE eLifeState;
    int processes, checks;
    Process* FUN_008d8520() { ++processes; return &process; }
    bool GetEssential() { ++checks; return essential; }
};
bool gate(Actor* actor) {
''' + condition + r'''
        return true;
    return false;
}
int main() {
    for (unsigned flags=0; flags<8; ++flags) {
        player.flag = (flags&1)!=0;
        for (int life=0; life<=6; ++life) {
            Actor subject{{(flags&2) ? -1 : 0}, (flags&4)!=0, ACTOR_LIFE_STATE(life)};
            assert(gate(&subject) == ((flags&3)!=0 || ((flags&4)!=0 && life==6)));
            assert(subject.processes==!player.flag);
            assert(subject.checks==((flags&3)==0));
        }
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='say-gate-') as folder:
        work = Path(folder)
        (work / 'say.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), 'say.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, '56 Say conditions passed')


if __name__ == '__main__':
    run()
