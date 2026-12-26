"""Connect Win32 Havok job producers to the PC queue's two insertion paths."""
import re

from x64_hk_job_wait import QUEUE, WAIT, WORLD

WORLD_DIR = 'src/havok/physics/dynamics/world/'
KD = 'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpukdtreebuildjob.cpp'
INTEGRATE = WORLD_DIR + 'simulation/multithreaded/cpu/hkpcpuintegratejob.cpp'
BROAD = INTEGRATE.replace('integratejob', 'broadphasejob')
SPLIT = 'src/staging/blk_00d80000_o2.cpp'
SIM = WORLD_DIR + 'simulation/multithreaded/hkpmultithreadedsimulation'
VEHICLES = 'src/havok/physics/vehicle/manager/'
SIZED = {
    SIM + '.cpp': [
        ('((JobQueue*)active)->AddObjectCopy(job, 1);', 'active', '*job', 0x50, 'flag', 0x40),
        ('dispatcher->AddObjectCopy(&in, 1);', 'dispatcher', 'in', 0x50, 'unk40', 0x40),
    ],
    SIM + '_rtm_variant.cpp': [
        ('jobQueue->AddObjectCopy(&msg, 1);', 'jobQueue', 'msg', 0x30, 'd20', 0x20),
    ],
    VEHICLES + 'linearcastbatchingmanager/hkpvehiclelinearcastbatchingmanager_ctx_variant.cpp': [
        ('jobQueue->AddObjectCopy(&job, 1);', 'jobQueue', 'job', 0x40, 'commandArray', 0x34),
    ],
    VEHICLES + 'raycastbatchingmanager/hkpvehicleraycastbatchingmanager.cpp': [
        ('jobQueue->EnqueueJob(job, 1);', 'jobQueue', 'job', 0x30, 'm_pCommands', 0x24),
    ],
    'src/staging/blk_00e20000_od_o2_nood_variant.cpp': [
        ('jobQueue->AddObjectCopy(&job, 1);', 'jobQueue', 'job', 0x70, 'm_p5C', 0x5c),
    ],
}
TREES = {
    WORLD_DIR + 'util/aabbtree/hkpaabbtreeworldmanager.cpp': ('task', '0'),
    WORLD_DIR + 'util/kdtree/hkpkdtreeworldmanager.cpp': ('info', ' 0'),
}


