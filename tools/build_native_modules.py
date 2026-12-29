#!/usr/bin/env python3
"""Build Win32 module libraries and diagnose dependencies without game stubs."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, TARGETS, compile_unit, find_msvc
from link_x64 import SDK_LIBRARIES, is_native_image, repeated_units, summarize
from x64_frontier import Object
from x64_link_symbols import describe
from x64_sources import prepare_selected_tree


MODULES = ('BSAudio', 'BSCore', 'BSHavok', 'BSMain', 'BSMenu', 'BSShader', 'BSSystem',
           'BSSystemUtilities')
MODULE_BUILD = ROOT / 'out/native-modules/eight-x86'
# The matching recipe moved all functions to the /Ob1 variant. Compile
# the remaining declarations too, but never let them mask a missing recipe.
SHADER_DECLARATIONS = 'src/bsshader/shadowscenelight_od_variant.cpp'


def build_objects(cl, env, out, jobs):
    groups = {}
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    extra = []
    if (ROOT / SHADER_DECLARATIONS).is_file() and not any(
            u['source'] == SHADER_DECLARATIONS for u in units):
        extra.append(SHADER_DECLARATIONS)
        units.append(dict(source=SHADER_DECLARATIONS, flags=[]))
    for name in MODULES:
        folder = 'src/' + name.lower() + '/'
        files = {p.relative_to(ROOT).as_posix() for p in (ROOT / folder).rglob('*')
                 if p.suffix.lower() in ('.cpp', '.cc', '.c', '.cxx')}
        listed = [u['source'] for u in units if u['source'].startswith(folder)]
        if not files or files != set(listed):
            raise ValueError(f'{name}: folder and manifest disagree: {files ^ set(listed)}')
        groups.update(dict.fromkeys(files, name))
    selected = [(i, unit) for i, unit in enumerate(units, 1) if unit['source'] in groups]
    sources = out / 'sources'
    prepare_selected_tree(ROOT, sources, groups, 'x86')
    for layout in ('src/bsaudio/audio_sound_map.h', 'src/bsmenu/menu_storage.h',
                   'src/bscore/bs_string_map.h', 'src/bscore/bs_pooled_pointer_list.h',
                   'src/bscore/bs_pooled_pointer_list_base.h',
                   'src/bssystemutilities/console/bsawardssystemutility_console_decls.h'):
        if (sources / layout).read_bytes() != (ROOT / layout).read_bytes():
            raise ValueError(f'Generated {layout} differs from source; check layout assertions')
    for folder in ('obj', 'logs'):
        (out / folder).mkdir(exist_ok=True)
    with ThreadPoolExecutor(jobs) as pool:
        rows = list(pool.map(lambda pair: compile_unit(*pair, cl, env, out, sources, False, 'x86'), selected))
    errors = [r['log'] for r in rows if r['error']]
    report = dict(target=TARGETS['x86'], syntax_only=False, units=len(rows),
                  passed=len(rows) - len(errors), failed=len(errors), results=rows)
    if errors:
        (out / 'report.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
        raise RuntimeError(f'{len(errors)} files failed; first log: {errors[0]}')
    # Some matching recipes split functions from one source into several rows.
    # Compile every row. Use the full game's COFF comparison before omitting
    # any repeat; different definitions must still reach the strict link.
    objects, repeated = repeated_units([Path(row['object']) for row in rows],
                                       {'units': [unit for _, unit in selected]})
    for match in repeated:
        for key in ('omitted_index', 'retained_index'):
            match[key] = rows[match[key] - 1]['index']
    if extra:
        # MSVC can emit a vector-constructor iterator from the included headers.
        # Permit only shared COMDATs also emitted by the actual /Ob1 unit.
        by_source = {row['source']: Path(row['object']) for row in rows}
        sibling = Object(by_source['src/bsshader/shadowscenelight_od_variant_ob1_variant.cpp'])
        shared = {s.name for s in sibling.symbols if s and s.storage == 2 and s.section > 0
                  and sibling.sections[s.section][3] & 0x1000}  # IMAGE_SCN_LNK_COMDAT
        declarations = Object(by_source[SHADER_DECLARATIONS])
        for s in declarations.symbols:
            if s and s.storage == 2 and (s.section <= 0 or s.name not in shared
                                         or not declarations.sections[s.section][3] & 0x1000):
                raise ValueError(f'{SHADER_DECLARATIONS}: {s.name} needs a game build recipe')
    report.update(repeated_units=repeated, sources=len(groups), archived_objects=len(objects),
                  declarations_only=extra)
    (out / 'report.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
    members = set(objects)
    return {m: [Path(r['object']) for r in rows
                if groups[r['source']] == m and Path(r['object']) in members] for m in MODULES}


def archive(cl, env, out, name, objects):
    lib = Path(cl).with_name('lib.exe')
    target = out / (name + '.lib')
    subprocess.run([lib, '/NOLOGO', '/MACHINE:X86', '/OUT:' + str(target), *objects],
                   cwd=out, env=env, check=True)
    members = subprocess.check_output([lib, '/NOLOGO', '/LIST', target], cwd=out, env=env, text=True)
    if sorted(map(Path, members.splitlines())) != sorted(objects):
        raise RuntimeError(f'Unexpected library members: {name}')
    print(f'{name}: {len(objects)} Win32 objects archived', flush=True)
    return {s.name for obj in objects for s in Object(obj).symbols if s and s.storage == 2 and s.section > 0}


def probe(cl, env, out, modules, *, extra_objects=(), library_dirs=None):
    # Side checks may supply real objects owned outside the module folders.
    # Keep those inputs and logs separate from the normal module comparison.
    name = '+'.join([*modules, *(p.stem for p in extra_objects)])
    roots = library_dirs or {}
    log = out / (name + '.log')
    # Never publish a DLL/import library from a diagnostic link.
    with TemporaryDirectory(dir=out) as work, log.open('wb') as stream:
        # Each call has its own directory. Long module lists can otherwise
        # exceed link.exe's output path limit even when the log still fits.
        image = Path(work) / 'probe.dll'
        result = subprocess.run([
            Path(cl).with_name('link.exe'), '/NOLOGO', '/DLL', '/MACHINE:X86', '/INCREMENTAL:NO',
            '/OPT:NOREF', '/OPT:NOICF', '/OUT:' + str(image),
            *('/WHOLEARCHIVE:' + str(roots.get(m, out) / (m + '.lib')) for m in modules),
            *extra_objects, *SDK_LIBRARIES,
        ], cwd=work, env=env, stdout=stream, stderr=subprocess.STDOUT)
        if not result.returncode and not is_native_image(image, 'x86', dll=True):
            raise RuntimeError(f'No valid Win32 image: {name}')
    counts = summarize(log.read_text(errors='replace'))
    if result.returncode not in (0, 1120, 1169) or (result.returncode and
            not (counts['unresolved'] or counts['duplicate_definitions'])):
        raise RuntimeError(f'Unexpected link failure {result.returncode}: {log}')
    print(f"{name}: {len(counts['unresolved'])} unresolved, "
          f"{len(counts['duplicate_definitions'])} duplicate names", flush=True)
    return dict(exit_code=result.returncode, **counts)


def compare(links, definitions):
    edges = []
    for first, second in combinations(MODULES, 2):
        pair = links[first + '+' + second]
        for consumer, provider in ((first, second), (second, first)):
            needed = set(links[consumer]['unresolved'])
            # Count a dependency only when the symbol is present in the
            # provider AND gone in the pair link, without a definition clash.
            supplied = (needed & definitions[provider]) - set(pair['unresolved']) - set(pair['duplicate_definitions'])
            edges.append(dict(consumer=consumer, provider=provider,
                              supplied={k: describe(k) for k in sorted(supplied)}))
    return edges


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=int, default=6)
    parser.add_argument('--strict', action='store_true', help='Fail if the combined link fails')
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error('--jobs must be positive')
    out = MODULE_BUILD
    out.mkdir(parents=True, exist_ok=True)
    cl, env = find_msvc('x86')
    objects = build_objects(cl, env, out, args.jobs)
    defs = {m: archive(cl, env, out, m, paths) for m, paths in objects.items()}
    # Each combination has its own log and scratch directory. Bound concurrent
    # linkers independently of compiler parallelism and preserve report order.
    groups = [group for n in range(1, len(MODULES) + 1) for group in combinations(MODULES, n)]
    with ThreadPoolExecutor(min(args.jobs, 3)) as pool:
        results = pool.map(lambda group: probe(cl, env, out, group), groups)
        links = {'+'.join(group): result for group, result in zip(groups, results)}
    combined = links['+'.join(MODULES)]
    summary = dict(target=TARGETS['x86'], combined_linked=combined['exit_code'] == 0,
                   dependencies=compare(links, defs), probes=links)
    path = out / 'module-link.json'
    path.write_text(json.dumps(summary, indent=2), encoding='utf-8')
    print(f'Win32 diagnostic report: {path}')
    if not summary['combined_linked']:
        print('Static libraries built; combined image did NOT link.')
        if args.strict:
            raise SystemExit(1)


if __name__ == '__main__':
    main()
