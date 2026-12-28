"""Win32: the toolchain owns _c_exit, which returns without running atexit."""
from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    native = source('src/staging/blk_00ec0000_o2.cpp')
    assert '#include <process.h>' in native and 'doexit(' not in native
    assert 'SetVtableAndProcessState_00ece2f0()' in native
    # Each call can run static CRT terminators. Test one teardown per
    # child, and never run normal CRT termination a second time on return.
    for name, routine, count in [('quick', '_c_exit', 0), ('full', '_cexit', 1)]:
        check('crt_' + name, r'''
#include <windows.h>
#include <process.h>
#include <cstdlib>

static int callbacks;
static void increment() { ++callbacks; }
int main() {
    if (std::atexit(increment) != 0) ExitProcess(2);
    ROUTINE();
    ExitProcess(callbacks == COUNT_EXPECTED ? 0 : 3);
}
'''.replace('ROUTINE', routine).replace('COUNT_EXPECTED', str(count)))


if __name__ == '__main__':
    run()
