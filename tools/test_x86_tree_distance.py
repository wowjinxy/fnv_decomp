"""Isolated Win32 checks for the SpeedTree distance estimate at 00B04D40."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x86_tree_vectors import TREE_RT


def run():
    cl, env = find_msvc('x86')
    code = '#include <cassert>\n#include "fnv_win32_tree_distance.h"\n'
    code += function(unit(TREE_RT), 'float V3cdd0::CVec3_Distance(')
    code += r'''
struct Point { float x, y, z; };
struct Guide : Point { unsigned tag; };
static unsigned bits(float value) { return __builtin_bit_cast(unsigned, value); }
int main() {
    Guide a{{4,5,6}, 0xc0ffee};
    const Point b{1,1,6};
    assert(bits(TreePointDistance(a, b)) == 0x40a40000); // 5.125, not 5
    assert(bits(TreePointDistance(b, a)) == 0x40a40000);
    assert(bits(TreePointDistance(a, a)) == 0x1fc00000);
    assert(bits(TreePointDistance(a, Point{5,6,6})) == 0x3fc00000);
    assert(bits(TreePointDistance(a, Point{3,3,3})) == 0x40700000);
    V3cdd0 origin{}, z{0,0,-3};
    assert(bits(origin.CVec3_Distance(&z)) == 0x40480000);
    assert(a.x == 4 && a.y == 5 && a.z == 6 && a.tag == 0xc0ffee);
}
'''
    with TemporaryDirectory(prefix='tree-distance-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'distance bit patterns and borrowed vector inputs passed')


if __name__ == '__main__':
    run()
