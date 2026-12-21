#!/usr/bin/env python3
"""Run the native Win32 slot reel methods with their shared BSCore RNG."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, prepare_headers, section


def run():
    rng = 'src/bscore/bsrandom.cpp'
    menu = 'src/fallout/interface/menus/slotmachinemenu.cpp'
    bodies = [
        section(rng, 'MersenneTwister::MersenneTwister()'),
        section(rng, 'void MersenneTwister::BSRandom_Seed('),
        section(rng, 'unsigned int MersenneTwister::GetRandomUInt(unsigned'),
        section(rng, 'unsigned int MersenneTwister::IntInRange('),
        section('src/bscore/bsrandom.inl', 'MersenneTwister* MersenneTwister::GetRandomGenerator()'),
        section('src/bscore/bssimplelist.inl', 'unsigned int GetRandomNumberInRange(', end='}'),
        section(menu, 'int SlotMachineMenu::InterpretSpin()'),
        section(menu, 'int SlotMachineMenu::SelectSpinResults()'),
        section(menu, 'bool SlotMachineMenu::AdjustReels('),
    ]
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'random_reels_smoke.cpp'
    with TemporaryDirectory(prefix='fnv-random-reels-') as temp:
        out = Path(temp)
        env.update(TEMP=temp, TMP=temp)
        prepare_headers(out, runtime, source.name)
        for name in ('bsrandom.h', 'bsrandom_decls.h'):
            (out / name).write_text(native('src/bscore/' + name), encoding='latin1')
        (out / 'random_reels.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'random_reels.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + temp, '/I' + str(runtime),
                str(source), '/Fe:' + str(image), '/link', '/MANIFEST:EMBED', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 random reels test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: reel draws, spin classification, rerolls and adjustments passed')


if __name__ == '__main__':
    run()
