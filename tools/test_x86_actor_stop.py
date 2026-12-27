"""Exercise the Win32 actor stop chain separately from game initialization."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from x64_sources import port_source
from x86_actor_stop import ACTOR, MOVER


def source(path):
    return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')


def method(text, signature):
    start = text.index(signature)
    return text[start:text.index('\n}', start) + 2]


def run():
    cl, env = find_msvc('x86')
    actor = source(ACTOR)
    mover = source(MOVER)
    path = source('src/fallout_shared/pathfinding/pathfind.cpp')
    # The true branch invokes world and navmesh services. Isolate just the
    # stop path and reject, rather than simulate, an unexpected true call.
    setter = method(mover, 'void ActorMover::SetEnabled(bool abValue)')
    prefix, rest = setter.split('    if (abValue)\n    {\n')
    assert rest.endswith('\n    }\n}')
    prefix = prefix.replace('    using namespace ActorMovement;', '    assert(!abValue);')
    methods = '\n'.join([
        method(actor, 'void ::Actor::StopMoving()'),
        method(mover, 'void ActorMover::StopMoving()'),
        method(mover, 'void ActorMover::ClearMovementPath()'),
        prefix + '}',
        method(path, 'void PathingLocation::SetUnused()'),
        next(l for l in mover.splitlines() if l.startswith('void ActorMover::FUN_00483710()')),
    ])
    slots = '\n'.join(f'virtual void slot{i}() {{ assert(false); }}' for i in range(13))
    with TemporaryDirectory(prefix='fnv-stop-') as tmp:
        cpp = Path(tmp) / 'stop.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstddef>
#include <cstring>
struct Handler {
    int probes;
    bool answer;
''' + slots + r'''
    virtual bool vfn_34() { ++probes; return answer; }
};
struct PathingLocation {
    unsigned char prefix[0x26], uiFlags, tail;
    void SetUnused();
};
struct ActorMover {
    unsigned char prefix[0x24];
    Handler* m_pPathHandler;
    unsigned char pad[0x1c];
    PathingLocation FailedPathDestination;
    int eState;
    bool bPathingFailed, guard, bStopMovementNextUpdate;
    unsigned char tail[0x15];
    void StopMoving();
    void ClearMovementPath();
    void SetEnabled(bool);
    void FUN_00483710();
};
struct Actor {
    unsigned char prefix[0x190];
    ActorMover* pActorMover;
    void StopMoving();
};
static_assert(sizeof(ActorMover) == 0x88);
static_assert(offsetof(ActorMover, bStopMovementNextUpdate) == 0x72);
''' + methods + r'''
int main() {
    for (int state = 0; state < 8; ++state)
    for (int mode = 0; mode < 3; ++mode)
    for (int flags = 0; flags < 256; ++flags)
    for (int bits = 0; bits < 4; ++bits) {
        Handler handler{};
        handler.answer = mode == 2;
        ActorMover mover{};
        mover.eState = state;
        mover.m_pPathHandler = mode ? &handler : nullptr;
        mover.bPathingFailed = (bits & 1) != 0;
        mover.bStopMovementNextUpdate = (bits & 2) != 0;
        mover.guard = true;
        mover.FailedPathDestination.uiFlags = static_cast<unsigned char>(flags);
        mover.FailedPathDestination.tail = 0x5a;
        Actor actor{};
        actor.pActorMover = &mover;
        ActorMover expected = mover;
        if (mode == 1) expected.eState = 6;
        expected.bStopMovementNextUpdate = bits != 0 || state != 6;
        expected.bPathingFailed = false;
        expected.FailedPathDestination.uiFlags |= 2;
        for (int n = 0; n < 2; ++n) {
            handler.probes = 0;
            int probes = mover.eState != 6 && mode != 0;
            actor.StopMoving();
            assert(handler.probes == probes);
            assert(!std::memcmp(&mover, &expected, sizeof(mover)));
        }
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 actor stop test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 24576 actor stop cases with repeat calls passed')


if __name__ == '__main__':
    run()
