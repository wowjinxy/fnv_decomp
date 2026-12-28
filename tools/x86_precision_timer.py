"""PC performance-counter timer shared by the model loader and ragdolls."""
from x86_doors import block, edit
from x86_task_map import LOADER

COUNTER = 'src/staging/blk_00aa0000_od.cpp'
FEEDBACK = 'src/fallout/ai/actor_o2_nood_variant.cpp'
POSE = 'src/fallout/ai/actor_o2_variant.cpp'
RESET = 'src/staging/blk_00ca0000_o2.cpp'
UPDATE = 'src/staging/blk_00ca0000_o2_rtm_variant.cpp'
INITIALIZE = 'src/unmapped/debugtextparticlesystem.cpp'
HEADER = '#include "fnv_win32_precision_timer.h"\n'


def precision_timer(text, path):
    if path == COUNTER:
        text = edit(text, '__declspec(dllimport) int __stdcall QueryPerformanceCounter(',
                    'extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(')
        text = edit(text, 'extern double DAT_01017b70;\nextern float DAT_011ac39c;',
                    'float DAT_011ac39c = 1.0f; // PC initial contents, before Initialize')
        text = edit(text, 'frequency / DAT_01017b70', 'frequency / 1000.0')
        text = edit(text, 'struct ScrapHeapEntry\n', '''// PC CRT entry 0100FA20 -> 00FB66C0 calls Initialize before WinMain.
namespace {
struct PrecisionCounterStartup {
    PrecisionCounterStartup() { InitPerformanceFrequency(); }
} precisionCounterStartup;
}

struct ScrapHeapEntry
''')
        return HEADER + edit(text, 'divided by DAT_01017b70', 'divided by 1000 (01017B70)')
    if path == LOADER:
        text = block(text, '// Sets both 64-bit elements of the given array to zero and returns the array pointer.',
                     'namespace fnv_00448f50 {', '''// @fnv 0x00448e30
void FnvPrecision::Timer::Reset(float milliseconds)
{
    start = BSPrecisionTimer_GetTimer();
    duration = Ticks(milliseconds);
}

// @fnv 0x00448e70
bool FnvPrecision::Timer::Expired() const
{
    return Elapsed(BSPrecisionTimer_GetTimer(), start) > duration;
}

''')
        text = block(text, 'struct GlobalObject_00448e00\n', 'struct QueuedTask_00448cc0\n', '')
        text = block(text, '    GlobalObject_00448e00 kTimer;', '    {\n        FnvTaskMap::Iterator it;', '''    FnvPrecision::Timer kTimer{}; // 00448E00
    kTimer.Reset(IsNotStateSix((int)DAT_01202d98) ? 100000.0f : 5.0f); // 01017130 / 0101712C
''')
        return HEADER + edit(text, '!BSPrecisionTimer_Check(&kTimer.iStart)', '!kTimer.Expired()')
    if path not in (FEEDBACK, POSE, RESET, UPDATE, INITIALIZE):
        return text
    if path != UPDATE:
        text = edit(text, 'extern float DAT_011ac39c;\n', '')
    if path == FEEDBACK:
        text = edit(text, 'extern __int64 __cdecl BSPrecisionTimer_GetTimer();', '')
        text = edit(text, 'extern __int64 BSPrecisionTimer_GetTimer();', '')
        text = edit(text, 'BSPrecisionTimer_GetTimer()-self->start',
                    'FnvPrecision::Elapsed(BSPrecisionTimer_GetTimer(), self->start)')
        text = block(text, 'struct Clock {\n', 'struct IndexArray {', '')
        text = edit(text, 'Clock timer;', 'FnvPrecision::Timer timer;')
        text = edit(text, 'timer.BSPrecisionTimer_Reset(', 'timer.Reset(')
        text = edit(text, 'timer.begin(', 'timer.Reset(')
        text = edit(text, '__forceinline void UpdateLinear(BodyView*', '''static_assert(offsetof(BlendController, start) == 0x2a8 && offsetof(BlendController, duration) == 0x2b0);
static_assert(offsetof(Controller, timer) == 0x2a8);
__forceinline void UpdateLinear(BodyView*''')
    elif path == POSE:
        text = edit(text, '__int64 __cdecl BSPrecisionTimer_GetTimer();', '')
        text = edit(text, 'BSPrecisionTimer_GetTimer() - m_260', 'FnvPrecision::Elapsed(BSPrecisionTimer_GetTimer(), m_260)')
        text = edit(text, '(__int64)(f * DAT_011ac39c)', 'FnvPrecision::Ticks(f)')
        text = edit(text, '// @fnv 0x00c7ba50', '''static_assert(offsetof(Cls, m_260) == 0x260 && offsetof(Cls, m_268) == 0x268);
// @fnv 0x00c7ba50''')
    elif path == RESET:
        text = edit(text, '__int64 CA0CD0GetPerformanceCounter();', '')
        text = edit(text, 'CA0CD0GetPerformanceCounter()', 'BSPrecisionTimer_GetTimer()')
        text = edit(text, '(__int64)(DAT_011ac39c * fStepMilliseconds)', 'FnvPrecision::Ticks(fStepMilliseconds)')
        text = edit(text, '// @fnv 0x00ca0cd0', '''static_assert(offsetof(CA0CD0Manager, m_i64StartTime) == 0x20 && offsetof(CA0CD0Manager, m_i64Duration) == 0x28);
// @fnv 0x00ca0cd0''')
    elif path == UPDATE:
        text = edit(text, 'extern __int64 __cdecl BSPrecisionTimer_GetTimer();', '')
        text = edit(text, 'BSPrecisionTimer_GetTimer() - startTime',
                    'FnvPrecision::Elapsed(BSPrecisionTimer_GetTimer(), startTime)', 2)
        text = edit(text, '// @fnv 0x00ca1410', '''static_assert(offsetof(UpdateManager, startTime) == 0x20 && offsetof(UpdateManager, duration) == 0x28);
// @fnv 0x00ca1410''')
    else:
        text = edit(text, 'uint64 __cdecl BSPrecisionTimer_GetTimer();', '')
        text = edit(text, '(__int64)(elapsed * DAT_011ac39c)', 'FnvPrecision::Ticks(elapsed)')
        text = edit(text, '// @fnv 0x00ca2ad0', '''static_assert(offsetof(Manager, timer) == 0x20 && offsetof(PrecisionTimer, finished) == 8);
// @fnv 0x00ca2ad0''')
    return HEADER + text
