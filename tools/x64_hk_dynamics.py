"""Win32 dynamics jobs: D01E50 dispatch and D04E80 completion."""
import re

from x64_hk_job_insert import SIM, SPLIT, WAIT

CPU = SIM.rsplit('/', 1)[0] + '/cpu/hkpcpu'
SECTOR = CPU + 'agentsectorjob.cpp'
CALLBACK = CPU + 'firejacobiansetupcallbackjob.cpp'
MOTION = CPU + 'integratemotionjob.cpp'
POST = CPU + 'postcollidejob.cpp'

# PC entry, source name, context and input views, critical offsets.
HANDLERS = {
    SECTOR: [
        ('d93380', 'hkCpuAgentSectorJob', 'Globals*', 'Job',
         'offsetof(Globals, input) == 0x90 && offsetof(Globals, physics) == 0x110 && '
         'offsetof(Job, batch) == 0x20 && offsetof(Job, time) == 0x30 && offsetof(Job, sector) == 0x40'),
    ],
    CALLBACK: [
        ('d94c40', 'hkpSingleThreadedJobsOnIsland_cpuFireJacobianSetupCallbackJob',
         'S_00d94c40_Context*', 'S_00d94c40_Job',
         'offsetof(S_00d94c40_Job, m_taskData) == 0x18 && sizeof(S_00d94c40_Input) == 0x80 && '
         'offsetof(S_00d94c40_Context, m_pRayCastInput) == 0x10 && '
         'offsetof(S_00d94c40_TaskData, m_numCallbacks) == 0x74'),
    ],
    MOTION: [
        ('d943d0', 'hkCpuIntegrateMotionJob', 'S_00d943d0_Ctx*', 'S_00d943d0_Item',
         'offsetof(S_00d943d0_Item, m_block) == 0x18 && offsetof(S_00d943d0_Item, m_idx) == 0x36 && '
         'offsetof(S_00d943d0_Item, m_result) == 0x38 && offsetof(S_00d943d0_Item, m_flag) == 0x3c'),
    ],
    POST: [
        ('d931a0', 'hkCpuPostCollideJob', 'Worker**', 'Caller',
         'offsetof(Caller, m_14) == 0x14 && offsetof(Caller, m_20) == 0x20'),
    ],
    SPLIT: [
        ('d94df0', 'hkCpuBuildAccumulatorsJob', 'char*', 'D94Body',
         'offsetof(D94Body, p20) == 0x20 && offsetof(D94Body, us26) == 0x26'),
        ('d94a80', 'hkCpuBuildJacobiansJob', 'Arg0*', 'Arg2',
         'offsetof(S00d94a80_A2, unk20) == 0x20 && offsetof(S00d94a80_A2, unk28) == 0x28 && '
         'sizeof(S00d94a80_Rec) == 0x1c && offsetof(S00d94a80_Local, unk94) == 0x94'),
        ('d944d0', 'hkCpuSolveApplyGravityJob', 'S00d944d0_Obj*', 'S00d944d0_Arg2',
         'offsetof(S00d944d0_Arg2, m_24) == 0x24'),
        ('d94570', 'hkCpuSolveConstraintBatchJob', 'Fnv94570_Obj**', 'Fnv94570_Ctx',
         'offsetof(Fnv94570_Ctx, unk2C) == 0x2c'),
        ('d94670', 'hkCpuSolveIntegrateVelocitiesJob', 'Arg0*', 'Arg2',
         'offsetof(Arg2, unk2c) == 0x2c && sizeof(Arg2::unk2c) == 1'),
        ('d94730', 'hkCpuSolveExportResultsJob', 'Arg0*', 'SolverObject',
         'offsetof(SolverObject, target) == 0x20'),
        ('d94340', 'hkCpuSplitSimulationIslandJob', None, 'Arg_00d94340',
         'offsetof(Arg_00d94340, m_iA) == 0x14 && offsetof(Arg_00d94340, m_pcB) == 0x18'),
    ],
}

def port_dynamics(s, path):
    if path not in HANDLERS and path not in (WAIT, SIM + '.cpp'):
        return s

    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck dynamics job {old}')
        s = s.replace(old, new)

    if path == WAIT:
        for entries in HANDLERS.values():
            for addr, name, *_ in entries:
                change(f'int __cdecl {name}(int, void*, D01E50Node*);\n', '')
                target = f'fnv_00{addr}::{name}' if addr in ('d94570', 'd94340') else name
                change(f'return {name}(node->payload, pContext, node);',
                       f'return {target}(reinterpret_cast<void*>(node->payload), pContext, node);')
    elif path == SIM + '.cpp':
        # D02BC1 and D03211 use local 48-byte inputs. With no queue,
        # D931A0 never passes either of them to the full-slot writer.
        change('void __cdecl hkCpuPostCollideJob(HkCollector* tl, int jobQueue, HkInput2* nextJobOut);',
               'static_assert(offsetof(HkCollector, world) == 0 && sizeof(HkInput2) == 0x30 && '
               'offsetof(HkInput2, unk14) == 0x14 && offsetof(HkInput2, unk20) == 0x20);')
        change('void __cdecl hkCpuPostCollideJob(ProcessingContext*, JobQueue*, ResultJob*);',
               'static_assert(offsetof(ProcessingContext, owner) == 0 && sizeof(ResultJob) == 0x30 && '
               'offsetof(ResultJob, group) == 0x14 && offsetof(ResultJob, results) == 0x20);')
        for ctx, job in [('collector', 'input2'), ('context', 'job')]:
            change(f'hkCpuPostCollideJob(&{ctx}, 0, &{job});',
                   f'::hkCpuPostCollideJob(&{ctx}, nullptr, &{job});')
    else:
        for addr, name, context, view, checks in HANDLERS[path]:
            a = s.index('// @fnv 0x00' + addr)
            b = s.index('{', a)
            start = s.rindex('\n', a, s.index(name + '(', a)) + 1
            end = s.index('\n}', b)
            body = s[b+1:end]
            local = 'nextJobOut' if addr in ('d93380', 'd931a0', 'd94df0') else 'jobInOut'
            if ('// @fnv' in s[a+1:end] or name not in s[start:b] or
                    local not in s[start:b] or view not in s[start:b] or
                    (context and context.rstrip('*') not in s[start:b])):
                raise ValueError(f'recheck signature: {addr}')
            head = (f'int __cdecl {name}(void* thread, void* rawQueue, void* rawJob)\n{{'
                    f'\n    static_assert({checks});'
                    '\n    auto* jobQueue = static_cast<FnvJobQueueStorage*>(rawQueue);'
                    f'\n    auto* {local} = static_cast<{view}*>(rawJob);')
            if context:
                head += f'\n    auto tl = static_cast<{context}>(thread);'
            call = 'jobQueue->finishJobAndGetNextJob(rawJob, rawJob, 0);'
            # D937EE saves EAX across scratch cleanup. D932F1 is optional.
            prefix = 'int result = ' if path == SECTOR else 'return '
            body, count = re.subn(r'(?m)^([ \t]*)[^\n;]*->ProcessCallback\([^\n;]*, 0\);$',
                                  r'\1' + prefix + call, body)
            if count != 1 or (path == POST and 'return 2;' not in body):
                raise ValueError(f'recheck completion: {addr}')
            s = s[:start] + head + body + s[end:]
    return '#include "fnv_win32_hk_dynamics.h"\n' + s
