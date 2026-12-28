"""Exercise the Win32 +14 tagged slot with a counting heap in isolation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run(tree):
    cl, env = find_msvc('x86')
    owner = unit('src/staging/blk_00e40000_o2.cpp')
    strings = unit('src/staging/blk_00ca0000_o2.cpp')
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstddef>
#include <cstring>
static int copies, frees;
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter router; return router; }
    hkMemoryRouter* heap() { return this; }
    static void easyFree(hkMemoryRouter*, void* ptr) {
        ++frees;
        delete[] static_cast<char*>(ptr);
    }
};
static char* strDup(const char* text) {
    ++copies;
    auto n = std::strlen(text)+1;
    char* p = new char[n];
    std::memcpy(p, text, n);
    return p;
}
namespace fnv_00cb0ad0 {
    char* strNdup(const char*, int) { std::abort(); }
}
#include "fnv_win32_hk_tagged.inl"
#include "fnv_win32_tagged_slot.h"
int DAT_010ec1fc;
'''
    code += function(strings, '// @fnv 0x00cb0c10')
    code += owner[owner.index('struct S_00e4af60_class {'):owner.index('// @fnv 0x00e4af60')]
    code += function(owner, '// @fnv 0x00e4af60')
    code += r'''
int main() {
    struct Sample { S_00e4af60_class value; unsigned sentinel; } sample;
    std::memset(&sample, 0x55, sizeof sample);
    auto& value = sample.value;
    assert(value.InitializeFields_00e4af60() == &value);
    assert(value.unk00 == &DAT_010ec1fc && value.unk06 == 1 && !value.name.tagged);
    assert(value.unk04 == 0x5555 && value.unk10 == 0x55555555);
    unsigned char before[20];
    std::memcpy(before, &value, sizeof before);
    alignas(4) const char borrowed[] = "borrowed";
    FnvHkTagged::store(&value.name, reinterpret_cast<unsigned>(borrowed));
    assert(value.ForwardCall_00e4af50("alpha") == &value.name);
    auto* p = FnvHkTagged::read(&value.name);
    assert(!std::strcmp(p,"alpha") && copies == 1 && !frees);
    assert(value.ForwardCall_00e4af50(p) == &value.name && copies == 1 && !frees);
    value.ForwardCall_00e4af50("beta");
    assert(!std::strcmp(FnvHkTagged::read(&value.name),"beta") && copies == 2 && frees == 1);
    assert(value.ForwardCall_00e4af50(nullptr) == &value.name);
    assert(!value.name.tagged && frees == 2);
    assert(!std::memcmp(before, &value, sizeof before) && sample.sentinel == 0x55555555);
}
'''
    with TemporaryDirectory(prefix='tagged-slot-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(tree / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'tagged assignment, return value, ownership and guards passed')


if __name__ == '__main__':
    import sys
    run(Path(sys.argv[1]).resolve())
