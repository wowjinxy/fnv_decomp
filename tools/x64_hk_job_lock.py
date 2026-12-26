"""Havok queue critical section ownership, Win32 only."""
import re
from x64_hk_job_wait import QUEUE, FIND, WAIT

KD_BUILD = 'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpukdtreebuildjob.cpp'
INTEGRATE = 'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpuintegratejob.cpp'
SIMULATION = 'src/havok/physics/dynamics/world/simulation/multithreaded/hkpmultithreadedsimulation.cpp'


def port_job_lock(s, path):
    if path not in (QUEUE, FIND, WAIT, KD_BUILD, INTEGRATE, SIMULATION):
        return s

    def change(old, new, count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck queue use {old}')
        s = s.replace(old, new)

    def remove(first, last, *addresses):
        nonlocal s
        a = s.index(first)
        b = s.index(last, a)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != list(addresses):
            raise ValueError(f'{path}: recheck {first}')
        s = s[:a] + s[b:]

    owner = 'reinterpret_cast<FnvJobQueueStorage*>(this)->'
    if path == QUEUE:
        remove('struct FUN_00d04450_cls\n', 'struct SpawnedEntry\n', '0x00d04450')
        remove('struct __declspec(align(16)) D049D0LockInfo', 'struct __declspec(align(16)) D04B90Object', '0x00d049d0')
        remove('extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);',
               'static_assert(offsetof(Registry, buckets)', '0x00d04400', '0x00d04420')
        s, n = re.subn(r'^    [\w*]+ hkJobQueue_(?:un)?lockQueue\([^;\n]*\);\n', '', s, flags=re.M)
        if n != 7:
            raise ValueError(f'recheck queue lock declarations: {n}')
        change('    PoolSet* GetNode(RequestContext* dynamicDataStorage);\n', '')
        change('    void Release(PoolSet* dynamicDataStorage);\n', '')
        # D04E80/D05020 pass lock ownership to the finder. Do not add
        # an RAII release across its unlock-before-wait boundary.
        for call, arg, view, count in (
            ('hkJobQueue_lockQueue(&context)', '&context', 'Registry', 2),
            ('this->hkJobQueue_lockQueue(&requestContext)', '&requestContext', 'Registry', 1),
            ('hkJobQueue_lockQueue((char*)&dynamicDataStorage)', '&dynamicDataStorage', 'S_00d05020_DynamicData', 1),
            ('hkJobQueue_lockQueue(&scratch)', '&scratch', 'Buffer', 1),
            ('GetNode(&ctx)', '&ctx', 'PoolSet', 1),
        ):
            change(call, f'reinterpret_cast<{view}*>({owner}lockQueue({arg}))', count)
        for call, arg in (('hkJobQueue_unlockQueue(data)', 'data'), ('this->hkJobQueue_unlockQueue(reg)', 'reg'),
                          ('hkJobQueue_unlockQueue(work)', 'work'), ('Release(pPoolNode)', 'pPoolNode')):
            change(call, owner + f'unlockQueue({arg})')
        change('hkQueue128 buckets[1];', 'hkQueue128 buckets[16];')
        change('short m_sQueueCounts[8];\n    int unk10;\n    int unk14;', 'short m_sQueueCounts[12];')
        change('hkQueue128 m_kQueues[8];', 'hkQueue128 m_kQueues[16];')
        change('output = (int)jobQueue->hkJobQueue_lockQueue(&result);',
               'auto* queue = reinterpret_cast<FnvJobQueueStorage*>(jobQueue);\n        auto* locked = queue->lockQueue(&result);')
        change('hkJobQueue_addJobQueueLocked(output,', 'hkJobQueue_addJobQueueLocked(reinterpret_cast<int>(locked),')
        change('jobQueue->hkJobQueue_unlockQueue(output);', 'queue->unlockQueue(locked);')
        s += '#include "fnv_win32_hk_job_lock.inl"\n'
    elif path == FIND:
        change('    void hkJobQueue_unlockQueue(Refs* dynamicDataStorage);\n', '')
        change('hkJobQueue_unlockQueue(data);', owner + 'unlockQueue(data);', 5)
    elif path == WAIT:
        remove('struct FnvCpu_FUN_00d04440_CpuScalar\n', '// 0x00d05de0', '0x00d04440')
    elif path == SIMULATION:
        change('    int hkJobQueue_getMasterThreadFinishingFlags();\n    void SetSimulationEnabled(int);\n    void SetValue(int);', '')
        receiver = 'reinterpret_cast<FnvJobQueueStorage*>(jobQueue)->'
        change('jobQueue->hkJobQueue_getMasterThreadFinishingFlags()', receiver + 'finishingFlags()')
        change('jobQueue->SetSimulationEnabled(', receiver + 'setWaitPolicy(', 2)
        change('jobQueue->SetValue(', receiver + 'setFinishingFlags(', 2)
    elif path == KD_BUILD:
        change('    int hkJobQueue_lockQueue(void* dynamicDataStorage);\n', '')
        change('    void hkJobQueue_unlockQueue(int dynamicDataStorage);\n', '')
        change('int h = jobQueue->hkJobQueue_lockQueue(&buf);',
               'auto* queue = reinterpret_cast<FnvJobQueueStorage*>(jobQueue.object);\n        auto* h = queue->lockQueue(&buf);')
        change('jobQueue->hkJobQueue_addJobQueueLocked(h, ', 'jobQueue->hkJobQueue_addJobQueueLocked(reinterpret_cast<int>(h), ', 4)
        change('jobQueue->hkJobQueue_unlockQueue(h);', 'queue->unlockQueue(h);')
    elif path == INTEGRATE:
        change('    void* __thiscall hkJobQueue_lockQueue(void* dynamicDataStorage);\n', '')
        change('    void __thiscall hkJobQueue_unlockQueue(void* dynamicDataStorage);\n', '')
        change('void* token = jobQueue.hkJobQueue_lockQueue(&tempStorage);',
               'auto* queue = reinterpret_cast<FnvJobQueueStorage*>(&jobQueue);\n            auto* token = queue->lockQueue(&tempStorage);')
        change('jobQueue.hkJobQueue_unlockQueue(token);', 'queue->unlockQueue(token);')
    return '#include "fnv_win32_hk_job_storage.h"\n' + s
