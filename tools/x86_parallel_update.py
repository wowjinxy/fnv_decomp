"""Connect Win32 parallel update calls to their PC manager and render semaphore."""
from x86_doors import block, edit

MAIN = 'src/fallout/misc/main.cpp'
MENU = 'src/fallout/interface/interfacemanager.cpp'
GETTER = 'src/fallout_shared/tempeffects/bstempeffectgeometrydecal.cpp'
QUEUE = 'src/staging/blk_00a80000_o2.cpp'
ADD_TASK = 'src/staging/blk_00a20000_o2.cpp'
NI = 'src/gamebryo2.2/corelibs/'
INLINE = NI + 'nimain/niparallelupdatetaskmanager_inl_decls.h'
MORPH = NI + 'nianimation/nigeommorphercontroller.cpp'
PARTICLES = NI + 'niparticle/niparticlesystem.cpp'
READ_TIMEOUT = {NI + 'nianimation/nigeommorpherupdatetask.cpp', NI + 'niparticle/nipsysupdatetask.cpp'}
HEADER = '#include "fnv_win32_parallel_update.h"\n'
PTR = 'extern unsigned char* DAT_011f5b04;\n'
FLAG = 'extern unsigned char DAT_011f5b08;\n'


def parallel_update(text, path):
    if path == INLINE:
        return block(text, 'int NiParallelUpdateTaskManager_Get();', '// pdb: class NiParallelUpdateTaskManager', HEADER)
    if path in READ_TIMEOUT:
        text = edit(text, FLAG, '')
        return HEADER + edit(text, '!DAT_011f5b08', '!FnvParallel::timedOut')
    if path == GETTER:
        text = edit(text, PTR, '''unsigned char* FnvParallel::manager = nullptr;
unsigned char FnvParallel::timedOut = 0;
''')
        text = edit(text, 'return DAT_011f5b04;', 'return FnvParallel::manager;')
    elif path == MAIN:
        text = edit(text, 'int __cdecl NiParallelUpdateTaskManager_Get();\n', '', 2)
        for decl in ('int __cdecl SignalRenderSema()', 'bool __cdecl IsActive()',
                     'void __cdecl BeginUpdate()', 'void __cdecl EndUpdate()',
                     'unsigned char* Get()', 'void Shutdown()'):
            ret, name = decl.rsplit(' ', 1)
            text = edit(text, f'{ret} NiParallelUpdateTaskManager_{name};\n', '')
    elif path == PARTICLES:
        text = edit(text, PTR, '')
        text = edit(text, 'DAT_011f5b04', 'FnvParallel::manager', 3)
        text = edit(text, 'struct BoundDataBlock\n',
                    'static_assert(offsetof(TaskManager, enabled) == 0x1b0);\nstruct BoundDataBlock\n')
    elif path == MORPH:
        text = block(text, 'struct Mgr\n', 'extern Mgr* DAT_011f5b04;\n', '')
        text = edit(text, 'extern Mgr* DAT_011f5b04;\n', '')
        text = edit(text, 'bool Free_00714a00();\n', '')
        text = edit(text, 'if (!Free_00714a00())', 'if (!NiParallelUpdateTaskManager_IsActive())')
        text = edit(text, 'DAT_011f5b04->Check(obj, 2)',
                    'reinterpret_cast<FnvParallel::TaskQueue*>(FnvParallel::manager)->AddTask(obj, 2)')
    elif path == ADD_TASK:
        text = block(text, 'class FUN_00a3a730_cls\n', '// @fnv 0x00a3a730', '')
        text = block(text, 'void FUN_00a3a730_cls::NiParallelUpdateTaskManager_AddTask(', '\n}', '''bool FnvParallel::TaskQueue::AddTask(void* task, int priority)
{
    return methods->submit(this, 0, task, priority, 1);''')
    elif path == QUEUE:
        text = edit(text, PTR, '', 2)
        text = edit(text, 'int __cdecl NiParallelUpdateTaskManager_SignalRenderSema();\n', '')
        text = edit(text, 'void __cdecl NiParallelUpdateTaskManager_WaitRenderSema(int);\n', '')
        text = edit(text, 'DAT_011f5b04', 'FnvParallel::manager', 9)
        text = block(text, 'struct FUN_00a81a40_shell {', '// Reads the 16-byte slot at this+8', '')
        text = edit(text, 'FUN_00a81a40_shell::NiTaskManager_GetNumTasks(', 'FnvQueueState::Probe(')
        text = edit(text, '// @fnv 0x00a81a80', '''static_assert(sizeof(FnvRing) == 16 && offsetof(FnvQueueState, m_r0) == 8);
static_assert(offsetof(FnvQueueState, m_r3) == 0x38);
static_assert(offsetof(FnvQueueState, m_19c) == 0x19c && offsetof(FnvQueueState, m_1b0) == 0x1b0);
// @fnv 0x00a81a80''')
    elif path == MENU:
        text = edit(text, PTR, '', 2)
        text = edit(text, FLAG, '')
        text = block(text, 'extern "C" unsigned char* DAT_011f5b04;', '// @fnv 0x00714900', '')
        text = block(text, 'struct FUN_007149b0\n', '// @fnv 0x00714960', '')
        text = edit(text, '((FUN_00714930*)(DAT_011f5b04 + 0x190))->Get()',
                    'reinterpret_cast<FnvParallel::RenderSemaphore*>(DAT_011f5b04 + 0x190)->Signal()')
        text = edit(text, '((FUN_007149b0*)(DAT_011f5b04 + 0x190))->Method(',
                    'reinterpret_cast<FnvParallel::RenderSemaphore*>(DAT_011f5b04 + 0x190)->Wait(', 2)
        text = edit(text, 'DAT_011f5b04', 'FnvParallel::manager', 8)
        text = edit(text, 'DAT_011f5b08 = 1;', 'FnvParallel::timedOut = 1;')
        text = block(text, 'unsigned int InitScriptRunLock(void* pvLock);', '// @fnv 0x00714930', '')
        text = block(text, 'int B714930Semaphore::InitializeLockAndReleaseSemaphore()', '\n}', '''int FnvParallel::RenderSemaphore::Signal()
{
    FnvWin32InterlockedIncrement(&count);
    ReleaseSemaphore(handle, 1, nullptr);
    return count;''')
        text = block(text, 'extern int __cdecl FUN_004019a0(void*);', '// @fnv 0x007149b0', '')
        text = block(text, 'int FUN_007149b0_StandIn::WaitWithTimeout(', '\n}', '''int FnvParallel::RenderSemaphore::Wait(unsigned ms)
{
    if (WaitForSingleObject(handle, ms) == WAIT_TIMEOUT)
        return 1;
    return FnvWin32InterlockedDecrement(&count);''')
        for decl in ('int Get()', 'bool IsActive()', 'void EndUpdate()',
                     'void WaitRenderSema(int aiTime)', 'void SignalRenderSema()'):
            ret, name = decl.split(' ', 1)
            text = edit(text, f'{ret} __cdecl NiParallelUpdateTaskManager_{name};\n', '')
    else:
        return text
    return HEADER + text
