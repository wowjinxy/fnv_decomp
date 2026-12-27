"""Check the actual C40000 Add and RemoveRange methods with recorded callees."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_scene_owners import ADD, REMOVE, OWNER, OB1, VARIANTS, redundant


def range_decl(text):
    start = text.index('struct FUN_00c5bef0_class')
    return text[start:text.index('\n};', start) + 3]


COMMON = r'''
#include <cassert>
#include "NiTArray.h"
class NiRefObject;
template<class T> class NiPointer { public: T* ptr; };
using Item = NiPointer<NiRefObject>;
using Items = NiTArray<Item, NiTNewInterface<Item>>;
static_assert(sizeof(Items) == 16);
extern unsigned int grew, slot;
extern const Item* inserted;
'''

RECORD = r'''
template<> void Items::SetSize(unsigned int n) { grew = n; }
template<> void Items::SetAt(unsigned int i, const Item& v) { slot=i; inserted=&v; }
struct Elem4 { void FUN_008228f0(int); };
struct FUN_0042fb60_shell { void FUN_0042fb60(char*, char*, unsigned int); };
extern unsigned int released, copied;
extern char* first;
void Elem4::FUN_008228f0(int value) {
    assert(!value && reinterpret_cast<char*>(this) == first + 4*released);
    ++released;
}
void FUN_0042fb60_shell::FUN_0042fb60(char* dst, char* src, unsigned int n) {
    assert(dst == first);
    for (unsigned int i=0; i<n*4; ++i) dst[i] = src[i];
    copied = n;
}
'''

CALLER = r'''
unsigned int grew, slot, released, copied;
char* first;
const Item* inserted;
template<> Items::NiTArray(unsigned int capacity, unsigned int step)
    : m_pBase(nullptr), m_usMaxSize(capacity), m_usSize(0), m_usESize(0), m_usGrowBy(step) {}
template<> Items::~NiTArray() {}
int main() {
    Items a(4,3);
    Item item{};
    a.m_usSize=2;
    assert(a.Add(item)==2 && !grew && slot==2 && inserted==&item);
    a.m_usSize=4;
    assert(a.Add(item)==4 && grew==7 && slot==4 && inserted==&item);
    for (unsigned int i=0; i<=6; ++i) {
        for (unsigned int n=0; n<=6-i; ++n) {
            int data[]={1,2,3,4,5,6};
            FUN_00c5bef0_class range{nullptr, reinterpret_cast<char*>(data), 6};
            first=range.m1 + 4*i;
            released=copied=0;
            range.RemoveRange(i,n);
            unsigned int count=(6-i-n<n) ? 6-i-n : n;
            assert(range.m2==6-n && released==n && copied==count);
            for (unsigned int j=0;j<range.m2;++j)
                assert(data[j]==(j>=i && j<i+count ? 7-count+j-i : j+1));
        }
    }
}
'''


def run():
    owner = source(OWNER)
    for path in VARIANTS:
        text = source(path)
        assert all('\n' + sig not in text for sig in redundant(path))
    caller = source(OB1)
    declaration = next(l for l in caller.splitlines() if l.startswith('template <> ' + ADD))
    assert declaration.endswith(';')
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-scene-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(COMMON + range_decl(owner) + RECORD
            + definition(owner, REMOVE) + '\ntemplate <>\n' + definition(owner, ADD))
        (work / 'caller.cpp').write_text(COMMON + range_decl(caller) + '\n' + declaration + CALLER)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), 'owner.cpp', 'caller.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 Add growth and RemoveRange release/tail checks passed')


if __name__ == '__main__':
    run()
