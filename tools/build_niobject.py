#!/usr/bin/env python3
"""Measure the Gamebryo base object providers against the eight Win32 BS libraries."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess

from build_native_modules import MODULES, MODULE_BUILD, archive, probe
from build_x64 import ROOT, compile_unit, find_msvc, is_native_coff
from link_x64 import compile_allocator
from x64_link_symbols import describe
from x64_sources import prepare_selected_tree


BUILD = MODULE_BUILD.parent / 'niobject-x86'
SOURCE = 'src/gamebryo2.2/corelibs/nimain/niloddata.cpp'
REFERENCE = 'src/gamebryo2.2/corelibs/nimain/nirefobject.cpp'
RANGE = 'src/gamebryo2.2/corelibs/nimain/nirangeloddata.cpp'
PROVIDERS = {
    'NiObject': SOURCE,
    'NiRefObject': REFERENCE,
    'NiMemObject': 'tools/x64/fnv_native_allocator.cpp',
    'NiViewerStrings': 'src/gamebryo2.2/corelibs/nimain/niviewerstrings.cpp',
    'NiRTTI': 'tools/x64/fnv_native_nirtti.inl',
    'NiStreamGroup': 'tools/x64/fnv_native_nistream_group.inl',
    'NiStrings': 'tools/x64/fnv_native_string_table.inl',
    'NiBound': 'src/gamebryo2.2/corelibs/nimain/nibound.cpp',
    'NiHandles': 'tools/x64/fnv_native_scene_handles.inl',
    'NiPropertyFlags': 'src/gamebryo2.2/corelibs/nimain/niproperty.cpp',
    'NiPoint3': 'src/gamebryo2.2/corelibs/nimain/nipoint3.cpp',
    'NiPlane': 'src/gamebryo2.2/corelibs/nimain/niplane.cpp',
    'NiMatrix3': 'src/gamebryo2.2/corelibs/nimain/console/nimatrix3.cpp',
    'NiUIntMap': 'include/NiUIntMap.inl',
    'NiShaderRTTI': 'tools/x64/fnv_win32_shader_rtti.inl',
    'NiShader': 'tools/x64/fnv_win32_shader_base.inl',
}


def build_providers(cl, env):
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    for folder in ('obj', 'logs'):
        (BUILD / folder).mkdir(parents=True, exist_ok=True)
    sources = BUILD / 'sources'
    # menu_storage.h includes headers relative to its tree. Keep its closure
    # alongside the new ABI for test_menu --niobject, without archiving Menu.
    selected = [src for src in PROVIDERS.values() if src.startswith('src/')] + [RANGE]
    prepare_selected_tree(ROOT, sources, [*selected, 'src/bsmenu/menu_storage.h'], 'x86')
    for source in selected:
        if (sources / source).read_bytes() != (ROOT / source).read_bytes():
            raise ValueError(f'Unexpected native rewrite of {source}; check layout assertions')

    def compile_archive(source, name):
        (index, unit), = [(i, u) for i, u in enumerate(units, 1) if u['source'] == source]
        result = compile_unit(index, unit, cl, env, BUILD, sources, False, 'x86')
        if result['error']:
            raise RuntimeError(f"{result['error']}: {result['log']}")
        return archive(cl, env, BUILD, name, [Path(result['object'])])

    # Compile a real consumer for the runtime test, but keep it out of the diagnostic.
    compile_archive(RANGE, 'NiRangeLODData')
    definitions = {}
    for name, source in PROVIDERS.items():
        if name == 'NiMemObject':
            # The game owns these operators in allocator support, not NiSystem.
            allocator = compile_allocator(cl, env, BUILD, sources)
            definitions[name] = archive(cl, env, BUILD, name, [allocator])
        elif source.endswith('.inl'):
            # Compile the same definitions that the game includes in larger
            # units, without pulling in unrelated classes from those units.
            implementation = sources / 'include' / Path(source).name
            if implementation.read_bytes() != (ROOT / source).read_bytes():
                raise ValueError(f'Stale native implementation: {source}')
            obj = BUILD / 'obj' / (implementation.stem + '.obj')
            subprocess.run([cl, '/c', '/nologo', '/MT', '/EHsc', '/Gy', '/O2', '/std:c++17',
                            '/W4', '/WX', '/wd4099', '/wd4201', '/Zc:sizedDealloc-',
                            '/FI' + str(sources / 'include/fnv_x64.h'), '/Fo' + str(obj),
                            '/Tp' + str(implementation)], cwd=BUILD, env=env, check=True)
            if not is_native_coff(obj, 'x86'):
                raise RuntimeError(f'Not a Win32 object: {obj}')
            definitions[name] = archive(cl, env, BUILD, name, [obj])
        else:
            definitions[name] = compile_archive(source, name)
    return definitions


def compare_providers(cl, env, definitions):
    # Re-link both sides against the same libraries. Do not borrow the counts
    # of an earlier report, or add the rest of NiMain to the diagnostic.
    roots = {name: MODULE_BUILD for name in MODULES}
    groups = [(m,) for m in MODULES] + [MODULES]
    previous = MODULES
    for name in definitions:
        groups.append((name,))
        groups.extend((m, name) for m in previous)
        previous += (name,)
        groups.append(previous)
        # Singles and pairs are already probed above. Also test the entire
        # Gamebryo subset without any incidental definitions from BS modules.
        if len(previous) > len(MODULES) + 2:
            groups.append(previous[len(MODULES):])
    with ThreadPoolExecutor(3) as pool:
        results = pool.map(lambda group: probe(cl, env, BUILD, group, library_dirs=roots), groups)
        links = dict(zip(groups, results))

    previous = MODULES
    for name, symbols in definitions.items():
        result = write_report(links, previous, name, symbols)
        previous += (name,)
    return result


def write_report(links, previous, name, definitions):
    def delta(group):
        before, after = links[group], links[group + (name,)]
        old, new = set(before['unresolved']), set(after['unresolved'])
        conflicts = set(after['duplicate_definitions'])
        resolved = ((old - new) & definitions) - conflicts
        return dict(before=len(old), after=len(new), supplied=sorted(resolved),
                    other_removed=sorted(old - new - resolved), added=sorted(new - old),
                    duplicates_before=sorted(before['duplicate_definitions']),
                    duplicates_after=sorted(conflicts), linked=after['exit_code'] == 0)

    combined = delta(previous)
    report = dict(target='Win32', source=PROVIDERS[name], baseline=previous, combined=combined,
                  individual={m: delta((m,)) for m in previous},
                  provider=links[name,],
                  symbols={s: describe(s) for s in combined['supplied'] + combined['added']})
    if len(previous) > len(MODULES):
        report['gamebryo'] = delta(previous[len(MODULES):])
    path = BUILD / (name.lower() + '-link.json')
    path.write_text(json.dumps(report, indent=2), encoding='utf-8')
    print(f"{name}: {len(combined['supplied'])} supplied, {len(combined['other_removed'])} other removed, "
          f"{len(combined['added'])} new; "
          f"{combined['before']} -> {combined['after']} missing. Report: {path}")
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--strict', action='store_true', help='Require the combined image to link')
    parser.add_argument('--strict-base', action='store_true',
                        help='Require the Gamebryo base to link without any BS libraries')
    args = parser.parse_args()
    if any(not (MODULE_BUILD / (name + '.lib')).is_file() for name in MODULES):
        parser.error('Run tools/build_native_modules.py first')
    cl, env = find_msvc('x86')
    result = compare_providers(cl, env, build_providers(cl, env))
    base = result['gamebryo']
    print(f"Gamebryo base alone: {base['after']} missing, {len(base['duplicates_after'])} duplicates, "
          f"linked={base['linked']}")
    if not result['combined']['linked']:
        print('Diagnostic only: the combined image did NOT link.')
        if args.strict:
            raise SystemExit(1)
    if args.strict_base and not base['linked']:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
