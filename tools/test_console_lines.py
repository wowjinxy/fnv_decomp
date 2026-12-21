#!/usr/bin/env python3
"""Exercise the Win32 console output and history lists without the UI."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


def string_methods():
    strings = 'src/bscore/bsstring.cpp'
    tile = 'src/bsmenu/tile3d.cpp'
    return '\n'.join((
        section('include/BSStringReads.inl', 'template <class T> inline const T* BSStringT<T>::String() const'),
        section(tile, 'template <class T> inline unsigned int BSStringT<T>::Length() const'),
        section(strings, 'unsigned int __cdecl BSMAX(unsigned int auiFirst,'),
        section(strings, 'namespace {\nenum', 'template BSStringT<char>& BSStringT<char>::operator=(', end=';'),
        section('src/fallout_shared/extradataobjects.cpp',
                'template <> bool BSStringT<char>::Set(const BSStringT<char>& source)'),
        section('src/bsmenu/debugtext_ob1_variant.cpp',
                'template <> inline BSStringT<char>& BSStringT<char>::operator=(const BSStringT<char>&', end=' }'),
    ))


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    smoke = runtime / 'console_lines_smoke.cpp'
    scratch = ROOT / 'out'
    scratch.mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='console-lines-', dir=scratch) as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, smoke.name)
        menu = 'src/fallout/interface/menuconsole.cpp'
        definitions = [
            string_methods(),
            section(menu, 'template <> void ConsoleStringList::RemoveAll()'),
            section('src/fallout/interface/interfacemanager.cpp',
                    'NiTPointerListBase_DFALL_NiTListItem_BSStringT_char______BSStringT_char___::'),
            section('src/fallout_shared/animation.cpp',
                    'NiTList_BSStringT_char___::NiTList_BSStringT_char___()', end=';'),
            section(menu, 'NiTList_BSStringT_char___::~NiTList_BSStringT_char___()', end=';'),
        ]
        (out / 'console_strings.inl').write_text('\n'.join(definitions), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / ('console_lines_' + opt[1:] + '.exe')
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                str(smoke), str(runtime / 'fnv_native_allocator.cpp'),
                str(runtime / 'fnv_native_global_new.cpp'),
                '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 console list test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: console output, command history and string ownership passed')


if __name__ == '__main__':
    run()
