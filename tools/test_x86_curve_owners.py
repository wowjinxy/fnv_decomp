"""Verify Win32 curve helpers from separate owner and caller translation units."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import OWNER, VARIANTS, copies, definition, VECTORS, KNOTS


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
    assert 'int __cdecl Factorial(int n)' in variant
    global_code = owner.split('namespace fnv_00e57620 {')[0]
    helpers = VECTORS[1:] + KNOTS[3:]
    bodies = '\n'.join(definition(global_code if 'KnotVector::' in sig else owner, sig)
                       for sig in helpers)
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-curves-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(declarations(owner) + '\n' + bodies, encoding='ascii')
        (work / 'caller.cpp').write_text(declarations(variant) + r'''
#include <cassert>
int main() {
    Vec4f vector(1,2,3,4);
    const Vec4f& view = vector;
    for (int i = 0; i < 4; ++i) {
        assert(view[i] == i+1);
        vector[i] = float(i*2);
        assert(view[i] == i*2);
    }
    KnotVector a(1,2,3,4), b(5,6,7,8), c;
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
