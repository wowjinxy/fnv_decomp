#!/usr/bin/env python3
"""Exercise the Win32 console print gate without a display or console queue."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


def run():
    script = 'src/fallout_shared/tesscriptfunctions.cpp'
    bodies = [
        section(script, 'unsigned char DAT_011f158c =', end=';'),
        section(script, 'void CombatController_SetShowVerboseMessages('),
        section(script, 'unsigned char __cdecl CombatController_GetShowVerboseMessages()'),
        section('src/fallout/interface/interface.cpp', 'bool InterfaceManager::TESTextureList_GetTextureCount()'),
        section('src/fallout_shared/bgsdecalmanager.cpp', 'bool ConsoleManager::IsConsoleActive()'),
        section('src/fallout/ai/processlists.cpp', 'void __cdecl Interface_PrintLine(const char* text, ...)'),
    ]
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    source = runtime / 'console_gate_smoke.cpp'
    scratch = ROOT / 'out'
    scratch.mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='console-gate-', dir=scratch) as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, source.name)
        (out / 'console_gate.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / 'console_gate.exe'
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                str(source), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 console gate test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: console gate, singleton order, visibility and variadic forwarding passed')


if __name__ == '__main__':
    run()
