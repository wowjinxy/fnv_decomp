"""Check Win32 inherited enum indexing and lookup with native generated bodies."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_linear_cast import REGISTER


def run():
    src = source(REGISTER)
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
int hkString_strCmp(const char* a, const char* b) { return strcmp(a,b); }
'''
    code += src[src.index('struct hkListNodeD46E\n'):src.index('// @fnv 0x00d46ee0')]
    code += src[src.index('static_assert(sizeof(hkListNodeD46E)'):src.index('struct MemberD472\n')]
    code += r'''
struct Entry { hkNamedEntryD46E entry; int pad[4]; };
static_assert(sizeof(Entry)==20);
int main() {
    hkEntryListD46E child{};
    hkListNodeD46E parent{}, empty{};
    Entry base[]={{{int("zero")}},{{int("same")}}};
    Entry local[]={{{int("same")}},{{int("three")}}};
    child.m_00=0x1020304;
    assert(!child.FindByName(int("anything")));
    child.m_10=int(local); child.m_iElementCount=2;
    parent.m_10=int(base); parent.m_iElementCount=2;
    empty.m_next=&parent; child.m_next=&empty;
    assert(child.SumListValues()==4);
    assert(child.hkClass_getEnum(0)==int(base));
    assert(child.hkClass_getEnum(1)==int(base+1));
    assert(child.hkClass_getEnum(2)==int(local));
    assert(child.hkClass_getEnum(3)==int(local+1));
    assert(child.FindByName(int("same"))==&base[1].entry);
    assert(child.FindByName(int("three"))==&local[1].entry);
    assert(!child.FindByName(int("missing")));
    assert(child.hkClass_getEnum(-1)==int(local));
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-enums-') as tmp:
        cpp = Path(tmp) / 'enums.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: inherited enum count, indexing and lookup passed')


if __name__ == '__main__':
    run()
