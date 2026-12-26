"""Route only PC-verified queue consumers to D051B0, D05190 and D04E80."""
import re

from x64_hk_job_handles import AABB, KD, VEHICLE
from x64_hk_job_lock import INTEGRATE, SIMULATION
from x64_hk_job_wait import CPU, QUEUE, WAIT, WORLD


def port_job_dispatch(s, path):
    if path not in (QUEUE, WAIT, CPU, WORLD, SIMULATION, AABB, KD, VEHICLE, INTEGRATE):
        return s

    def change(old, new, count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck job dispatch {old}')
        s = s.replace(old, new)

    def region(start, end, addresses, body=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != addresses:
            raise ValueError(f'{path}: recheck dispatch region {start}')
        s = s[:a] + body + '\n' + s[b:]

    if path == QUEUE:
        region('struct Obj\n{\n    int Forward3(', '// @fnv 0x00d056a0', ['0x00d05190'])
        region('extern "C" const char str_010ccd90[];', 'struct LunaCallbackItem\n', [])
        region('// When param_2 is nonzero, invokes the owner callback', 'struct TimerEntry\n', ['0x00d04e80'])
        region('struct __declspec(align(16)) DispatchJob\n', 'static_assert(offsetof(Registry, buckets)',
               ['0x00d051b0'], '#include "fnv_win32_hk_job_dispatch.inl"')
    elif path == WAIT:
        change('int hkDefaultFinishJobFunc()', 'int __cdecl hkDefaultFinishJobFunc(void*, void*, const void*, void*)')
        region('struct DispatchContext;\nstruct DispatchNode\n', '// @fnv 0x00d05dc0', ['0x00d04570'],
               '''// @fnv 0x00d04570
int __cdecl Runtime_UpdateState_00d04570(void* owner, void* data, const void* job, void* created)
{
    const auto type = static_cast<const unsigned char*>(job)[1];
    return static_cast<FnvJobQueueStorage*>(owner)->handlers[type].finish(owner, data, job, created);
}
''')
    elif path == INTEGRATE:
        change('    int __thiscall FUN_00d05190(JobQueueEntry& cmd, int waitMode);\n', '')
        change('    int __thiscall ProcessCallback(const PacketBase* oldJob, JobQueueEntry& jobOut, int waitStatus);\n', '')
        change('jobQueue.FUN_00d05190(retryJob, 1)', 'reinterpret_cast<FnvJobQueueStorage*>(&jobQueue)->getNextJob(&retryJob, 1)')
        change('jobQueue.ProcessCallback(&FinalizePacket, nextJobOut, 0)',
               'reinterpret_cast<FnvJobQueueStorage*>(&jobQueue)->finishJobAndGetNextJob(&FinalizePacket, &nextJobOut, 0)')
        change('            JobQueueEntry retryJob;', '            static_assert(sizeof(JobQueueEntry) == 128);\n            alignas(16) JobQueueEntry retryJob;')
    else:
        calls = {
            CPU: [('threadPool->m_kQueues', 'threadPool->m_kQueues')],
            WORLD: [('reinterpret_cast<FUN_00c93ae0_Dtm*>(jobQueue)', 'jobQueue')],
            SIMULATION: [('dispatcher', 'dispatcher'), ('((JobQueue*)active)', 'active')],
            AABB: [('jobQueue', 'jobQueue')], KD: [('jobQueue', 'jobQueue')],
            VEHICLE: [('jobQueue', 'jobQueue')],
        }[path]
        change('void hkJobQueue_processAllJobs();', '', len(calls))
        for receiver, arg in calls:
            change(receiver + '->hkJobQueue_processAllJobs()', f'reinterpret_cast<FnvJobQueueStorage*>({arg})->processAllJobs()')
    return '#include "fnv_win32_hk_job_storage.h"\n' + s
