"""Check the Win32 spline sentinel chain, including constructor unwind."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_spline_tree import BASE, VARIANT


def run():
    base, variant = map(unit, (BASE, VARIANT))
    assert 'FUN_00b3b810_shell::InitNode(' not in variant
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <new>
#include "fnv_win32_spline_tree.h"
static bool trace;
static int bad, allocations, releases;
static void *record[4];
static size_t sizes[4];
void* operator new(size_t n) {
    if (trace && ++allocations == bad) throw std::bad_alloc();
    void *p = malloc(n ? n : 1);
    if (!p) throw std::bad_alloc();
    if (trace) {
        assert(allocations<=3);
        sizes[allocations]=n;
        record[allocations]=p;
        memset(p,0xa5,n);
    }
    return p;
}
void operator delete(void* p) noexcept {
    if (p && trace) {
        assert(p==record[1] || p==record[2]);
        ++releases;
    }
    free(p);
}
struct lessS {};
struct ValT;
'''
    code += variant[variant.index('template <class T> struct TreeAllocatorBase'):
                    variant.index('struct CleanupCursor : TreeConstIterB3B')]
    code += definition(variant, 'NodeB* FUN_00b3b810_shell::AllocateNode(') + '\n'
    for signature in ('NodeB* __cdecl Object_AllocateElementStorage_00b3b540(',
                      'NodeB* FUN_00b3b9d0_shell::ProcessState_00b3b9d0(',
                      'void FUN_00b3b810_shell::InitNode('):
        code += definition(base, signature) + '\n'
    code += r'''
int main() {
    lessS cmp;
    TreeAllocator<ValT> alloc;
    for (bad=0; bad<=2; ++bad) {
        allocations=releases=0;
        trace=true;
        try {
            FUN_00b3b770 tree(cmp, alloc);
            assert(!bad && allocations==2);
            assert(sizes[1]==4 && sizes[2]==48);
            assert(tree.owner==record[1] && tree.owner->container==&tree);
            NodeB *p=tree.f18;
            assert(p==record[2] && tree.f1c==0);
            assert(p->f0==p && p->f4==p && p->f8==p);
            assert(p->color==1 && p->f2d==1);
            for (auto c:p->value) assert(c==0xa5);
            ::operator delete(p);
        } catch (const std::bad_alloc&) {
            assert(bad && allocations==bad);
        }
        trace=false;
        assert(releases==(bad ? bad-1 : 2));
    }
    try {
        ::operator delete(Object_AllocateElementStorage_00b3b540(0xffffffffu/48+1, nullptr));
        assert(false);
    } catch (const std::bad_alloc&) {}
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='spline-tree-') as folder:
        work = Path(folder)
        (work / 'spline.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), 'spline.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'spline sentinel and failed allocation cleanup passed')


if __name__ == '__main__':
    run()
