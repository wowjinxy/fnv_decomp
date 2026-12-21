#!/usr/bin/env python3
"""Run the native Win32 bounded draws, floating-point draws and their callers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import native, prepare_headers, section


def run():
    rng = 'src/bscore/bsrandom.cpp'
    helpers = 'src/bscore/bsrandom.inl'
    script = 'src/fallout_shared/tesconditionfunctions.cpp'
    menu = 'src/fallout/interface/menus/hackingmenu.cpp'
    lists = 'src/bscore/bssimplelist.inl'
    bodies = [
        section(rng, 'MersenneTwister::MersenneTwister()'),
        section(rng, 'void MersenneTwister::BSRandom_Seed('),
        section(rng, 'unsigned int MersenneTwister::GetRandomUInt(unsigned'),
        section(rng, 'unsigned int MersenneTwister::GetRandomUInt()'),
        section(helpers, 'MersenneTwister* MersenneTwister::GetRandomGenerator()'),
        section(helpers, 'float MersenneTwister::Float0To1()'),
        section(helpers, 'bool MersenneTwister::Bool('),
        section(helpers, 'float RandomFloat0To1()'),
        section(helpers, 'bool RandomBoolean('),
        section(script, 'unsigned int RandomUnsignedInt(unsigned int aiMax)'),
        section('src/fallout_shared/tesscript.cpp', '__declspec(thread) bool g_scriptConsoleOutput =', end=';'),
        section('src/fallout_shared/tesscriptrunmanager.cpp', 'bool __cdecl IsScriptDebuggingEnabled()'),
        section(script, 'bool Script::EvaluateRandomPercentage('),
        section('src/fallout_shared/tesscriptfunctions.cpp', 'bool Script::GetRandomPercent('),
        section(menu, 'int __cdecl Random_GetSign(char*, char*)\n{'),
        section(lists, 'template<class T> BSSimpleList<T>::BSSimpleList()'),
        section(lists, 'template<class T> BSSimpleList<T>::BSSimpleList(T& item)'),
        section(lists, 'template<class T> void BSSimpleList<T>::AddHead(T& item)'),
        section(lists, 'template<class T> void BSSimpleList<T>::RemoveAll()'),
        section(lists, 'template<class T> BSSimpleList<T>::~BSSimpleList()'),
        section(menu, 'struct FUN_007687b0_shell : BSSimpleList<char*>', end='};'),
        section(menu, 'void FUN_007687b0_shell::HackingMenu_WordList_Shuffle()'),
    ]
    # Isolate Prepare's similarity gate without opening the word dictionary.
    gate, = (line.strip() for line in native(menu).splitlines()
             if line.strip().startswith('accepted = (similarity > 0 ||'))
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'random_bounds_smoke.cpp'
    with TemporaryDirectory(prefix='fnv-random-bounds-') as temp:
        out = Path(temp)
        env.update(TEMP=temp, TMP=temp)
        prepare_headers(out, runtime, source.name)
        for name in ('bsrandom.h', 'bsrandom_decls.h'):
            (out / name).write_text(native('src/bscore/' + name), encoding='latin1')
        (out / 'random_bounds.inl').write_text('\n'.join(bodies), encoding='latin1')
        (out / 'hacking_gate.inl').write_text(gate, encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'random_bounds.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + temp, '/I' + str(runtime),
                str(source), str(runtime / 'fnv_native_allocator.cpp'), '/Zc:sizedDealloc-', '/Fe:' + str(image),
                '/link', '/MANIFEST:EMBED', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 random bounds test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: shared bounds, float thresholds, percentages and word-list shuffle passed')


if __name__ == '__main__':
    run()
