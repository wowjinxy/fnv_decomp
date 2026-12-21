#!/usr/bin/env python3
"""Run the native Win32 weighted picker and BSCore RNG against borrowed arrays."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, prepare_headers, section


def run():
    rng = 'src/bscore/bsrandom.cpp'
    shader = 'src/fallout/magic/magicshaderhiteffect.cpp'
    bodies = [
        section(rng, 'MersenneTwister::MersenneTwister()'),
        section(rng, 'void MersenneTwister::BSRandom_Seed('),
        section(rng, 'unsigned int MersenneTwister::GetRandomUInt(unsigned'),
        section('src/bscore/bsrandom.inl', 'MersenneTwister* MersenneTwister::GetRandomGenerator()'),
        section('src/fallout_shared/tesconditionfunctions.cpp', 'unsigned int RandomUnsignedInt(unsigned int aiMax)'),
        section(shader, 'template <class T> class WeightedResultList',
                'template<> unsigned int& BSSimpleArray<unsigned int>::GetAt(int index)', end='}'),
        section(shader, 'template<class T> T WeightedResultList<T>::FindFirstItemExceedingRemaining()'),
    ]
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'weighted_results_smoke.cpp'
    scratch = ROOT / 'out'
    scratch.mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='fnv-weighted-results-', dir=scratch) as temp:
        out = Path(temp)
        env.update(TEMP=temp, TMP=temp)
        prepare_headers(out, runtime, source.name)
        for name in ('bsrandom.h', 'bsrandom_decls.h'):
            (out / name).write_text(native('src/bscore/' + name), encoding='latin1')
        (out / 'weighted_results.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'weighted_results.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + temp, '/I' + str(runtime),
                str(source), '/Fe:' + str(image), '/link', '/MANIFEST:EMBED', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 weighted picker test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: weighted selection, unsigned boundaries and shared draw counts passed')


if __name__ == '__main__':
    run()
