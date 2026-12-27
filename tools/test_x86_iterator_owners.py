"""Win32 C-linkage iterator dispatch across units, with recorded callees."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_iterator_owners import CTX, OWNER, copies

RECORD = r'''
#include <cassert>
extern int tokens[3];
extern int calls;
char std_Move_cat_unsigned_char(int* a, int* b) {
    assert(*a == 27 && *b == 49);
    return 71;
}
void Object_ProcessEntries_0064e600(int a, int b, int c, char flag) {
    assert(a == 27 && b == 49 && c == 31 && flag == 71);
    ++calls;
}
unsigned char std_Move_cat_unsigned_char(void* a, void* c) {
    assert(*static_cast<void**>(a) == tokens && *static_cast<void**>(c) == tokens + 2);
    return 138;
}
void Object_ProcessAndReturnValue_0064e860(void* a, void* b, void* c,
        unsigned char d, unsigned char e, unsigned char f) {
    assert(a == tokens && b == tokens + 1 && c == tokens + 2);
    assert(d == 203 && e == 138 && f == 0);
    ++calls;
}
'''

MAIN = r'''
#include <cassert>
int tokens[3], calls;
int main() {
    Range_ProcessWithMoveCategory_0064e3f0(27,49,31);
    Object_DispatchIteratorRange_0064e6c0(tokens,tokens+1,tokens+2,203);
    assert(calls == 2);
}
'''


def run():
    owner = source(OWNER)
    ctx = source(CTX)
    assert 'FUN_0065dc90::FUN_0065dc90(' in ctx
    code = list(copies(owner))
    selected = [code[0], code[3]]
    declarations = [body.splitlines()[0] + ';' for body in selected]
    assert all(d in ctx for d in declarations)
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-iterator-') as tmp:
        work = Path(tmp)
        before = owner[:owner.index(selected[1])]
        local = before[before.rindex('\nstruct SpawnedFlagBox'):]
        (work / 'owner.cpp').write_text(RECORD + definition(local, 'struct SpawnedFlagBox')
                                         + ';\n' + '\n'.join(selected))
        (work / 'caller.cpp').write_text('\n'.join(declarations) + MAIN)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            'owner.cpp', 'caller.cpp', '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 iterator dispatch and category flags passed')


if __name__ == '__main__':
    run()
