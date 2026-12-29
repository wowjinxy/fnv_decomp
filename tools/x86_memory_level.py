"""Reconcile the PC memory-level singleton with the allocator and frame loop."""
from x86_atomic_exchange import TRY
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER, GLOBALS
from x86_process_phases import FRAME, OWNER

HEADER = '#include "fnv_win32_memory_level.h"\n'
STAGING = 'src/staging/blk_00860000_od.cpp'
LOADER = 'src/staging/blk_00440000_od.cpp'
APP = 'src/fallout/misc/appmemory.cpp'
REF = 'src/fallout_shared/tesobjectrefr.cpp'
PACKET = 'src/fallout/misc/garbagecollector_packet.h'


def memory_level(text, path):
    if path == GLOBAL_HEADER:
        text = block(text, 'class GlobalObject_00878030\n', 'class GlobalObject_0087d2c0\n', '')
        return HEADER + edit(text, 'extern GlobalObject_00878030 g_011deffc;\n', '')
    if path == GLOBALS:
        return edit(text, 'GlobalObject_00878030 g_011deffc;', 'FnvMemoryLevelManager g_011deffc;')
    if path in (REF, REF[:-4] + '_decls.h'):
        text = block(text, 'class GlobalObject_00878030\n', 'class BGSEncounterZone;', '')
        if path == REF:
            text = edit(text, 'GarbageCollectorUpdateState* MemoryLevelManager_GetSingleton()',
                        'FnvMemoryLevelManager* __cdecl MemoryLevelManager_GetSingleton()')
            text = edit(text, 'return (GarbageCollectorUpdateState*)&g_011deffc;', 'return &g_011deffc;')
        return HEADER + text
    if path.startswith(REF[:-4] + '_') and 'GarbageCollectorUpdateState' in text:
        return edit(text, 'GarbageCollectorUpdateState* MemoryLevelManager_GetSingleton();\n', '')
    if path == PACKET:
        return HEADER + block(text, 'class GarbageCollectorUpdateState\n', '#endif', '')
    if path == 'src/fallout/misc/garbagecollector.cpp':
        return edit(text, '->MemoryLevelManager_WasLastCheckedMemLevelCloseToLow()',
                    '->WasLastCheckedMemLevelCloseToLow()')
    if path == FRAME:
        text = edit(text, '    void MemoryLevelManager_CheckMemoryLevel(bool);\n', '')
        text = edit(text, 'Service* __cdecl MemoryLevelManager_GetSingleton();\n', '')
        return HEADER + edit(text, 'MemoryLevelManager_GetSingleton()->MemoryLevelManager_CheckMemoryLevel(true);',
                             '::MemoryLevelManager_GetSingleton()->CheckMemoryLevel(true);')
    if path == LOADER:
        text = block(text, 'struct S78080\n', '// @fnv 0x00446ea0', '')
        return HEADER + edit(text, 'MemoryLevelManager_GetSingleton(0)->MemoryLevelManager_CheckMemoryLevel();',
                             '::MemoryLevelManager_GetSingleton()->CheckMemoryLevel(false);')
    if path == 'include/MemoryManager.h':
        return edit(text, '    ~MemoryManager();', '''    unsigned GetMainThreadMemoryProblemPassSignal();
    unsigned ResetMainThreadMemoryProblemPassSignal();
    ~MemoryManager();''')
    if path == STAGING:
        text = block(text, 'struct FUN_00878110_Class\n', 'extern int DAT_010840d0;', '')
        text = block(text, 'extern char const* const g_011c5bbc_arg1;', 'unsigned int __cdecl gm_GetCurrentThreadId(void);', '')
        text = block(text, '// MemoryLevelManager_MemoryLevelManager :', '// @fnv 0x008781f0',
                     '#include "fnv_win32_memory_level.inl"\n\n')
        return block(text, '// Claim: CallSubCallee (22 bytes,', '// Claim: clm_7b4ec1e887d84607aabf', '')
    if path == TRY:
        text = block(text, 'struct FUN_0078d200_cls\n', '// @fnv 0x0078d200', '#include "RecursiveSpinLock.h"\n')
        text = edit(text, 'FUN_0078d200_cls::BSSpinLock_TryLock()', 'RecursiveSpinLock::BSSpinLock_TryLock()')
        text = edit(text, 'm_pOwnerObject', 'm_uiOwningThreadID', 2)
        return edit(text, 'm_uiItemCount', 'm_uiRecursionCount', 3)
    if path == APP:
        return app_memory(text)
    return text


def app_memory(text):
    # 866A90 is a MemoryManager method. The heap callers use its return
    # value, while the frame consumer reads the signal at +134 instead.
    text = block(text, 'struct StateMachine\n', '// @fnv 0x00866a90', '')
    text = edit(text, 'int StateMachine::MemoryManager_ProcessMemoryProblem(void* apHeap, unsigned int aiMemoryPass, bool* apbAllowSystemAllocs)\n{',
                '''unsigned MemoryManager::ProcessMemoryProblem(IMemoryHeap* apHeap, int pass, bool* apbAllowSystemAllocs)
{
    unsigned aiMemoryPass = static_cast<unsigned>(pass);''')
    text = edit(text, '            state = 6;', '            iMainThreadMemoryProblemPassSignal = 6;')
    text = edit(text, 'extern unsigned int DAT_011de70c;', 'unsigned int DAT_011de70c; // PC .bss, retry count')
    text = edit(text, 'extern OSGlobals* g_osGlobals;', '#include "fnv_startup_state.h"')
    text = edit(text, 'g_osGlobals->TESMain_GetThread()', 'FnvStartup::MainThread(FnvStartup::MainInstance())')
    text = edit(text, 'extern RecursiveSpinLock DAT_011f11a0;', OWNER)
    text = edit(text, 'DAT_011f11a0.BSSpinLock_TryLock()', '::g_processLists.kUpdateLock.BSSpinLock_TryLock()')
    text = edit(text, 'DAT_011f11a0.BSSpinLock_Unlock()', '::g_processLists.kUpdateLock.Unlock()')
    text = edit(text, 'g_TES->FUN_00452490(0);', 'g_TES->SetTESActive(false);', 2)
    for func, arg in [('SetTlsFlag', 'bool'), ('GarbageCollector_ClearAll', 'bool'),
                      ('NiObjectGarbage_ClearAll', 'unsigned char')]:
        text = edit(text, f'void {func}(int);', f'void {func}({arg});')
    return text
