"""Verify Win32 curve helpers from separate owner and caller translation units."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import OWNER, VARIANTS, copies, definition, VECTORS, KNOTS
from x86_curve_owners import MATH, RTM_MATH, UPDATE, UPDATE_COPY


def declarations(text):
    result = []
    for name in ('Vec4f', 'KnotVector', 'Vertex4'):
        i = text.index('struct ' + name + ' {')
        result.append(text[i:text.index('\n};', i) + 3])
    return '\n'.join(result)


def run():
    owner = source(OWNER)
    for path in VARIANTS:
        variant = source(path)
        for signature in copies(path):
            assert '\n' + signature not in variant, signature
    assert 'KnotVector::UpdateState_00e532b0(' in variant
    assert all('\n' + sig not in variant for sig in RTM_MATH)
    assert UPDATE_COPY not in owner
    assert 'namespace fnv_00e53130 {' in owner
    global_code = owner.split('namespace fnv_00e57620 {')[0]
    helpers = VECTORS[1:] + KNOTS[3:]
    bodies = '\n'.join(definition(global_code if 'KnotVector::' in sig else owner, sig)
                       for sig in helpers)
    bodies += '\n' + definition(owner.partition('namespace fnv_00e53130 {')[0], MATH[0])
    bodies += '\n' + '\n'.join(definition(owner, sig) for sig in MATH[1:])
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-curves-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(declarations(owner) + '\n' + bodies, encoding='ascii')
        (work / 'caller.cpp').write_text(declarations(variant) + '\n' + definition(variant, UPDATE) + r'''
#include <cassert>
int __cdecl Factorial(int);
int __cdecl GetRunLength(int, int, float**);
int __cdecl hkaNURBS_MinIndex(float**, int);
int main() {
    assert(Factorial(-1) == 1 && Factorial(0) == 1 && Factorial(10) == 3628800);
    assert(Factorial(12) == 479001600);
    float knots[] = {9,8,8,8,7,6,5,4,4,3};
    float* p = knots;
    assert(GetRunLength(2,9,&p)==3 && GetRunLength(1,2,&p)==2);
    assert(GetRunLength(0,0,&p)==1 && GetRunLength(9,9,&p)==1);
    assert(hkaNURBS_MinIndex(nullptr,0)==-1);
    const int expected[] = {0,1,1,1,4,5,6,7,7,9};
    for (int i=0; i<10; ++i) assert(hkaNURBS_MinIndex(&p,i+1)==expected[i]);
    Vec4f vector(1,2,3,4);
    const Vec4f& view = vector;
    for (int i = 0; i < 4; ++i) {
        assert(view[i] == i+1);
        vector[i] = float(i*2);
        assert(view[i] == i*2);
    }
    KnotVector a(1,2,3,4), b(5,6,7,8), c;
    KnotVector diff = a.UpdateState_00e532b0(b);
    assert(diff.x==-4 && diff.y==-4 && diff.z==-4 && diff.w==-4);
    assert(a.x==1 && b.w==8);
    assert(&c.FUN_00e53180(a) == &c);
    assert(&c.ComputeValue_00e531a0(b) == &c);
    assert(c.x == 6 && c.y == 8 && c.z == 10 && c.w == 12);
    assert(&c.SubtractFourComponents(b) == &c);
    assert(&c.FUN_00e53200(-4) == &c);
    assert(&c.DivideByScalar(2) == &c);
    assert(c.x == -2 && c.y == -4 && c.z == -6 && c.w == -8);
    KnotVector result = c.ScaleCopy(-0.5f);
    assert(result.x == 1 && result.y == 2 && result.z == 3 && result.w == 4);
    assert(c.w == -8);
    Vertex4 from(1,3,5,7), to;
    assert(to.FUN_00e53180(&from) == &to);
    assert(to.x == 1 && to.y == 3 && to.z == 5 && to.w == 7);
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            'owner.cpp', 'caller.cpp', '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 curve ownership, vector and scalar checks passed')


if __name__ == '__main__':
    run()
