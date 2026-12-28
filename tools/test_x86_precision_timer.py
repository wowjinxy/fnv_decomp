"""Win32 precision timer: actual Windows imports and deterministic boundaries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_precision_timer import COUNTER, HEADER, LOADER


def run():
    counter, model = map(source, (COUNTER, LOADER))
    shared = '\n'.join([
        '#include <cassert>\n#include <limits>\n' + HEADER,
        next(s for s in counter.splitlines() if s.startswith('float DAT_011ac39c =')),
        method(model, 'void FnvPrecision::Timer::Reset('),
        method(model, 'bool FnvPrecision::Timer::Expired()'),
        method(model, 'bool __fastcall IsNotStateSix('),
    ])
    check('timer_qpc', '\n'.join([
        shared, 'using FNVInt64 = __int64;',
        *(s for s in counter.splitlines() if 'dllimport' in s and 'QueryPerformance' in s),
        method(counter, 'void __cdecl InitPerformanceFrequency('),
        counter[counter.index('// PC CRT entry 0100FA20'):counter.index('struct ScrapHeapEntry\n')],
        method(counter, 'unsigned long long BSPrecisionTimer_GetTimer('),
        REAL,
    ]), ())
    check('timer_ticks', shared + TICKS, ())


REAL = r'''
int main()
{
    __int64 frequency = 0;
    assert(QueryPerformanceFrequency(&frequency) && frequency > 0);
    assert(DAT_011ac39c == static_cast<float>(frequency/1000.0));
    FnvPrecision::Timer timer{};
    auto before = BSPrecisionTimer_GetTimer();
    timer.Reset(100000.0f);
    auto after = BSPrecisionTimer_GetTimer();
    assert(before && before <= timer.start && timer.start <= after && !timer.Expired());
    assert(timer.duration == static_cast<__int64>(100000.0 * DAT_011ac39c));
}
'''


TICKS = r'''
static unsigned __int64 counter;
unsigned __int64 BSPrecisionTimer_GetTimer() { return counter; }
int main()
{
    int state[27]{};
    assert(DAT_011ac39c == 1.0f); // no CRT initializer in this isolated fixture
    state[26] = 6;
    assert(!IsNotStateSix(reinterpret_cast<int>(state)));
    state[26] = 7;
    assert(IsNotStateSix(reinterpret_cast<int>(state)));
    FnvPrecision::Timer timer{};
    assert(!timer.start && !timer.duration && !timer.Expired());
    DAT_011ac39c = 10000;
    assert(FnvPrecision::Ticks(0.7f) == 6999); // float product rounds up to 7000
    assert(FnvPrecision::Ticks(-0.7f) == -6999);
    counter = 0xfffffff0u;
    timer.Reset(5.0f);
    assert(timer.duration == 50000);
    counter += 50000;
    assert(!timer.Expired());
    ++counter;
    assert(timer.Expired());
    counter = 3;
    timer.Reset(0);
    --counter;
    assert(!timer.Expired());
    counter = std::numeric_limits<unsigned __int64>::max() - 2;
    timer.Reset(0);
    counter = 1;
    assert(timer.Expired());
}
'''


if __name__ == '__main__':
    run()
