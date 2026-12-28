"""Win32 scene-object flag writer: masks, polarity, and adjacent memory."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x86_av_flags import CALLS, OWNER


def run():
    cl, env = find_msvc('x86')
    checks = []
    for path, calls in CALLS.items():
        text = unit(path)
        for address, args in calls:
            call = function(text, '// @fnv 0x' + address)
            assert '->NiAVObject_SetBit(' + args + ');' in call
            checks.append(args.split(', ')[1])
    assert len(checks) == 16
    source = r'''
#include <cassert>
#include <cstddef>
#include "fnv_win32_av_flags.h"
''' + function(unit(OWNER), 'void FUN_0043b370_cls::NiAVObject_SetBit(')
    source += r'''
struct TaskQueueInterface {
    void NiAVObject_SetShadowReceiver(bool);
};
''' + function(unit('src/staging/blk_00860000_od.cpp'),
               'void TaskQueueInterface::NiAVObject_SetShadowReceiver(')
    source += 'const unsigned masks[] = {' + ', '.join(checks) + '};'
    source += r'''
int main() {
    struct Fixture { FUN_0043b370_cls obj; unsigned after; } f{};
    f.after = 0xb16b00b5;
    f.obj.pad[0x2f] = 0x17;
    for (auto mask : masks) {
        const unsigned initial = 0x56ca374a;
        f.obj.flags = initial;
        f.obj.NiAVObject_SetBit(true, mask);
        assert(f.obj.flags == (initial | mask));
        f.obj.NiAVObject_SetBit(false, mask);
        assert(f.obj.flags == (initial & ~mask));
    }
    auto* shadow = reinterpret_cast<TaskQueueInterface*>(&f.obj);
    f.obj.flags = 0x1234;
    shadow->NiAVObject_SetShadowReceiver(false);
    assert(f.obj.flags == 0x801234);
    shadow->NiAVObject_SetShadowReceiver(true);
    assert(f.obj.flags == 0x1234);
    assert(f.obj.pad[0x2f] == 0x17 && f.after == 0xb16b00b5);
}
'''
    with TemporaryDirectory(prefix='av-flags-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(source, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, '16 masks, shadow polarity and neighbors passed')


if __name__ == '__main__':
    run()
