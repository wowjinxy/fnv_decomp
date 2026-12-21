#!/usr/bin/env python3
"""Check the Win32 console singleton, script compiler and owning string lists."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_console_lines import string_methods
from test_pass_pool import prepare_headers, section


def fixture():
    console = 'src/fallout/interface/menuconsole.cpp'
    interface = 'src/fallout/interface/interfacemanager.cpp'
    base = 'NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___'
    return '\n'.join((
        section(console, 'template <> void ConsoleStringList::RemoveAll()'),
        section(interface, f'{base}::{base}()'),
        section('src/fallout_shared/animation.cpp', 'NiTList_BSStringT_char___::NiTList_BSStringT_char___()', end=';'),
        section(console, 'NiTList_BSStringT_char___::~NiTList_BSStringT_char___()', end=';'),
        section('src/fallout_shared/tesscriptcompiler.cpp', 'ScriptCompiler::ScriptCompiler()'),
        section('src/fallout_shared/tesscriptcompiler.cpp', 'ScriptFunctionInfo* GetFunctionByOpcode('),
        section('src/gamebryo2.2/corelibs/nisystem/console/nisystem_copies_038.cpp', 'int BSstricmp('),
        section('src/fallout_shared/tesscriptcompiler.cpp', 'struct ScriptCommandView',
                'bool __cdecl ScriptCompiler_GetFunction('),
        section(console, 'ConsoleManager* ConsoleManager::pInstance =', end=';'),
        section(console, 'ConsoleManager::ConsoleManager()'),
        section(console, 'ConsoleManager::~ConsoleManager()'),
        section(console, 'void ConsoleManager::Init()'),
        section(console, 'ConsoleManager* ConsoleManager::Instance(bool'),
        section(interface, 'void DestroyMenuConsoleSingleton()'),
    ))


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    smoke = runtime / 'console_lifetime_smoke.cpp'
    scratch = ROOT / 'out'
    scratch.mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='console-lifetime-', dir=scratch) as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, smoke.name)
        (out / 'console_strings.inl').write_text(string_methods(), encoding='latin1')
        (out / 'console_lifetime.inl').write_text(fixture(), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / ('console_lifetime_' + opt[1:] + '.exe')
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                str(smoke), str(runtime / 'fnv_native_allocator.cpp'),
                str(runtime / 'fnv_native_global_new.cpp'),
                '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 console lifetime test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: console singleton, compiler checks, owned lists and restart passed')


if __name__ == '__main__':
    run()
