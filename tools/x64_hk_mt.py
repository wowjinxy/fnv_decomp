"""Win32 pool/queue creation and registration. Original matching units stay intact."""
import re

from x64_hk_job_wait import QUEUE, WAIT
from x64_hk_job_handles import THREAD
from x64_hk_runtime_storage import MT_SYSTEM


def port_mt_system(s, path):
    def region(start, end, addresses, body=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != addresses:
            raise ValueError(f'recheck {path}: {start}')
        s = s[:a] + body + '\n' + s[b:]

    if path == QUEUE:
        region('struct FUNObj\n', '#include "fnv_win32_hk_job_ring.h"', ['0x00d044c0'])
        region('// InitHookTable', '// Reads a byte index from item, scales it by 16',
               ['0x00d2cca0', '0x00d04a20', '0x00d05490'],
               '#include "fnv_win32_hk_job_create.inl"\n#include "fnv_win32_hk_world_jobs.inl"')
        # Layout checks move with the constructor to FnvJobQueueStorage.
        region('static_assert(offsetof(FUN_00d05490, m_sub)', 'static_assert(offsetof(PoolTable, waiting)', [])
    elif path == MT_SYSTEM:
        region('namespace fnv_00cbf2f0 {', '}  // namespace fnv_00cbf2f0', ['0x00cbf2f0'],
               '#include "fnv_win32_hk_mt.inl"')
        region('namespace fnv_00cbf540 {', '}  // namespace fnv_00cbf540', ['0x00cbf540'])
        for end in ('}  // namespace fnv_00cbf2f0', '}  // namespace fnv_00cbf540'):
            s = s.replace(end, '')
        region('struct FUN_00cbf540_class\n', 'extern int DAT_010c925c;', ['0x00cbf6b0'])
    elif path == WAIT:
        s += '''
#include "fnv_win32_hk_world_jobs.h"
static_assert(offsetof(D01E50Node, payload) == 0x1c);
int __cdecl FnvHkJobs::runDynamics(void* queue, void* job)
{
    return DispatchNodeByKind(queue, static_cast<D01E50Node*>(job));
}
'''
    elif path == THREAD:
        s += '\n#include "fnv_win32_hk_dynamics.inl"\n'
    return s
