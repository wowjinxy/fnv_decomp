"""Exercise PC 0040E210 masks and 00C4C8D0/0096AE90 storage transitions."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    flags = unit('src/fallout_shared/magic/magicformulas.cpp')
    calls = unit('src/staging/blk_008c0000_od.cpp')
    append = unit('src/fallout_shared/settings/xgamesetting.cpp')
    store = unit('src/gamebryo2.2/corelibs/nianimation/nigeommorphercontroller_od_variant_o2_nood_variant.cpp')
    code = r'''
#include <cassert>
#include <cstddef>
#include "fnv_win32_magic_flags.h"
#include "StrArr.h"
static_assert(sizeof(StrArr)==16 && offsetof(StrArr,m_usSize)==10 && offsetof(StrArr,m_usESize)==12);
static char* slots[6];
static unsigned grown;
StrArr::StrArr(unsigned capacity, unsigned step)
    : vtable(nullptr), m_pBase(slots), m_usMaxSize(capacity), m_usSize(0), m_usESize(0), m_usGrowBy(step) {}
// Record the requested growth; no production resize implementation in this check.
void StrArr::FUN_00c4c920(unsigned n) {
    assert(!grown && n == 6);
    grown = n;
    m_usMaxSize = static_cast<unsigned short>(n);
}
'''
    code += function(flags, 'int FlaggedData::ContainsAnyFlag(')
    code += function(calls, 'int FlaggedData::ContainsAnyFlag_Thunk()')
    code += function(append, 'struct Pad12\n') + ';\n'
    code += function(append, 'unsigned int StrArr::Add(char*&')
    code += function(store, 'void StrArr::SetAt(unsigned int index, char*&')
    code += r'''
int main() {
    FlaggedData f{};
    auto bytes = reinterpret_cast<unsigned char*>(&f);
    bytes[63] = 255;
    for (unsigned b = 0; b < 256; ++b) {
        bytes[64] = static_cast<unsigned char>(b);
        for (unsigned m = 0; m < 256; ++m) {
            assert(f.ContainsAnyFlag(m) == !!(b & m));
            assert(f.ContainsAnyFlag(m | 0xffffff00u) == !!(b & m));
        }
        assert(f.ContainsAnyFlag_Thunk() == !!(b & 4));
        assert(bytes[63] == 255 && bytes[64] == b);
    }
    StrArr arr(2, 4);
    unsigned (StrArr::*add)(char*&) = &StrArr::Add;
    char a[] = "a", b[] = "b";
    char *p = a, *q = b, *empty = nullptr;
    assert((arr.*add)(p) == 0 && slots[0] == a);
    assert((arr.*add)(empty) == 1 && !slots[1] && arr.m_usESize == 1 && !grown);
    assert((arr.*add)(q) == 2 && slots[2] == b && arr.m_usESize == 2 && grown == 6);
    arr.SetAt(1, p);
    assert(arr.m_usESize == 3 && slots[1] == a);
    arr.SetAt(1, q);
    assert(arr.m_usESize == 3 && slots[1] == b);
    arr.SetAt(1, empty);
    arr.SetAt(1, empty);
    assert(!slots[1] && arr.m_usESize == 2 && arr.m_usSize == 3);
}
'''
    with TemporaryDirectory(prefix='flag-array-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'mask, append, growth request and occupancy checks passed')


if __name__ == '__main__':
    run()
