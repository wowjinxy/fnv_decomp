"""Win32 plane helper for the E2D440 collision hull."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import HULL


def run():
    src = source(HULL + '.cpp')
    start = src.index('typedef union __declspec(intrin_type)')
    stop = src.index('struct InitEntry {', start)
    code = '#include <cassert>\n#include <cstddef>\n' + src[start:stop]
    code += r'''
float DAT_01011d78=0.f, DAT_01017718=3.f, DAT_01016248=0.5f;
static_assert(sizeof(Face)==0x50 && offsetof(Face,distance)==0x40);
static_assert(sizeof(Vertex)==0x40 && sizeof(Edge)==16);
void check(Vertex& a, Vertex& b, Vertex& c, float sign) {
    Face f{};
    f.edges[0].vertex=&a;
    f.edges[1].vertex=&b;
    f.edges[2].vertex=&c;
    f.flags=71;
    f.distance=99;
    assert(f.ComputePlane()==&a);
    assert(f.normal.m128_f32[0]==0 && f.normal.m128_f32[1]==0);
    float z=f.normal.m128_f32[2];
    assert(z>=sign-1e-6f && z<=sign+1e-6f);
    assert(f.distance==z*4.f && f.flags==71);
    assert(f.edges[0].vertex==&a && f.edges[1].vertex==&b && f.edges[2].vertex==&c);
}
int main() {
    Vertex a{}, b{}, c{};
    a.position.m128_f32[2]=b.position.m128_f32[2]=c.position.m128_f32[2]=4;
    b.position.m128_f32[0]=2;
    c.position.m128_f32[1]=3;
    check(a,b,c,1);
    check(a,c,b,-1);
    check(a,b,b,0);
    check(a,a,a,0);
    c.position.m128_f32[1]=0;
    c.position.m128_f32[0]=9;
    check(a,b,c,0);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-plane-') as tmp:
        cpp = Path(tmp) / 'plane.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: hull plane winding, distance and degeneracies passed')


if __name__ == '__main__':
    run()