def port_job_insert(s, path):
    if path not in (QUEUE, WAIT, KD, INTEGRATE, BROAD, SPLIT, WORLD) and path not in TREES and path not in SIZED:
        return s

    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck job insertion {old}')
        s = s.replace(old, new)

    def remove(start, end, address, new='', inclusive=False):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a) + (len(end) if inclusive else 0)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != ['0x00' + address]:
            raise ValueError(f'{path}: recheck job insertion range {address}')
        s = s[:a] + new + s[b:]

    if path == QUEUE:
        remove('// @fnv 0x00d04a80', 'struct Item\n', 'd04a80')
        change('    void hkJobQueue_setQueueCapacityForJobType(int, int);\n', '')
        remove('struct S_00d05020_JobQueue\n', 'namespace fnv_00df8570 {', 'd05020')
        remove('static const char kTraceFinishJob[]', '#include "fnv_win32_hk_job_dispatch.inl"', 'd04d80')
    elif path == SIM + '_rtm_variant.cpp':
        for job_type in (0, 1):
            change(f'jobQueue->hkJobQueue_setQueueCapacityForJobType({job_type}, count);',
                   f'reinterpret_cast<FnvJobQueueStorage*>(jobQueue)->setQueueCapacityForJobType({job_type}, count);')
    elif path == WAIT:
        for name, target in [('integrateJob', 'fnv_00d95cf0::integrateJob'),
                             ('hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob',
                              'hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob')]:
            change(f'int __cdecl {name}(int, void*, D01E50Node*);', '')
            change(f'return {name}(node->payload, pContext, node);',
                   f'return {target}(reinterpret_cast<void*>(node->payload), pContext, node);')
    elif path == BROAD:
        change('void* __cdecl hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob('
               'S93ba0_Owner* tl, S93ba0_Output* jobQueue, S93ba0_Job* nextJobOut) throw()',
               'int __cdecl hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob('
               'void* thread, void* rawQueue, void* rawJob) noexcept')
        change('S93ba0_Job* job = nextJobOut;',
               'auto* job = static_cast<S93ba0_Job*>(rawJob);')
        pos = s.index('{', s.index('int __cdecl hkpSingleThreadedJobsOnIsland_cpuBroadPhaseJob('))
        s = (s[:pos+1] + '\n    auto* tl = static_cast<S93ba0_Owner*>(thread);'
             '\n    auto* jobQueue = static_cast<FnvJobQueueStorage*>(rawQueue);'
             '\n    static_assert(offsetof(S93ba0_Job, info) == 0x30);' + s[pos+1:])
        change('return jobQueue->hkJobQueue_finishAddAndGetNextJob(0, 1, job, 0);',
               'return jobQueue->finishAddAndGetNextJob(0, 1, rawJob, 0);')
        change('return jobQueue->ProcessCallback(job, job, 0);',
               'return jobQueue->finishJobAndGetNextJob(rawJob, rawJob, 0);')
    elif path == INTEGRATE:
        change('int __cdecl integrateJob(TaskOwner& tl, Queue& jobQueue, JobQueueEntry& nextJobOut)\n{',
               'int __cdecl integrateJob(void* thread, void* rawQueue, void* rawJob)\n{'
               '\n    auto& tl = *static_cast<TaskOwner*>(thread);'
               '\n    auto& jobQueue = *static_cast<FnvJobQueueStorage*>(rawQueue);'
               '\n    auto& nextJobOut = *static_cast<JobQueueEntry*>(rawJob);')
        change('jobQueue.hkJobQueue_finishJob(&stopJob, 0);', 'jobQueue.finishJob(&stopJob, 0);')
        # D96198 returns the status, D9635C deliberately returns zero.
        for prefix in ('return ', 'int status = '):
            change(prefix + 'jobQueue.hkJobQueue_finishAddAndGetNextJob(0, 0, nextJobOut, 0);',
                   ('return ' if prefix == 'return ' else '') + 'jobQueue.finishAddAndGetNextJob(0, 0, rawJob, 0);')

    # Three distinct PC entry points, all bare returns; use their existing
    # providers. E5CEE0 is not the operation that actually casts the rays.
    pre_submit = {
        WORLD: ('job.nullsub_9();', 'nullsub_9'),
        VEHICLES + 'linearcastbatchingmanager/hkpvehiclelinearcastbatchingmanager_ctx_variant.cpp':
            ('((FUN_00d05db0_class*)&job)->nullsub_8();', 'nullsub_8'),
        VEHICLES + 'raycastbatchingmanager/hkpvehicleraycastbatchingmanager.cpp':
            ('job.ExecuteRayCastJob();', 'hkpShapeRayCastJob_setRunsOnSpuOrPpu'),
    }
    if path in pre_submit:
        call, target = pre_submit[path]
        change(call, f'::{target}();')
        s = f'void __cdecl {target}();\n' + s

    if path == WORLD:
        call = 'jobQueue->AddObjectCopy(subJob, 1);'
        if s.count(call) != 3:
            raise ValueError('recheck world query job submissions')
        for address, size, offset in [('c92110', 0x50, 0x24), ('c92290', 0x40, 0x34), ('c92540', 0x40, 0x24)]:
            a = s.index('// @fnv 0x00' + address)
            b = s.index(call, a)
            if '// @fnv' in s[a+1:b]:
                raise ValueError(f'recheck world query {address}')
            s = (s[:b] + f'static_assert(sizeof(subJob) == {size} && '
                 f'offsetof(decltype(subJob), m_pCommands) == {offset});\n        '
                 'reinterpret_cast<FnvJobQueueStorage*>(jobQueue)->addJobCopy(&subJob, 1);' + s[b+len(call):])
    elif path in SIZED:
        for old, queue, job, size, field, offset in SIZED[path]:
            t = 'BuildJob' if job == '*job' else f'decltype({job})'
            src = 'job' if job == '*job' else '&' + job
            new = (f'static_assert(sizeof({t}) == {size} && offsetof({t}, {field}) == {offset}); '
                   f'reinterpret_cast<FnvJobQueueStorage*>({queue})->addJobCopy({src}, 1);')
            if field == 'm_p5C' and s.count(old) == 2:
                s = s.replace(old, new)
            else:
                change(old, new)
    elif path == QUEUE:
        remove('struct Mgr\n', '// @fnv 0x00d056a0', 'd04b00',
               '#include "fnv_win32_hk_job_insert.inl"\n')
        remove('struct __declspec(align(16)) D04B90Object', 'void __cdecl GetProcessorCount', 'd04b90')
        remove('namespace fnv_00d04b50 {', '}  // namespace fnv_00d04b50', 'd04b50', inclusive=True)
        change('jobQueue->hkJobQueue_addJobQueueLocked(reinterpret_cast<int>(locked), &records[i], 0);',
               'queue->addJobLocked(locked, fnvJobWindow(records, i), 0);')
        change('S00df8570_Rec records[4];',
               'S00df8570_Rec records[4];\n        static_assert(sizeof(records[0]) == 0x70);')
        return s
    if path == KD:
        change('OutElem out[4];', 'OutElem out[4];\n    static_assert(sizeof(OutElem) == 0x60 && '
               'offsetof(OutElem, m_40vec) == 0x40);')
        for i in range(4):
            change(f'jobQueue->hkJobQueue_addJobQueueLocked(reinterpret_cast<int>(h), &out[{i}], result);',
                   f'queue->addJobLocked(h, fnvJobWindow(out, {i}), result);')
        change('void __cdecl hkCpuSolveConstraintsJob(S00d947e0_Obj** tl, S00d947e0_Queue* jobQueue, '
               'S00d947e0_Data* jobInOut)\n{',
               'int __cdecl hkCpuSolveConstraintsJob(void* thread, void* rawQueue, void* rawJob)\n{'
               '\n    auto** tl = static_cast<S00d947e0_Obj**>(thread);'
               '\n    auto* jobQueue = static_cast<FnvJobQueueStorage*>(rawQueue);'
               '\n    auto* jobInOut = static_cast<S00d947e0_Data*>(rawJob);'
               '\n    static_assert(sizeof(S00d947e0_Cmd) == 128);')
        change('jobQueue->hkJobQueue_addJob(S00d947e0_Cmd(*jobInOut, info), 0);',
               'jobQueue->addJob(fnvJobSlot(S00d947e0_Cmd(*jobInOut, info)), 0);')
        change('jobQueue->ProcessCallback(jobInOut, jobInOut, 0);',
               'return jobQueue->finishJobAndGetNextJob(rawJob, rawJob, 0);')
    elif path == WAIT:
        change('int __cdecl hkCpuSolveConstraintsJob(int, void*, D01E50Node*);', '')
        change('return hkCpuSolveConstraintsJob(node->payload, pContext, node);',
               'return hkCpuSolveConstraintsJob(reinterpret_cast<void*>(node->payload), pContext, node);')
    elif path == INTEGRATE:
        for priority in (0, 1):
            change(f'jobQueue.hkJobQueue_addJob(nextJobOut, {priority});',
                   f'reinterpret_cast<FnvJobQueueStorage*>(&jobQueue)->addJob(fnvJobSlot(nextJobOut), {priority});')
        # D96181: the slot has been reconstructed and motion.header updated.
        change('SplitPacket splitJob(currentJob, 0x20, 5);',
               'static_assert(sizeof(SplitPacket) == 0x20 && offsetof(SplitPacket, header) == 0x18);'
               '\n                SplitPacket splitJob(motion, 0x20, 5);')
        change('jobQueue.hkJobQueue_addJobQueueLocked(token, splitJob, 0);',
               'queue->addJobLocked(token, fnvJobSlot(splitJob), 0);')
    elif path == SPLIT:
        for job in ('local', 'temp'):
            change(f'queue->hkJobQueue_addJobQueueLocked(data, &{job}, 0);',
                   f'static_assert(sizeof({job}) == 0x20); '
                   'reinterpret_cast<FnvJobQueueStorage*>(queue)->addJobLocked('
                   f'reinterpret_cast<PoolTable*>(data), fnvJobSlot({job}), 0);')
    elif path in TREES:
        job, arg = TREES[path]
        change(f'jobQueue->hkJobQueue_addJob(&{job},{arg});',
               f'static_assert(sizeof({job}) == 0x60); '
               f'reinterpret_cast<FnvJobQueueStorage*>(jobQueue)->addJob(fnvJobSlot({job}), 0);')
    return '#include "fnv_win32_hk_job_insert.h"\n' + s
