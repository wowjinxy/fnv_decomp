"""Inspect the Win32 native COFF job dispatcher and the actual strict-link providers.

Usage: py -3 tools/check_hk_dynamics.py out/<build>/x86/delta/link.rsp
This checks MSVC's unoptimized x86 switch form. It is not a runtime simulation.
"""
import argparse
from pathlib import Path
from struct import unpack_from

from x64_frontier import Object, I386


# PC jump table D01F78, indexed by the first byte of the current job.
CASES = [
    (2347, 'integrateJob@fnv_00d95cf0'),
    (2831, 'hkCpuBuildAccumulatorsJob'),
    None,
    (2346, 'hkpSingleThreadedJobsOnIsland_cpuFireJacobianSetupCallbackJob'),
    (2831, 'hkCpuBuildJacobiansJob'),
    (2831, 'hkCpuSplitSimulationIslandJob@fnv_00d94340'),
    (2134, 'hkCpuSolveConstraintsJob'),
    (2831, 'hkCpuSolveApplyGravityJob'),
    (2831, 'hkCpuSolveConstraintBatchJob@fnv_00d94570'),
    (2831, 'hkCpuSolveIntegrateVelocitiesJob'),
    (2831, 'hkCpuSolveExportResultsJob'),
    (2348, 'hkCpuIntegrateMotionJob'),
    (2345, 'hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob'),
    (2344, 'hkCpuAgentSectorJob'),
    (2349, 'hkCpuPostCollideJob'),
    (2344, 'hkCpuAgentSectorJob'),
]


def code(obj, section):
    first = 56 if obj.data[:4] == b'\0\0\xff\xff' else 20
    length, raw = unpack_from('<II', obj.data, first + 40 * (section - 1) + 16)
    return obj.data[raw:raw + length]


def check(response):
    inputs = [Path(row.strip('"')) for row in response.read_text().splitlines() if row.endswith('.obj"')]
    units = {}
    for unit in {x[0] for x in CASES if x} | {2807, 2352}:
        path, = [p for p in inputs if p.name.startswith(str(unit) + '-')]
        units[unit] = Object(path)
        assert units[unit].machine == I386
    dispatch = units[2807]
    section, = [i for i in range(1, len(dispatch.sections)) if dispatch.label(i).startswith('?DispatchNodeByKind@')]
    body = code(dispatch, section)
    refs = dict(dispatch.references(section))
    table, = [sym.value for pos, sym in refs.items()
              if sym.section == section and body[pos-3:pos] == b'\xff\x24\x95']
    offsets = [refs[table + 4 * n].value for n in range(len(CASES))]
    assert offsets[13] == offsets[15] and len(set(offsets)) == 15
    for kind, (start, case) in enumerate(zip(offsets, CASES)):
        if not case:
            assert body[start:start+5] == b'\xb8\x01\0\0\0'
            continue
        end = min(x for x in offsets + [table] if x > start)
        pos, = [p for p in refs if start < p < end and body[p-1] == 0xe8]
        assert body[pos+4:pos+7] == b'\x83\xc4\x0c' and body[pos-3] == 0x1c
        unit, name = case
        expected = '?' + name + '@@YAHPAX00@Z'
        assert refs[pos].name == expected, (kind, refs[pos].name, expected)
        obj = units[unit]
        sym, = [s for s in obj.symbols if s and s.section > 0 and s.name == expected]
        calls = [s.name for _, s in obj.references(sym.section)]
        assert sum(s.startswith('?finishJobAndGetNextJob@FnvJobQueueStorage@@') for s in calls) == 1
    post = units[2352]
    assert sum(s.name == '?hkCpuPostCollideJob@@YAHPAX00@Z'
               for i in range(1, len(post.sections)) for _, s in post.references(i)) == 2
    print('Win32: all 16 dynamics entries, 14 providers and 2 direct post-collide calls verified')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('response', type=Path)
    check(parser.parse_args().response)
