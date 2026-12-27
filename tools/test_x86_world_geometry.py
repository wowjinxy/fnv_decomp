"""Smoke test the surviving Win32 geometry and world-query helpers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
import x86_geometry_owners as geometry
import x86_world_owners as world


def program():
    geo = source(geometry.OWNER)
    world_src = source(world.OWNER)
    variant = source(geometry.RTM)
    assert 'Vec4* Hkgeometryutilityfull_UpdateState_00d5bb10(Vec4* result' in variant
    assert all('\n' + sig not in variant for sig in geometry.SHARED)
    rtm = source(world.RTM)
    assert world.BATCH not in rtm and world.DEFAULTS not in rtm
    for addr in ('00c98240', '00c98310', '00c98320', '00c98340'):
        assert 'make_' + addr + '(' not in rtm
        assert 'make_' + addr + '(' in world_src
    return r'''
#include <cassert>
#include <cmath>
#include "Vec4.h"
#include "hkArray.h"
''' + definition(geo, 'struct S_00d5a6b0_Array') + ';\n' + definition(
        geo, geometry.SHARED[2]) + '\n' + definition(
        geo, 'struct S00d5ad60_cls') + ';\n' + definition(
        geo, 'static __declspec(noinline) unsigned char approxEquals(') + '\n' + definition(
        geo, geometry.SHARED[5]) + '\n' + definition(
        world_src, 'struct __declspec(align(16)) S97_Aabb {') + r''';
static int calls;
static S97_Aabb box;
static hkArrayBase<void*> hits;
static int tree;
void __cdecl Object_CollectAABBTreeHits(const void* t, const S97_Aabb* b, void* callback,
        hkArrayBase<void*>* h, void* mask, void* context) {
    assert(t==&tree && b==&box && h==&hits && !callback && !mask && !context);
    ++calls;
}
''' + definition(world_src, world.DEFAULTS) + r'''
int main() {
    CallWithDefaults(nullptr, box, hits);
    assert(!calls);
    CallWithDefaults(&tree, box, hits);
    assert(calls==1);
    Vec4 p[3];
    p[0].x=5; p[0].w=3; p[1].w=-1; p[2].w=7;
    S_00d5a6b0_Array a{p,2};
    SubtractFromW(&a,2);
    assert(p[0].x==5 && p[0].w==1 && p[1].w==-3 && p[2].w==7);
    S00d5ad60_cls v{2};
    float n=1.5f;
    assert(!v.S00d5ad60_call(&n,0.5f));
    assert(v.S00d5ad60_call(&n,0.6f));
}
'''


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-world-geometry-') as tmp:
        work = Path(tmp)
        (work / 'checks.cpp').write_text(program())
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), 'checks.cpp', '/Fe' + str(exe)],
                           cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 AABB forwarding, plane W and threshold passed')


if __name__ == '__main__':
    run()
