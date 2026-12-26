"""Win32: typed Havok semaphore users and their worker handle lifecycle."""

AABB = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
KD = 'src/havok/physics/dynamics/world/util/kdtree/hkpkdtreeworldmanager.cpp'
WORKER = 'src/staging/blk_00d20000_o2.cpp'
THREAD = 'src/staging/blk_00d80000_o2.cpp'
CLOSE = 'src/havok/common/base/thread/thread/win32/hkwin32thread.cpp'
VEHICLE = 'src/staging/blk_00e40000_o2.cpp'
RAY = 'src/staging/blk_00e20000_od_o2_nood_variant.cpp'


def port_job_handles(s, path):
    if path not in (AABB, KD, WORKER, THREAD, CLOSE, VEHICLE, RAY):
        return s

    def change(old, new, count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def remove(tag):
        a = s.index(tag)
        b = s.index('};\n', a) + 3
        if '// @fnv' in s[a:b]:
            raise ValueError(f'{path}: unexpected code in {tag}')
        change(s[a:b], '')

    def check_struct(tag, member, offset):
        nonlocal s
        end = s.index('\n};', s.index(tag)) + 3
        name = tag.split()[1]
        s = s[:end] + f'\nstatic_assert(offsetof({name}, {member}) == {offset});' + s[end:]

    handle = '#include "fnv_win32_hk_thread_handle.h"\n'
    if path == THREAD:
        remove('struct FUN_00d87910_cls {')
        change('FUN_00d87910_cls* FUN_00d87910_cls::hkThread_hkThread()', 'FnvHkThreadHandle* FnvHkThreadHandle::hkThread_hkThread()')
        change('FnvHkThreadHandle::hkThread_hkThread()\n{\n    m_00 = 0;', 'FnvHkThreadHandle::hkThread_hkThread()\n{\n    m_hHandle = nullptr;')
        change('void __cdecl hkThread_stopThread();\n', '')
        change('void __cdecl hkThread_stopThread_ForwardCall_00d87a70()', 'void FnvHkThreadHandle::hkThread_stopThread_ForwardCall_00d87a70()')
        return handle + s
    if path == CLOSE:
        remove('class FUN_00d87920_cls\n')
        change('FUN_00d87920_cls::hkThread_stopThread()', 'FnvHkThreadHandle::hkThread_stopThread()')
        return handle + s
    if path == WORKER:
        remove('struct FUN_00d04350_Obj\n')
        remove('struct SubA { void hkThread_hkThread();')
        remove('struct SubB { void hkSemaphore_ctor(')
        remove('struct FUN_00d2cd80_Obj\n')
        remove('struct C_d2cda0 {')
        a = s.index('// @fnv 0x00d2cd80')
        b = s.index('struct FnvCpu_FUN_00d329b0_CpuCallData', a)
        body = s[a:b]
        for old, new in (('FUN_00d2cd80_Obj', 'FnvPoolShared'), ('C_d2cda0', 'FnvPoolWorker'),
                         ('ProcessAndReturnValue_00d2cd80', 'initialize'), ('unk04', 'completion'),
                         ('InitializeFields_00d2cda0', 'initialize'), ('a8.', 'thread.handle.'),
                         ('b24.', 'wake.'), ('m_28', 'begin'), ('m_2c', 'end'), ('m_20', 'stop'),
                         ('m_18', 'number'), ('m_iWordAt00', 'shared')):
            if old not in body:
                raise ValueError(f'{path}: recheck worker field {old}')
            body = body.replace(old, new)
        s = '#include "fnv_win32_hk_worker.h"\n' + s[:a] + body + s[b:]
    elif path == AABB:
        remove('struct Semaphore {')
        remove('struct Cls_00d04370 {')
        remove('struct S00d094a0_Helper {')
        change('((Semaphore*)pSemaphore)->', '(::new (pSemaphore) FUN_00d04370_cls)->')
        change('Cls_00d04370*', 'FUN_00d04370_cls*', 2)
        change('S00d094a0_Helper* m_6c;', 'FUN_00d04370_cls* m_6c;')
        change('m_6c->hkSemaphore_acquire();', 'hkSemaphore_acquire(m_6c);')
        check_struct('struct FUN_00d08cf0 :', 'unk6c', 0x6c)
        check_struct('struct Tgt_d08e80 {', 'unk6C', 0x6c)
        check_struct('struct S00d094a0_Owner {', 'm_6c', 0x6c)
    elif path == KD:
        s = '#include <new>\n' + s
        remove('struct Semaphore\n')
        change('static_cast<Semaphore*>(storage)->', '(::new (storage) FUN_00d04370_cls)->')
        change('Semaphore* ', 'FUN_00d04370_cls* ', 2)
        change('semaphore->hkSemaphore_acquire();', 'hkSemaphore_acquire(semaphore);')
        check_struct('struct BuildJob\n', 'semaphore', 0x10)
    elif path == RAY:
        remove('class JobTarget\n')
        change('JobTarget* ', 'FUN_00d04370_cls* ', 2)
        change('worldRayCastJob->m_p10->hkSemaphore_acquire();', 'hkSemaphore_acquire(worldRayCastJob->m_p10);', 2)
        check_struct('struct JobSource\n', 'm_p10', 0x10)
    else:
        # This unit's placement new appears after the vehicle function.
        change('void* operator new(size_t, void* p) { return p; }', '')
        s = '#include <new>\n' + s
        remove('struct VStepJob {')
        change('VStepJob*', 'FUN_00d04370_cls*', 3)
        change('job->hkSemaphore_ctor(0, 1000);', '(::new (job) FUN_00d04370_cls)->hkSemaphore_ctor(0, 1000);')
        change('job->hkSemaphore_acquire();', 'hkSemaphore_acquire(job);')
    return '#include <cstddef>\n#include "fnv_win32_hk_semaphore.h"\n' + s
