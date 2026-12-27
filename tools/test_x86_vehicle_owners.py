"""Exercise the RTM vehicle brake output against the mapped Win32 destructor."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_vehicle_owners import OWNER, VARIANT, SHARED, vehicle_body


def record(text, name):
    start = text.index('struct ' + name + '\n{')
    return text[start:text.index('\n};', start) + 3] + '\n'


LAYOUT = r'''
#include <cstddef>
static_assert(sizeof(FUN_00e39400) == 28);
static_assert(offsetof(FUN_00e39400, m_kSecondRealArray) == 12);
static_assert(offsetof(FUN_00e39400, m_unk18) == 24);
'''

# Capture frees at the allocator boundary, including their order and byte count.
RECORDER = r'''
#include <cassert>
extern void* buffers[2];
extern int sizes[2], count;
struct hkMemoryAllocator {
    void bufFree(void* p, int size) {
        assert(count < 2);
        buffers[count] = p;
        sizes[count++] = size;
    }
};
struct hkMemoryRouter { hkMemoryAllocator* m_heap; };
static hkMemoryAllocator heap;
static hkMemoryRouter router{&heap};
static void* hkMemoryRouter_getInstance() { return &router; }
'''

MAIN = r'''
#include <cassert>
void* buffers[2];
int sizes[2], count;
int main() {
    float first[7], second[3];
    for (int mask = 0; mask < 4; ++mask) {
        count = 0;
        {
            FUN_00e39400 output;
            auto& a = output.m_kFirstRealArray;
            auto& b = output.m_kSecondRealArray;
            a.m_data = first;
            b.m_data = second;
            a.m_iElementCount = b.m_iElementCount = 1;
            a.m_iCapacityState = (mask & 1 ? 0x80000000u : 0x40000000u) | 7;
            b.m_iCapacityState = (mask & 2 ? 0x80000000u : 0x40000000u) | 3;
        }
        int i = 0;
        if (!(mask & 2)) {
            assert(buffers[i] == second && sizes[i] == 3);
            ++i;
        }
        if (!(mask & 1)) {
            assert(buffers[i] == first && sizes[i] == 28);
            ++i;
        }
        assert(count == i);
    }
}
'''


def run():
    owner, variant = source(OWNER), source(VARIANT)
    assert all('// @fnv 0x00e3' + a not in variant for a in SHARED)
    assert '// @fnv 0x00e387e0' in variant
    assert 'VUC_Instance::UpdateVehicleComponents(' in variant
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-vehicle-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(RECORDER + record(owner, 'VUC_RealArray')
            + record(owner, 'FUN_00e39400') + LAYOUT + vehicle_body(owner, '9400'))
        (work / 'caller.cpp').write_text('#include "hkArray.h"\n'
            + record(variant, 'FUN_00e39400') + LAYOUT + MAIN)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), 'owner.cpp', 'caller.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 brake output layout, ownership and release order passed')


if __name__ == '__main__':
    run()
