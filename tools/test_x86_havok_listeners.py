"""Verify native filter base offsets and the vehicle's borrowed/owned paths."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_havok_listeners import DTOR, FILTER, TREE, VEHICLE, VIEWERS
from x86_constraint_filter import LISTENER, HEADER


def run():
    filt = source(FILTER)
    assert DTOR not in filt and DTOR + ' {}' in source(TREE)
    for path in VIEWERS:
        assert DTOR not in source(path)
    vehicle = source(VEHICLE)
    for alias in ('GetMemoryRouterE39', '_D1A0E0GetMemoryRouter', 'hkMemoryRouter_getInstance'):
        assert alias not in vehicle
    assert HEADER in filt and 'hkpConstraintCollisionFilter::~hkpConstraintCollisionFilter()' in filt
    code = r'''
#include <cassert>
#include "fnv_win32_constraint_filter.h"
'''
    code += r'''
namespace probe {
int releases;
float data[4];
struct hkMemoryAllocator {
    void bufFree(void* p, unsigned bytes) {
        assert(p == data && bytes == sizeof data);
        ++releases;
    }
} allocator;
struct hkMemoryRouter {
    unsigned guard[4];
    hkMemoryAllocator* m_heap;
    static hkMemoryRouter& getInstance() {
        static hkMemoryRouter router{{1,2,3,4}, &allocator};
        return router;
    }
};
''' + definition(vehicle, 'struct VUC_RealArray\n') + ';\n'
    code += definition(vehicle, 'static inline void VUC_ReleaseArray(')
    code += r'''
void check() {
    VUC_RealArray a{data, 3, int(0x80000004u)};
    VUC_ReleaseArray(a);
    assert(!releases && !a.m_data && !a.m_iElementCount && unsigned(a.m_iCapacityState)==0x80000000u);
    VUC_RealArray b{data, 2, 0x40000004};
    VUC_ReleaseArray(b);
    VUC_ReleaseArray(b);
    assert(releases==1 && !b.m_data && !b.m_iElementCount);
    for (unsigned i=0;i<4;++i) assert(hkMemoryRouter::getInstance().guard[i]==i+1);
}
}
int main() {
    // Check compile-time base adjustments only; never read an object.
    auto* p = reinterpret_cast<hkpConstraintCollisionFilter*>(0x10000);
    assert((unsigned)static_cast<hkpCollidableCollidableFilter*>(p)==0x10008);
    assert((unsigned)static_cast<hkpShapeCollectionFilter*>(p)==0x1000c);
    assert((unsigned)static_cast<hkpRayShapeCollectionFilter*>(p)==0x10010);
    assert((unsigned)static_cast<hkpRayCollidableFilter*>(p)==0x10014);
    assert((unsigned)static_cast<hkpConstraintListener*>(p)==0x10040);
    probe::check();
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-filter-') as tmp:
        cpp = Path(tmp) / 'filter.cpp'
        (Path(tmp) / 'hkpConstraintListener.h').write_text(source(LISTENER), encoding='ascii')
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + tmp, '/I' + str(ROOT / 'tools/x64'),
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: filter base offsets and vehicle release passed')


if __name__ == '__main__':
    run()
