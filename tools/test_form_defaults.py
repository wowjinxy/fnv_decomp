#!/usr/bin/env python3
"""Exercise the form lists compiled into the game and verify startup call sites."""

import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc, is_native_coff
from x64_frontier import Object


def verify_lists(paths):
    def read(source):
        return Object(paths[source])

    obj = read('src/fallout_shared/tesdatahandler.cpp')
    names = {s.name: s for s in obj.symbols if s and s.storage == 2}
    init = next(s for n, s in names.items() if n.startswith('?GenerateDefaultObjects@TESDataHandler@'))
    refs = {s.name for _, s in obj.references(init.section) if s.storage == 2}
    providers = (obj, read('src/bscore/bssimplelist.cpp'), read('src/bscore/bssimplelist_h_unit.cpp'),
                 read('src/fallout_shared/tesform.cpp'), read('src/fallout_shared/tesimagespace.cpp'),
                 read('src/fallout_shared/tesglobal.cpp'), read('src/fallout_shared/tesfaction.cpp'),
                 read('src/fallout_shared/bgsvoicetype.cpp'), read('src/fallout_shared/testopic.cpp'))
    defined = {s.name for o in providers for s in o.symbols if s and s.storage == 2 and s.section > 0}
    # The default object factory owns these two typed BSS pointers. TESRace
    # must reference those very symbols, not its own storage or 32-bit aliases.
    voice_names = ('?g_pDefaultMaleVoiceType@@', '?g_pDefaultFemaleVoiceType@@')
    race = read('src/fallout_shared/tesrace.cpp')
    race_refs = {s.name for section in range(1, len(race.sections)) for _, s in race.references(section)
                 if s.storage == 2 and s.section == 0}
    for prefix in voice_names:
        matches = [n for n, s in names.items() if n.startswith(prefix) and 'BGSVoiceType@@' in n and s.section > 0]
        separate = any(s and s.storage == 2 and s.section > 0 and s.name.startswith(prefix)
                       for s in race.symbols)
        if len(matches) != 1 or separate or matches[0] not in refs or matches[0] not in race_refs:
            raise ValueError(f'Default voice slot not shared by TESDataHandler and TESRace: {prefix}')
    required = {n for n in refs if 'BSSimpleList@' in n or n.startswith(('?DAT_011c', '?g_pLockpickItem@') + voice_names)}
    required = {n for n in required if not n.startswith('?DAT_011ca700@')}  # CameraPathManager
    records = ('?RegisterEditorID@TESForm@', '?InitDefaults@TESImageSpace@', '?SetValue@TESGlobal@',
               '?InitializeFaction@TESFaction@', '??0BGSVoiceType@', '?TESTopic_AddDefaultTopics@')
    missing = required - defined
    missing.update(prefix for prefix in records if not any(n.startswith(prefix) for n in refs & defined))
    getters = {n for n in refs if n.startswith('?Get') and 'List@TESDataHandler@' in n}
    if missing or len(getters) != 14 or len(required) < 63:
        raise ValueError(f'Default form references: {len(required)} list/slot references, '
                         f'{len(getters)} list getters; missing {sorted(missing)}')
    print(f'Checked {len(required)} list/slot references and {len(records)} record calls in the game objects.')


def list_unit(build, directory):
    # The rest of bssimplelist.cpp also defines unrelated combat and quest
    # code. Use the actual staged template bodies, including RemoveSourceItem.
    text = (build / 'sources/src/bscore/bssimplelist.cpp').read_text(encoding='latin1')
    bodies = text[text.index('// Default constructor for BSSimpleList'):text.index('#include <windows.h>')]
    remove = text[text.index('template<class T> void RemoveSourceItem'):text.index('template<> void BSSimpleList<TESFile*>::Remove')]
    start = text.index('template<> void BSSimpleList<TESWorldSpace*>::Remove')
    removal = text[start:text.index('\n', start)]
    unit = directory / 'form_lists.inl'
    unit.write_text('#include "BSSimpleList.h"\nclass TESWorldSpace;\n' + bodies + remove + removal + '\n',
                    encoding='latin1')
    return unit


def run(arch, build, directory):
    build = build.resolve()
    report = json.loads((build / 'report.json').read_bytes())
    paths = {r['source']: Path(r['object']) for r in report['results'] if r['object'] and not r['error']}
    lists = paths['src/bscore/bssimplelist.cpp']
    if not is_native_coff(lists, arch):
        raise ValueError(f'Expected {arch} game objects')
    verify_lists(paths)
    template_bodies = list_unit(build, directory)
    cl, env = find_msvc(arch)
    image = directory / (arch + '.exe')
    subprocess.run([cl, '/nologo', '/MT', '/O2', '/EHsc', '/std:c++17', '/W4', '/WX',
                    '/Zc:sizedDealloc-', '/I' + str(build / 'sources/include'),
                    '/FI' + str(template_bodies), str(ROOT / 'tools/x64/form_defaults_smoke.cpp'),
                    '/Fe' + str(image), '/link', '/INCREMENTAL:NO', '/OPT:REF', '/MACHINE:' + arch],
                   env=env, cwd=directory, check=True)
    subprocess.run([str(image)], cwd=directory, check=True, timeout=30)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('x86', 'x64'):
        parser.add_argument('--' + name, type=Path, default=Path('out') / name)
    args = parser.parse_args()
    with TemporaryDirectory(prefix='fnv-forms-') as scratch:
        for name in ('x86', 'x64'):
            run(name, getattr(args, name), Path(scratch))
