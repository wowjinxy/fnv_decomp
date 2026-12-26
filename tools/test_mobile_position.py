"""Exercise native Win32 position and movement mode with isolated inputs."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import port_source


def movement_inputs():
    def read(path):
        return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')

    def method(source, name):
        start = source.index('unsigned int ' + name + '()')
        return source[start:source.index('}', start) + 1]

    mover = read('src/fallout/ai/movement/actormover.cpp')
    player = read('src/fallout/ai/movement/playermover.cpp')
    cell = read('src/fallout_shared/tesobjectcell.cpp')
    return '\n'.join([
        method(mover, 'ActorMover::GetPreferredMoveModeType'),
        method(mover, 'ActorMover::GetActorStateFlags'),
        method(mover, 'ActorMover::GetMoveMode'),
        method(cell, 'PlayerMover::GetActorStateFlags'),
        method(player, 'PlayerMover::GetMoveMode'),
    ])


def main():
    cl, env = find_msvc('x86')
    path = 'src/fallout/ai/mobileobject.h'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = source.index('NiPoint3* MobileObject::GetPos() const')
    with TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        directory = Path(folder)
        (directory / 'movement.inl').write_text(movement_inputs(), encoding='latin1')
        (directory / 'position.inl').write_text(source[start:source.index('#endif', start)], encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = directory / ('position-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt,
                            '/I' + folder, '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/mobile_position_smoke.cpp'), '/Fe:' + str(image)],
                           cwd=folder, env=env, check=True)
            subprocess.run([image], cwd=folder, check=True, timeout=15)
            print('Win32', opt, 'mobile position and movement checks passed')


if __name__ == '__main__':
    main()
