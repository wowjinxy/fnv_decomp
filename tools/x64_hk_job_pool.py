"""Bind the Win32 CPU pool to its actual per-worker and shared records."""
import re
from x64_hk_job_wait import CPU

START = CPU[:-4] + '_gs_nogs_variant.cpp'


def port_job_pool(s, path):
    if path == START:
        if re.findall(r'// @fnv 0x(\w+)', s) != ['00d87940']:
            raise ValueError('recheck CPU thread startup unit')
        s = s[s.index('extern "C" __declspec(dllimport) void* __stdcall CreateThread'):]
        s = s[:s.index('struct Thr_00d87940')] + s[s.index('// @fnv 0x00d87940'):]
        a = s.index('int Thr_00d87940::')
        b = s.index('    THREADNAME_INFO info;', a)
        return '#include "fnv_win32_hk_worker.h"\n' + s[:a] + '''int FnvHkThread::start(Entry func, void* arg, const char* name, unsigned long stackSize)
{
    unsigned long id;
    handle.m_hHandle = CreateThread(nullptr, stackSize, func, arg, 0, &id);
    if (!handle.m_hHandle)
        return 1;
    idLow = id;
    idHigh = 0;
''' + s[b:].replace('info.dwThreadID = arg;', 'info.dwThreadID = id;')
    if path != CPU:
        return s

    # D2D380 and D2CFB0 stay in this unit. The other twelve entries share
    # the pool declaration instead of one incompatible this type per method.
    if re.findall(r'// @fnv 0x00d2(\w+)', s) != [
            'd380', 'ced0', 'd330', 'ce30', 'ce90', 'ce40', 'd3b0', 'cde0',
            'cf00', 'd110', 'cfb0', 'd2c0', 'd240', 'ce50'] or s.count('// @fnv ') != 14:
        raise ValueError('recheck CPU pool methods')
    header = s[:s.index('// Local until include/hkCpuJobThreadPoolCinfo.h')]
    config = s[s.index('// @fnv 0x00d2d380'):s.index('// pdb: class hkThread,')]
    worker = s[s.index('// @fnv 0x00d2cfb0'):s.index('void __cdecl ResizeAudioStream')]
    for old, new, n in (
            ('hkCpuThreadDataD2', 'FnvPoolWorker', 2), ('SharedJobQueueData', 'FnvPoolShared', 1),
            ('threadData.m_threadPool', 'threadData.shared', 1),
            ('threadData.m_threadNumber', 'reinterpret_cast<void*>(threadData.number)', 1),
            ('m_iOffset1C', 'processor', 1), ('m_iThreadPriority', 'monitorBytes', 2),
            ('m_pOffset28', 'begin', 1), ('m_pOffset2C', 'end', 3),
            ('m_pCompletionSemaphore', 'wake', 2), ('m_ucState', 'stop', 1),
            ('m_bOffset21', 'reset', 2),
            ('reinterpret_cast<FnvJobQueueStorage*>(threadPool->m_kQueues)', 'threadPool->queue', 1),
            ('m_kWorkerSemaphore.FUN_00d04390', 'completion.release', 2)):
        if worker.count(old) != n:
            raise ValueError(f'recheck worker: {old}')
        worker = worker.replace(old, new)
    return (header + '#include "fnv_win32_hk_cpu_pool.h"\n' + config + worker
            + '#include "fnv_win32_hk_cpu_pool.inl"\n#include "fnv_win32_hk_job_thread.inl"\n')
