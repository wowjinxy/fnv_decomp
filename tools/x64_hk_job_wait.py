"""PC job queue semaphore and waiter calls. Used only by the Win32 generator."""
import re

QUEUE = 'src/havok/common/base/thread/jobqueue/hkjobqueue.cpp'
FIND = QUEUE.replace('.cpp', '_rtm_variant.cpp')
RULES = QUEUE.replace('.cpp', '_ehsc_noehsc_variant.cpp')
SEMAPHORE = 'src/havok/common/base/thread/semaphore/win32/hkwin32semaphore.cpp'
CPU = 'src/havok/common/base/thread/job/threadpool/cpu/hkcpujobthreadpool.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
WAIT = 'src/staging/blk_00d00000_o2.cpp'
QUERY = 'src/staging/blk_00de0000_o2.cpp'


def port_job_wait(s, path):
    if path not in (QUEUE, FIND, RULES, SEMAPHORE, CPU, WORLD, WAIT, QUERY):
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
        region('struct FUN_00d04350_cls\n', '// @fnv 0x00d04350', [])
        change('FUN_00d04350_cls* FUN_00d04350_cls::hkSemaphore_ctor', 'FUN_00d04370_cls* FUN_00d04370_cls::hkSemaphore_ctor')
        change('handle = CreateSemaphoreA(0, initialCount, maxCount, 0);', 'm_hHandle = CreateSemaphoreA(0, initialCount, maxCount, 0);')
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
            change('int __cdecl hkDefaultPopJobFunc()', 'int __cdecl hkDefaultPopJobFunc(void*, void*, void*, void*)')
            s = '#include "fnv_win32_hk_job_storage.h"\n' + s
            region('struct ArrayAllocator\n', '// @fnv 0x00d05dd0', ['0x00d05b50'],
                   '#include "fnv_win32_hk_job_assign.inl"')
    elif path == QUERY:
        change('void __cdecl hkSemaphoreBusyWait_release(void* object, int value);', '')
        for member in ('member10', 'm_p10'):
            change(f'void* {member};', f'FUN_00d04370_cls* {member};')
    elif path == QUEUE:
        change('    void FinishInit() throw();\n', '')
        change('    FinishInit();', '    reinterpret_cast<FnvJobQueueStorage*>(this)->updateJobQueryRules();')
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
        # Use one ring implementation and one dynamic table for both queue units.
        for tag, addresses, body in (
            ('S_00d056a0_Elem', [], '#include "fnv_win32_hk_job_ring.h"'),
            ('hkQueue128', ['0x00d057f0', '0x00d057a0'], ''),
            ('PoolTable', [], ''),
        ):
            start = 'struct ' + tag + '\n{'
            a = s.index(start)
            b = s.index('\n};', a) + 3
            if re.findall(r'// @fnv (\w+)', s[a:b]) != addresses:
                raise ValueError(f'{path}: recheck {tag}')
            s = s[:a] + body + s[b:]
        change('typedef int(__cdecl* DispatchHandler)(void*, void*, void*);', '')
        change('int __cdecl defaultPopDispatchFunc(void* context, void* argument, void* item)',
               'int __cdecl defaultPopDispatchFunc(void* context, void* argument, void* item, void* output)')
        change('''    index *= 16;
    return (*(DispatchHandler*)((char*)context + 0xf8 + index))(context, argument, item);''',
               '    return static_cast<FnvJobQueueStorage*>(context)->handlers[index].pop(context, argument, item, output);')
        for data, output, args, dest in (
            ('Registry', 'int jobOut', 'index, phase.registry, waitStatus, jobOut',
             'index, reinterpret_cast<PoolTable*>(phase.registry), waitStatus, reinterpret_cast<void*>(jobOut)'),
            ('S_00d05020_DynamicData', 'S_00d05020_Job& jobOut', 'queueIndex, data, waitStatus, jobInOut',
             'queueIndex, reinterpret_cast<PoolTable*>(data), waitStatus, &jobInOut'),
        ):
            change(f'    int hkJobQueue_findJobInternal(int queueIndexOfNewJob, {data}* data, int waitStatus, {output});\n', '')
            change(f'hkJobQueue_findJobInternal({args})',
                   f'reinterpret_cast<FnvJobQueueStorage*>(this)->findJobInternal({dest})')
    elif path == RULES:
        if re.findall(r'// @fnv (\w+)', s) != ['0x00d04590']:
            raise ValueError(f'{path}: recheck rule unit')
        return '#include "fnv_win32_hk_job_rules.inl"\n'
    elif path == FIND:
        # RTM variant contains only D05840 and private views of queue types.
        if re.findall(r'// @fnv (\w+)', s) != ['0x00d05840']:
            raise ValueError(f'{path}: recheck finder unit')
        return '#include "fnv_win32_hk_job_find.inl"\n'
    return '#include "fnv_win32_hk_semaphore.h"\n' + s
