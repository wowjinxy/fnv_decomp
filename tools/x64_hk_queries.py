"""PC DA3400/DA3480 callback registrations, only in the Win32 native build."""
import re

from x64_hk_job_wait import QUEUE, QUERY

REGISTRATION = 'src/staging/blk_00da0000_o2.cpp'
COLLIDE = 'src/havok/physics/collide/query/multithreaded/'
COLLISION = COLLIDE + 'collisionquery/cpu/hkpcpu'
RAY = COLLIDE + 'raycastquery/cpu/hkpcpu'

# PC function -> (callback name, local input view). Never pass a pointer to
# a temporary view as output; D04E80 overwrites the caller's entire slot.
RUN = {
    'df7010': ('hkCpuMoppAabbQueryJob', 'S_00df7010_Input'),
    'df6f80': ('hkCpuPairGetClosestPointsJob', 'Job'),
    'df6b50': ('hkCpuWorldGetClosestPointsJob', 'JobDispatcher::JobQueueSlot'),
    'df79d0': ('hkCpuPairLinearCastJob', 'TaskTarget'),
    'df7340': ('hkCpuWorldLinearCastJob', 'JobDispatcher::JobQueueSlot'),
    'df6950': ('hkCpuKdTreeAabbJob', 'WorkQueue'),
    'df6850': ('hkCpuAabbTreeAabbJob', 'Frame'),
    'df94b0': ('hkCpuShapeRayCastJob', 'JobDispatcher::JobQueueSlot'),
    'df8df0': ('hkCpuWorldRayCastJob', 'MeshRequest'),
    'df7d60': ('hkCpuKdTreeBuildJobFast', 'KdJob'),
    'df7e20': ('hkCpuKdTreeBuildFastDistributedJob', 'ArgStruct'),
    'df8440': ('hkCpuKdTreeBuildFastDistributedSubJob', 'S00df8440_Job'),
    'df8800': ('hkCpuKdTreeBuildSetupJob', 'InDF8800'),
    'df8570': ('hkCpuKdTreeBuildCoordinatorJob', 'S00df8570_Input'),
    'df7c00': ('hkCpuAutoRayBundleJob', 'KdJob2'),
}
UNITS = {
    QUEUE: ('df8570',),
    QUERY: ('df6f80', 'df79d0', 'df6950', 'df7d60', 'df8440', 'df8800', 'df7c00'),
    'src/havok/common/internal/collide/tree/aabbtree/queryutils/hkaabbtreequeryutils.cpp': ('df6850',),
    COLLISION + 'moppaabbjob.cpp': ('df7010',),
    COLLISION + 'worldgetclosestpointsjob_gs_ehsc_nogs_noehsc_variant.cpp': ('df6b50',),
    COLLISION + 'worldlinearcastjob_ehsc_noehsc_variant_rtm_variant.cpp': ('df7340',),
    RAY + 'kdtreebuildjob.cpp': ('df7e20',),
    RAY + 'worldraycastjob_gs_ehsc_nogs_noehsc_variant.cpp': ('df8df0',),
    'src/staging/blk_00de0000_o2_gs_ehsc_nogs_noehsc_variant.cpp': ('df94b0',),
}


def port_job_queries(s, path):
    if path == REGISTRATION:
        a = s.index('typedef void(__cdecl* FuncDA34)();')
        b = s.index('// @fnv 0x00da82d0', a)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != ['0x00da3400', '0x00da3480']:
            raise ValueError('recheck query registration')
        return s[:a] + '#include "fnv_win32_hk_queries.inl"\n' + s[b:]
    if path not in UNITS:
        return s
    for address in UNITS[path]:
        name, view = RUN[address]
        marker = s.index('// @fnv 0x00' + address)
        start = s.rindex('\n', marker, s.index(name + '(', marker)) + 1
        opening = s.index('{', start)
        # The assembled source can contain unindented nested braces.
        end = s.index('\n}', s.index('return jobQueue.GetNextJob(', opening)
                      if view == 'JobDispatcher::JobQueueSlot' else opening)
        body = s[opening + 1:end]
        if '// @fnv' in body or 'nextJobOut' not in s[start:opening]:
            raise ValueError(f'recheck {path}: {address}')
        fetch = 'static_cast<FnvJobQueueStorage*>(rawQueue)->finishJobAndGetNextJob(rawJob, rawJob, 0)'
        if view == 'JobDispatcher::JobQueueSlot':
            decl = f'auto& nextJobOut = *static_cast<{view}*>(rawJob);'
            call = 'return jobQueue.GetNextJob(&nextJobOut,nextJobOut);'
            replacement = 'return ' + fetch + ';'
        else:
            decl = f'auto* nextJobOut = static_cast<{view}*>(rawJob);'
            call = next(l.strip() for l in body.splitlines() if 'ProcessCallback(' in l or '->FinishJob(' in l)
            replacement = 'return ' + fetch + ';'
            if address == 'df8570':
                decl += '\n    auto* jobQueue = static_cast<S00df8570_Enc*>(rawQueue);'
                replacement = 'int iResult = ' + fetch + ';'
            elif address == 'df7e20':
                decl += '\n    ContextHandle jobQueue{static_cast<Ctx*>(rawQueue)};'
                replacement = 'zero = ' + fetch.replace('rawJob, 0)', 'rawJob, result)') + ';'
            elif address == 'df8440':
                replacement = 'int result = ' + fetch + ';'
            elif address == 'df8800':
                body = body.replace('void* pvResult;', 'int pvResult;')
                replacement = 'pvResult = ' + fetch + ';'
        if body.count(call) != 1:
            raise ValueError(f'recheck {path}: {call}')
        body = body.replace(call, replacement)
        signature = f'int __cdecl {name}(void* rawQueue, void* rawJob)'
        definition = (signature + '\n{\n    static_assert(sizeof(' + view + ') <= 128);\n    '
                      + decl + body)
        if address in ('df8570', 'df8df0'):
            # Local view types must not escape their function-specific namespace.
            definition = definition.replace(name + '(', 'runQuery(', 1)
            s += '\n' + signature + '\n{\n    return fnv_00' + address + '::runQuery(rawQueue, rawJob);\n}\n'
        s = s[:start] + definition + s[end:]
    if path == QUERY:
        s += '\n#include "fnv_win32_hk_query_callbacks.inl"\n'
    return '#include "fnv_win32_hk_queries.h"\n' + s
