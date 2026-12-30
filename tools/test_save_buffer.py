#!/usr/bin/env python3
"""Run the Win32 save writer from a native object build, without game data or a save file."""

import argparse
import json
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory
import time

from build_x64 import ROOT, find_msvc, is_native_coff
from link_x64 import compile_allocator
from x64_frontier import Object


def writer_methods(sources, paths):
    # As in the stage-pool test, leave out unrelated functions in the same units.
    # Linkers still demand their external symbols even with /Gy and /OPT:REF.
    pattern = re.compile(
        r'^(?:(?:unsigned )?[\w*]+ )?(?:__cdecl )?(?:BGSSave(?:Game|Form)Buffer::(?:~?BGSSave(?:Game|Form)Buffer|'
        r'GetForm|GetReference|GetActor|GetFormAsReference|GetActorReference|'
        r'ExpandBuffer|ShiftBuffer|WriteAtOffset|SaveData|FUN_00865e50|SaveString|'
        r'StartVariableSizedValue|SaveVariableSizedValue(?:_00865ff0)?|GetPos|SetChunk|'
        r'GetSize|GetOverhead|Save|FUN_00865c40|GetHavokWorldObjectCountInSceneGraph_0084e3a0)|'
        r'SetSaveSizeType|WriteSaveBytes|GetSizeTypeSize|GetSizeTypeForSize|WriteValueByType|'
        r'WriteTypedValue|ReadValueBySizeType|SaveLoadFile::Write|BGSSaveLoadManager::InterfaceManager_GetMenuMode)'
        r'\((?!NiMatrix3\*)[^\n]*?(?:\{[^\n]*\}$|\n(?:    : [^\n]+\n)?\{\n.*?^\})',
        re.MULTILINE | re.DOTALL)
    writer = '\n'.join(body for path in paths for body in
                       pattern.findall((sources / path).read_text(encoding='latin1')))
    # The writer fixture owns an actual manager. Supply its constructor and
    # destructor without pulling in save services, the UI or the disk backend.
    lifetime = sources / 'include/fnv_win32_save_lifetime.inl'
    if not lifetime.exists():
        return writer
    from test_x86_actor_stop import method
    from test_x86_save_manager import core_strings, list_methods
    impl = lifetime.read_text(encoding='latin1')
    file = (sources / 'src/fallout/misc/saveload/bgssaveloadfile.cpp').read_text(encoding='latin1')
    return '\n'.join((
        '#include <climits>\n#include "BSSimpleList.h"\n#include "BGSSaveLoadFileEntry.h"',
        '#undef GetForm  // Windows spooler macro, not the save-buffer member',
        core_strings(), list_methods(),
        impl[impl.index('// 0084FDA0'):impl.index('// 008527D0')],
        '#include "fnv_win32_save_list.inl"',
        method(file, 'void __fastcall Bgssaveloadfile_ReleaseStorage_00846690('),
        writer,
    ))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, required=True, help='Win32 build directory with sources and report.json')
    build = parser.parse_args().build.resolve()
    report = json.loads((build / 'report.json').read_bytes())
    if report['target'] != 'i686-pc-windows-msvc' or report['syntax_only']:
        parser.error('Expected a compiled Win32 build.')
    wanted = ('src/fallout/misc/saveload/bgssavegamebuffer.cpp',
              'src/fallout/misc/saveload/bgssaveformbuffer.cpp', 'src/staging/blk_00860000_od.cpp',
              'src/fallout/misc/saveload/bgssaveloaddefines.cpp', 'src/fallout/misc/saveload/bgssaveloadfile.cpp')
    paths = {r['source']: Path(r['object']) for r in report['results'] if r['source'] in wanted and not r['error']}
    if not all(path in paths and is_native_coff(paths[path], 'x86') for path in wanted):
        parser.error('Missing Win32 objects; build ' + ', '.join(wanted))
    providers = {s.name for path in paths.values() for s in Object(path).symbols
                 if s and s.storage == 2 and s.section > 0}
    for name in ('?SaveData@BGSSaveGameBuffer@@QAEXPAXHH@Z', '?SaveData@BGSSaveFormBuffer@@QAEXPAXHH@Z',
                 '?SaveData@BGSSaveFormBuffer@@QAEXPAXIH@Z', '?SaveData@BGSSaveFormBuffer@@QAEXPAXGG@Z',
                 '?FUN_00865e50@BGSSaveFormBuffer@@QAEXPAXIH@Z',
                 '?Write@SaveLoadFile@@QAEIPBXI@Z', '?WriteValueByType@@YAXPAVSaveLoadFile@@II@Z'):
        if name not in providers:
            raise RuntimeError(f'Missing Win32 writer: {name}')

    cl, env = find_msvc('x86')
    linker = Path(cl).with_name('link.exe')

    with TemporaryDirectory(prefix='fnv-save-buffer-') as temp:
        out = Path(temp)
        sources = build / 'sources'
        (out / 'writer.inl').write_text(writer_methods(sources, wanted), encoding='latin1')
        allocator = compile_allocator(cl, env, out, sources)
        test = ROOT / 'tools/x64/save_buffer_smoke.cpp'
        subprocess.run([cl, '/nologo', '/c', '/MT', '/EHsc', '/std:c++17', '/Gy', '/O2',
                        '/I' + str(sources / 'include'), '/I' + str(sources / 'src/fallout/misc/saveload'),
                        '/I' + str(out), '/Focheck.obj', str(test)],
                       cwd=out, env=env, check=True)
        subprocess.run([linker, '/machine:x86', '/subsystem:console', '/incremental:no', '/opt:ref', '/out:check.exe',
                        'check.obj', allocator], cwd=out, env=env, check=True)
        image = out / 'check.exe'
        subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
        # Windows may briefly retain the executable mapping after process exit.
        for attempt in range(20):
            try:
                image.unlink()
                break
            except PermissionError:
                if attempt == 19:
                    raise
                time.sleep(0.1)


if __name__ == '__main__':
    main()
