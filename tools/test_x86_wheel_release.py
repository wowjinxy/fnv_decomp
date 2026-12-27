"""Run the E3A360 wheel release and the actual Win32 array teardown."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_staging_owners import E2


# Observe wheel releases and the allocator boundary, without a live vehicle.
FIXTURE = r'''
#include <cassert>
#include <cstdlib>
#include <cstddef>
#include "hkArray.h"
static int released, freed;
static void* expected;
struct hkReferencedObject {
    int index;
    void removeReference() { assert(index==released++ && !freed); }
};
struct hkpTyremarksWheel : hkReferencedObject {};
struct hkMemoryAllocator {
    template<class T> void _bufFree(void*,int);
    void bufFree(void* p,int n) {
        assert(p==expected && released==2 && n==16 && !freed);
        ++freed;
        free(p);
    }
};
struct hkMemoryRouter {
    hkMemoryAllocator allocator;
    hkMemoryAllocator& heap() { return allocator; }
};
hkMemoryRouter* hkMemoryRouter_getInstance() {
    static hkMemoryRouter router;
    return &router;
}
struct hkpTyremarksInfo {
    char prefix[16];
    hkArray<hkpTyremarksWheel*> m_tyremarksWheel;
    ~hkpTyremarksInfo() throw();
};
static_assert(sizeof(hkpTyremarksInfo)==0x1c);
'''
TEST = r'''
int main() {
    hkpTyremarksWheel a{{0}}, b{{1}};
    hkpTyremarksWheel* borrowed[4]={&a,&b};
    for (int own=0;own<2;++own) {
        released=freed=0;
        {
            hkpTyremarksInfo info;
            auto& wheels=info.m_tyremarksWheel;
            wheels.m_data=own ? static_cast<hkpTyremarksWheel**>(malloc(16)) : borrowed;
            expected=wheels.m_data;
            wheels.m_data[0]=&a;
            wheels.m_data[1]=&b;
            wheels.m_iElementCount=2;
            wheels.m_iCapacityState=int(own ? 0x40000004u : 0x80000004u);
        }
        assert(released==2 && freed==own && borrowed[0]==&a && borrowed[1]==&b);
    }
}
'''


def run():
    text = source(E2 + '.cpp')
    free = definition(text, 'template <class T> __forceinline void hkMemoryAllocator::_bufFree(')
    methods = text[text.index('template <class T> __forceinline void destructAll2'):
                   text.index('#include "fnv_win32_hkx_node.inl"')]
    release = definition(text, 'hkpTyremarksInfo::~hkpTyremarksInfo(')
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='wheel-release-') as tmp:
        folder = Path(tmp)
        (folder / 'wheel.cpp').write_text('\n'.join((FIXTURE, free, methods, release, TEST)))
        for mode in ('Od', 'O2'):
            exe = folder / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/std:c++17', '/EHsc', '/' + mode,
                            '/I' + str(ROOT / 'include'), 'wheel.cpp', '/Fe:' + str(exe)],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, check=True, timeout=10)
            release_image(exe)
            print(mode, 'Win32 wheel order, owned size and borrowed storage passed')


if __name__ == '__main__':
    run()
