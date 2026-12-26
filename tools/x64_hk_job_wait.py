"""PC job queue semaphore and waiter calls. Used only by the Win32 generator."""
import re

QUEUE = 'src/havok/common/base/thread/jobqueue/hkjobqueue.cpp'
FIND = QUEUE.replace('.cpp', '_rtm_variant.cpp')
SEMAPHORE = 'src/havok/common/base/thread/semaphore/win32/hkwin32semaphore.cpp'
CPU = 'src/havok/common/base/thread/job/threadpool/cpu/hkcpujobthreadpool.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
WAIT = 'src/staging/blk_00d00000_o2.cpp'
QUERY = 'src/staging/blk_00de0000_o2.cpp'


def port_job_wait(s, path):
    if path not in (QUEUE, FIND, SEMAPHORE, CPU, WORLD, WAIT, QUERY):
        return s

    def change(old, new, count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck job wait {old}')
        s = s.replace(old, new)

    def region(start, end, addresses, body=''):
        nonlocal s
        a = s.index(start)
        b = s.index(end, a)
        if re.findall(r'// @fnv (\w+)', s[a:b]) != addresses:
            raise ValueError(f'{path}: recheck {start}')
        s = s[:a] + body + '\n' + s[b:]

    if path == SEMAPHORE:
        change('int __fastcall hkSemaphore_acquire(void* h, int)', 'int __fastcall hkSemaphore_acquire(void* h)')
        region('struct FUN_00d04390\n', 'struct FUN_00d97970_cls\n', ['0x00d04390'], '''// @fnv 0x00d04390
int FUN_00d04370_cls::release(int count)
{
    return ReleaseSemaphore(m_hHandle, count, nullptr);
}
''')
    elif path in (CPU, WORLD, WAIT):
        change('int __fastcall hkSemaphore_acquire(void*);', '', {CPU: 2, WORLD: 3, WAIT: 1}[path])
        if path == WAIT:
            s = '#include "fnv_win32_hk_job_storage.h"\n' + s
            region('struct ArrayAllocator\n', '// @fnv 0x00d05dd0', ['0x00d05b50'],
                   '#include "fnv_win32_hk_job_assign.inl"')
    elif path == QUERY:
        change('void __cdecl hkSemaphoreBusyWait_release(void* object, int value);', '')
        for member in ('member10', 'm_p10'):
            change(f'void* {member};', f'FUN_00d04370_cls* {member};')
    elif path == QUEUE:
        region('void __cdecl GetProcessorCount(unsigned int* out);', '// InitHookTable',
               ['0x00d05450'], '''void __cdecl GetProcessorCount(int* out);

// @fnv 0x00d05450
void FnvJobSetup::initialize()
{
    lists = {nullptr, 0, static_cast<int>(0x80000000u)};
    rules = 1;
    int count;
    GetProcessorCount(&count);
    processorCount = count;
    enabled = 1;
}
''')
        region('struct SrcCfg\n', 'struct PoolTable\n', [], '''struct SrcCfg
{
    FnvJobSetup setup;
    int m_i18;
};
static_assert(offsetof(SrcCfg, m_i18) == 0x18);
''')
        region('void hkDefaultPopJobFunc();', 'struct FUN_00d05490 : FnvHkLock', [], '')
        # The implicit SubObj constructor otherwise binds to a particle
        # emitter in 2780. Initialize the setup before the indexed array.
        change('    SubObj m_sub;', '''    struct Setup : FnvJobSetup {
        Setup() noexcept { initialize(); }
    } m_sub;''')
        change('m_sub.UpdateState_00d05b50(pConfig);', 'm_sub.assign(pConfig->setup);')
        change('    D05490Array m_aiIndexedValues;', '''    D05490Array m_aiIndexedValues;
    unsigned char trailing[0x14];''')
        s += '''
static_assert(offsetof(FUN_00d05490, m_sub) == 0x58 && offsetof(FUN_00d05490, m_slots) == 0xf0);
static_assert(offsetof(FUN_00d05490, m_aiIndexedValues) == 0x1a0 && sizeof(FUN_00d05490) == 0x1c0);
'''
        region('void hkSemaphoreBusyWait_release(void*, int);', 'struct S_00d056a0_Elem\n', ['0x00d04990'])
        region('struct CallTarget\n', 'struct FUN_00d04450_cls\n', ['0x00d043c0'], '''// @fnv 0x00d043c0
int __cdecl hkSemaphoreBusyWait_release(FUN_00d04370_cls* semaphore, int count)
{
    return semaphore->release(count);
}
''')
        region('// ReleasePendingCounts -', 'struct SpawnedEntry\n', ['0x00d044f0'])
        region('void __cdecl hkSemaphoreBusyWait_release(int value, int flag);',
               'struct __declspec(align(16)) D049D0LockInfo', ['0x00d048e0'])
        change('((int*)((char*)this + 0x78))[*(signed char*)((char*)this + 0xea)]',
               'reinterpret_cast<FnvJobQueueStorage*>(this)->semaphores[*(signed char*)((char*)this + 0xea)]')
        region('    unsigned char m_b22;\n    unsigned char m_b23;\n    int m_i24;\n    int m_i28;',
               '    hkQueue128 m_entries[16]', [], '    unsigned short waiting[5];')
        for decl, call, index, data in (
            ('Notify(int idx, PoolSet* set)', 'Notify(idx, data)', 'idx', 'data'),
            ('RemoveItemReference(int index, Registry* set)', 'this->RemoveItemReference(queueIdx, reg)', 'queueIdx', 'reg'),
            ('Sync(int index, PoolSet* set)', 'Sync(idx, pPoolNode)', 'idx', 'pPoolNode'),
        ):
            change(f'    void {decl};\n', '')
            change(call, f'reinterpret_cast<FnvJobQueueStorage*>(this)->wakeOne({index}, reinterpret_cast<PoolTable*>({data}))')
        s += '\nstatic_assert(offsetof(PoolTable, waiting) == 0x22);\n#include "fnv_win32_hk_job_wake.inl"\n'
    elif path == FIND:
        s = '#include "fnv_win32_hk_job_storage.h"\n' + s
        for name in ('hkDefaultPopJobFunc', 'hkDefaultFinishJobFunc', 'defaultPopDispatchFunc',
                     'Runtime_UpdateState_00d04570'):
            change(f'void {name}();\n', '')
        change('void __cdecl GetProcessorCount(unsigned int* out);', '')
        s, n = re.subn(r'^(?:void|int) (?:__cdecl )?hkSemaphoreBusyWait_release\([^;\n]+\);\n', '', s, flags=re.M)
        if n != 6:
            raise ValueError('recheck RTM semaphore declarations')
        change('void __cdecl hkSemaphore_acquire_ForwardCall_00d043b0(int value);', '')
        change('int* m_iSlotIds[5];', 'FUN_00d04370_cls* m_iSlotIds[5];')
        change('(int)m_iSlotIds[', 'm_iSlotIds[', 2)
        change('    void RemoveItemReference(int index, Refs* refs);', '')
        change('    void ReleasePendingCounts(Refs* refs);', '')
        owner = 'reinterpret_cast<FnvJobQueueStorage*>(this)->'
        change('RemoveItemReference(cur, refs)', owner + 'wakeOne(cur, reinterpret_cast<PoolTable*>(refs))')
        change('RemoveItemReference(queueIndexOfNewJob,data)', owner + 'wakeOne(queueIndexOfNewJob, reinterpret_cast<PoolTable*>(data))')
        change('ReleasePendingCounts(data)', owner + 'wakeAll(reinterpret_cast<PoolTable*>(data))', 2)
        change('Bucket20 buckets[1];', 'Bucket20 buckets[16];')
        s += '''
static_assert(offsetof(Host, m_iSlotIds) == 0x78 && offsetof(Host, bEA) == 0xea);
static_assert(offsetof(Refs, pending) == 0x22 && offsetof(Refs, buckets) == 0x2c);
static_assert(sizeof(Bucket20) == 20 && offsetof(Bucket20, m_uiItemCount) == 16);
'''
    return '#include "fnv_win32_hk_semaphore.h"\n' + s
