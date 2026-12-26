"""Win32 Havok spin-count locks and access checks, verified against the PC callers."""
from x64_hk_owner import SYSTEM, TEARDOWN

COMMON = 'src/havok/common/'
LOCK = COMMON + 'base/thread/criticalsection/win32/hkwin32criticalsection.cpp'
DISABLE = COMMON + 'base/debugutil/multithreadcheck/hkmultithreadcheck.cpp'
CHECK = 'src/staging/blk_00ce0000_o2.cpp'
THREAD_ID = 'src/staging/blk_00d80000_o2.cpp'
BROAD = 'src/havok/physics/collide/broadphase/hkpbroadphase.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
SOLVER = COMMON + 'base/memory/allocator/solver/hksolverallocator.cpp'
QUEUE = COMMON + 'base/thread/jobqueue/hkjobqueue.cpp'
DISPLAY = COMMON + 'visualize/hkserverprocesshandler.cpp'
SIM = 'src/havok/physics/dynamics/world/simulation/multithreaded/hkpmultithreadedsimulation.cpp'
REF = 'src/staging/blk_00c80000_o2.cpp'


def port_locks(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} occurrences of {old!r}, found {source.count(old)}')
        source = source.replace(old, new)

    def cut(start, end, new=''):
        pos = source.index(start)
        change(source[pos:source.index(end, pos)], new)

    if path == 'include/hkpWorld.h':
        change('    void unlock();', '''    void unlock();
    void lockIslandForConstraintUpdate(hkpSimulationIsland*);
    void unlockIslandForConstraintUpdate(hkpSimulationIsland*);
    void lockIslandConstraints(hkpSimulationIsland*);
    void unlockIslandConstraints(hkpSimulationIsland*);''')
        return source
    if path == WORLD.replace('hkpworld.cpp', 'util/hkpworldoperationutil_rtm_variant.cpp'):
        for name, method in [('UpdateState_00c911f0', 'lockIslandConstraints'),
                             ('ProcessState_00c91230', 'unlockIslandConstraints')]:
            change('    void ' + name + '(hkpSimulationIsland* a);\n')
            change('a1->' + name + '(currentIsland);',
                   'reinterpret_cast<hkpWorld*>(a1)->' + method + '(currentIsland);')
        return source
    if path == LOCK:
        if source.count('// @fnv ') != 1 or '// @fnv 0x00cf6da0' not in source:
            raise ValueError(path)
        return '#include "fnv_win32_hk_lock.inl"\n'
    if path == DISABLE:
        cut('class FUN_00cf6d20_Class\n', '// @fnv 0x00cf6d20')
        change('FUN_00cf6d20_Class::hkMultiThreadCheck_disableChecks()', 'FnvHkCheck::disable()')
        change('*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 4) |= 0x8000;', 'count |= 0x8000;')
    elif path in (SYSTEM, TEARDOWN):
        cut('struct S_00cd0a60_sub0ad0\n', 'struct S_00cd0a60_sub0b0c\n', '''struct S_00cd0a60_sub0ad0
{
    FnvHkLock lock{0};
    unsigned char padding[0x18];
};

''')
        source += '''
static_assert(offsetof(FUN_00cd0a60, m0ad0) == 0xad0 &&
              offsetof(FUN_00cd0a60, m336c) == 0x336c);
'''
    elif path == SOLVER:
        cut('class FUN_00cf6da0\n', 'class FUN_00d5e900\n')
        change('FUN_00cf6da0 m_pChildAtom;', 'FnvHkLock lock;')
        change('m_pChildAtom(0)', 'lock(0)')
        source += '\nstatic_assert(offsetof(FUN_00d5e900, lock) == 0x124 && sizeof(FUN_00d5e900) == 0x13c);\n'
    elif path == SIM:
        source = '#include "hkpBroadPhase.h"\n' + source
        cut('struct Reserve\n{\n    void hkpBroadPhase_enableMultiThreading', 'struct Owner\n')
        change('Reserve* reserve;', 'hkpBroadPhase* reserve;')
        change('owner->reserve->hkpBroadPhase_enableMultiThreading', 'owner->reserve->enableMultiThreading')
        cut('struct FUN_00cf6da0\n', 'struct FUN_00c90f30\n')
        change('FUN_00cf6da0 ', 'FnvHkLock ', 4)
        source += '''
static_assert(offsetof(FUN_00d02c80, firstLock) == 0x78 && offsetof(FUN_00d02c80, secondLock) == 0x9c &&
              offsetof(FUN_00d02c80, queueLock) == 0x100 && offsetof(FUN_00d02c80, workLock) == 0x140);
'''
    elif path == QUEUE:
        cut('struct D05490Base\n', 'struct SrcCfg\n')
        change(' : D05490Base\n', ' : FnvHkLock\n')
        change(' : D05490Base(0)', ' : FnvHkLock(0)')
        change('extern void(__stdcall* DAT_00fdf058)(void*);\n')
        change('    DAT_00fdf058(this);', '    reinterpret_cast<FnvHkLock*>(this)->close();')
    elif path == REF:
        cut('struct C90830Stream\n', 'class FUN_00c90830 : public hkReferencedObject\n')
        change('C90830Stream m_kVertexStream;', 'FnvHkCheck check;')
        change('C90830CriticalSection m_kLock;', 'FnvHkLock m_kLock;')
        change('    m_kVertexStream.ResetThreadCheck();', '    check.reset();')
        source += '\nstatic_assert(offsetof(FUN_00c90830, check) == 0x10 && offsetof(FUN_00c90830, m_kLock) == 0x18);\n'
    elif path == DISPLAY:
        cut('class FUN_00cf6da0\n', 'class hkListenerBaseDD9C\n')
        change('FUN_00cf6da0* m_kNodePool;', 'FnvHkLock* lock;')
        change('m_kNodePool = new FUN_00cf6da0(1000);', 'lock = FnvHkLock::allocate(1000);')
        change('allocates a FUN_00cf6da0 with capacity 1000', 'allocates a lock with spin count 1000')
        source += '\nstatic_assert(offsetof(fnv_00dd9cc0::FUN_00dd9cc0, lock) == 0x10);\n'
    elif path == WORLD:
        # C911D0/C91210 take the same island parameter as the split path
        # but have distinct PC entries. Both pairs use the lock at +B8.
        cut('struct FUN_00c911d0_Class {', 'extern void (__stdcall *DAT_00fdf05c)', '''
// @fnv 0x00c911d0
void hkpWorld::lockIslandForConstraintUpdate(hkpSimulationIsland*)
{
    if (m_modifyConstraintCriticalSection)
        EnterCriticalSection(m_modifyConstraintCriticalSection);
}

''')
        cut('struct FUN_00c91210_Class {', 'struct FUN_00c91180_Helper {', '''
// @fnv 0x00c91210
void hkpWorld::unlockIslandForConstraintUpdate(hkpSimulationIsland*)
{
    if (m_modifyConstraintCriticalSection)
        LeaveCriticalSection(m_modifyConstraintCriticalSection);
}

''')
        # CB6B4D/CB6D7C pass the island, but both PC implementations
        # replace it with the world's critical section before tail calling.
        cut('struct FUN_00c911f0_Class {', 'namespace fnv_00c91f40 {', '''
static_assert(offsetof(hkpWorld, m_modifyConstraintCriticalSection) == 0xb8);
// @fnv 0x00c911f0
void hkpWorld::lockIslandConstraints(hkpSimulationIsland*)
{
    if (m_modifyConstraintCriticalSection)
        EnterCriticalSection(m_modifyConstraintCriticalSection);
}

''')
        cut('struct FUN_00c91230_World : hkpWorld {', 'struct FUN_00c912c0_Class : hkpWorld {', '''
// @fnv 0x00c91230
void hkpWorld::unlockIslandConstraints(hkpSimulationIsland*)
{
    if (m_modifyConstraintCriticalSection)
        LeaveCriticalSection(m_modifyConstraintCriticalSection);
}

''')
        cut('struct FUN_00cf6d20_Class {', 'struct FUN_00c91280_Class {')
        for old, method in [('FUN_00cf6d30_Class', 'ResetThreadCheck'), ('FUN_00cf6d20_Class', 'hkMultiThreadCheck_disableChecks')]:
            change(old + '*', 'FnvHkCheck*', 2)
            change('->' + method + '();', '->' + ('reset' if method == 'ResetThreadCheck' else 'disable') + '();', 2)
        cut('struct FNV_Allocator {\n    virtual void reserved();', 'extern void* DAT_010c69cc;')
        cut('    FNV_AllocatorContext* context = hkMemoryRouter_getInstance();', '\n}', '    m_14 = FnvHkLock::allocate(1000);')
        source += '\nstatic_assert(offsetof(fnv_00c99eb0::FUN_00c99eb0, m_14) == 0x14);\n'
    elif path == THREAD_ID:
        change('extern "C" unsigned int (__stdcall *DAT_00fdf1d0)();',
               'extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();')
        change('    return DAT_00fdf1d0();', '    return GetCurrentThreadId();')
        return source
    elif path == CHECK:
        cut('namespace fnv_00cf6b10 {', 'struct S_00cf6b50_Foo\n', '''static FnvHkLock* checkLock = nullptr; // PC 01268794

namespace fnv_00cf6b10 {
// @fnv 0x00cf6b10
void __cdecl hkMultiThreadCheck_staticInit()
{
    checkLock = FnvHkLock::allocate(1000);
}
}

''')
        change('FUN_00fdf05c(DAT_01268794);', 'checkLock->enter();', 2)
        change('FUN_00fdf100(DAT_01268794);', 'checkLock->leave();')
        change('unsigned int __cdecl Object_ForwardCall_00d87a40() throw();',
               'unsigned __int64 __cdecl Object_ForwardCall_00d87a40();')
        change('= Object_ForwardCall_00d87a40()', '= static_cast<unsigned>(Object_ForwardCall_00d87a40())', 2)
        change('ThreadCheckMarkForRead(', 'ThreadCheckMarkForWrite(')
        change('hkCriticalSectionLock lock((void*)DAT_01268794);', 'hkCriticalSectionLock lock(static_cast<void*>(checkLock));', 4)
        cut('// @fnv 0x00cf6d30', 'struct CC9F10Shape\n', '''// @fnv 0x00cf6d30
void FnvHkCheck::reset()
{
    if (count & 0x8000) {
        threadId = 0xfffffff1u;
        count = 0;
    }
}

''')
        cut('namespace fnv_00cf6d60 {', '}  // namespace fnv_00cf6d60', '''namespace fnv_00cf6d60 {
// @fnv 0x00cf6d60
void hkMultiThreadCheck_staticQuit()
{
    if (checkLock) {
        checkLock->release();
        checkLock = nullptr;
    }
}
''')
    elif path == 'include/hkpBroadPhase.h':
        change('size 0x14 (here 0x10)', 'size 0x14')
        change('    mutable hkMultiThreadCheck m_kMultiThreadCheck;', '''    void enableMultiThreading(unsigned spinCount);
    static void operator delete(void*);
    mutable FnvHkCheck m_kMultiThreadCheck;
    FnvHkLock* m_lock;''')
        source += '''
static_assert(sizeof(hkpBroadPhase) == 0x14 && offsetof(hkpBroadPhase, m_kMultiThreadCheck) == 8 &&
              offsetof(hkpBroadPhase, m_lock) == 0x10);
'''
    elif path == 'include/hkp3AxisSweep.h':
        change('    unsigned char unk10[0x10];', '    unsigned char padding14[0xc];')
        source += '''
static_assert(offsetof(hkp3AxisSweep, m_aabb) == 0x20 && offsetof(hkp3AxisSweep, m_kNodeCollection) == 0xa0);
'''
    elif path == 'src/havok/physics/dynamics/phantom/hkpphantom.cpp':
        cut('// The shared declaration omits the instance critical-section', 'inline void hkpBroadPhase::lock()')
        change('if (*reinterpret_cast<void* const*>(reinterpret_cast<const char*>(this) + 0x10))', 'if (m_lock)', 2)
    elif path == 'src/havok/physics/dynamics/world/simulation/continuous/hkpcontinuoussimulation.cpp':
        change('    int m_pWorldLock;', '    FnvHkLock* m_pWorldLock;')
        change('    int enabled;', '    FnvHkLock* lock;')
        change('    void lockImplementation();\n    void unlockImplementation();\n')
        change('if (m_pWorldLock) lockImplementation();', 'if (m_pWorldLock) m_pWorldLock->enter();')
        change('if (m_pWorldLock) unlockImplementation();', 'if (m_pWorldLock) m_pWorldLock->leave();')
        for method in ('lockImplementation', 'unlockImplementation'):
            change('    void __thiscall hkpBroadPhase_' + method + '();\n')
            change('world->dispatcher->hkpBroadPhase_' + method,
                   'world->dispatcher->lock->' + ('enter' if method == 'lockImplementation' else 'leave'))
        change('world->dispatcher->enabled', 'world->dispatcher->lock', 2)
        source += '\nstatic_assert(offsetof(BroadPhaseD0, m_pWorldLock) == 16 && offsetof(Dispatcher, lock) == 16);\n'
    elif path == BROAD:
        addresses = ['d97010', 'd97050', 'd97060', 'd97070', 'd970c0', 'd97100']
        if source.count('// @fnv ') != len(addresses) or not all('// @fnv 0x00' + addr in source for addr in addresses):
            raise ValueError(path)
        return '#include "fnv_win32_hk_broad.inl"\n'
    else:
        return source
    return '#include "fnv_win32_hk_lock.h"\n' + source
