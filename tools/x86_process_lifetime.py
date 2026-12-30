"""Win32 process-list member lifetimes. Keep the unfinished singleton separate."""
from x86_doors import block, edit

ARRAY = 'include/MobileObjectProcessArray.h'
STAGE = 'src/staging/blk_00960000_od.cpp'
PROCESS = 'src/fallout/ai/processlists.cpp'
CLOCK = '#include "fnv_win32_process_frequency.h"\n'


def process_lifetime(s, path):
    if path == ARRAY:
        # 0096A850 fills the slots before the first effect list is constructed.
        return edit(s, '    void Init();', '''    MobileObjectProcessArray() : m_kMobileObjectArray(0, 1) { Init(); }
    void Init();''')
    if path == PROCESS:
        return CLOCK + edit(s, 'extern __int64 DAT_011e0e20;\n', '')
    if path != STAGE:
        return s

    # 0096A950 is just the member destructor. The shared primitive array
    # already frees its allocation; it does not own the actors.
    s = block(s, 'namespace fnv_0096a950 {', 'extern int DAT_0108c0d0;', '')
    s = block(s, 'struct Member96a950\n', 'struct Member4ee840\n',
              '''#include "MobileObjectProcessArray.h"
#include "CountingSemaphore.h"
#include "RecursiveSpinLock.h"

''')
    s = edit(s, '    Member96a950 unk04;', '    MobileObjectProcessArray unk04;')
    s = block(s, 'struct Member55a2d0\n', 'struct FUN_0096d290\n', '')
    s = edit(s, '    Member55a2d0 unk103C0;', '    CountingSemaphore unk103C0;')
    s = edit(s, 'extern void(__stdcall* DAT_00fdf0a4)(_RTL_CRITICAL_SECTION*);',
             '''extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(__int64*);
__int64 DAT_011e0e20 = 0;''')
    s = edit(s, 'extern __int64 DAT_011e0e20;\n', '')
    s = block(s, 'struct GlobalObject_0096a2d0\n', 'struct FUN_00905e30\n', '')
    s = block(s, 'struct FUN_0086c6a0\n', 'struct SettingFloatHelper\n', '')
    s = block(s, '    GlobalObject_0096a2d0 lock;', '    int unk10340,', '''    RecursiveSpinLock lock;
    RecursiveSpinLock lock2;
''')
    s = edit(s, '    FUN_0086c6a0 semaphore;', '    CountingSemaphore semaphore;')
    s = edit(s, '    map.Init();\n', '')
    s = edit(s, '    memset(lists, 0, sizeof(lists));',
             '    lists[0] = nullptr; // 0096D1A8: four bytes, the rest are image-zeroed.')
    s = edit(s, '    ((BSSpinLockUnlock_blk_00960000_od*)&lock)->Unlock();', '    lock.Unlock();')
    s = edit(s, '    DAT_00fdf0a4((_RTL_CRITICAL_SECTION*)&DAT_011e0e20);',
             '    QueryPerformanceFrequency(&DAT_011e0e20);')
    s = block(s, '// Constructor: sets flag bytes, zeroes lists and entries under lock,',
              '// @fnv 0x0096d020', '''static_assert(sizeof(MobileObjectProcessArray) == 0x40);
static_assert(sizeof(FUN_0096d020) == 0x103E0 && alignof(FUN_0096d020) == 32);
static_assert(offsetof(FUN_0096d020, map) == 4 && offsetof(FUN_0096d020, lists) == 0x44);
static_assert(offsetof(FUN_0096d020, pool) == 0x160 && offsetof(FUN_0096d020, list102e4) == 0x102E4);
static_assert(offsetof(FUN_0096d020, lock) == 0x10300 && offsetof(FUN_0096d020, lock2) == 0x10320);
static_assert(offsetof(FUN_0096d020, object) == 0x10360 && offsetof(FUN_0096d020, semaphore) == 0x103C0);
static_assert(offsetof(FUN_0096d290, unk04) == 4 && offsetof(FUN_0096d290, unk103C0) == 0x103C0);

''')
    return CLOCK + s
