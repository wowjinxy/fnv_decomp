"""Exercise 006603A0 and the 0x58-byte range copy, including unwinding."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import COPY_RANGE, THROWING_DISPATCH, ITERATORS, definition


def run():
    src = source(ITERATORS + '.cpp')
    code = r'''
#include <cassert>
'''
    code += src[src.index('struct Elem6605\n'):src.index('namespace std6605 {')]
    code += 'namespace std6605 {\n' + definition(src, COPY_RANGE) + '\n}\n'
    code += r'''
Elem6605 in[5], out[5];
int copied, destroyed, fail, step;
void Alloc6605::CopyConstructElement_Thunk(Elem6605* p, const Elem6605& value) {
    assert(step==3 && p==out+copied && &value==in+copied);
    if (copied==fail) throw 42;
    *p=value;
    ++copied;
}
void Alloc6605::ForwardCall_0065ea60(Elem6605* p) {
    assert(destroyed<copied && p==out+destroyed);
    ++destroyed;
}
bool std_Move_cat_unsigned_char(void* a, void* c) {
    assert(step++==0 && *static_cast<void**>(a)==in && *static_cast<void**>(c)==out);
    return true;
}
void* CallWithFlag(void* p) {
    void* value=*static_cast<void**>(p);
    if (step==1) assert(value==in+5 || value==in);
    else assert(step==2 && value==in);
    ++step;
    return value;
}
'''
    code += src[src.index(THROWING_DISPATCH.rstrip() + ';'):src.index('extern "C" int __cdecl ConstructInPlace(')]
    code += definition(src, THROWING_DISPATCH) + r'''
int main() {
    Alloc6605 allocator;
    for(int i=0;i<5;++i) in[i].m_data[87]=char(i+1);
    for(fail=0;fail<=5;++fail) {
        step=copied=destroyed=0;
        try {
            Runtime_ForwardCall_00660230(in,in+5,out,&allocator);
            assert(fail==5 && copied==5 && destroyed==0);
        } catch(int e) {
            assert(e==42 && fail<5 && destroyed==fail && copied==fail);
        }
        for(int i=0;i<copied;++i) assert(out[i].m_data[87]==i+1);
    }
    step=copied=destroyed=0;
    Object_DispatchIteratorRange_006603a0(in,in,out,&allocator);
    assert(!copied && !destroyed && step==3);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-range-') as tmp:
        cpp = Path(tmp) / 'range.cpp'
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
            print(f'Win32 /{opt}: forward copy, empty range, and five failure points passed')


if __name__ == '__main__':
    run()
