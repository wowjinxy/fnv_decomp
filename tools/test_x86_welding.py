"""Exercise the Win32 mesh-welding comparisons and recursive sort."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import DIFFER, WELD, definition


def run():
    src = source(WELD + '.cpp')
    sort = 'hkAlgorithm_quickSortRecursive_struct_hkEntry_class_hkAlgorithm_less_struct_hkEntry'
    code = '#include <cassert>\n#include <cmath>\n#include <cstddef>\n'
    code += src[src.index('struct Record\n{'):src.index('void ' + sort + '(')]
    code += definition(src, 'void ' + sort + '(') + '\n'
    code += definition(src, 'struct S_00ddecf0_Key\n{') + ';\n'
    code += 'const float DAT_01017d00 = 0.001f;\n'
    code += definition(src, DIFFER) + '\n'
    code += r'''
static_assert(sizeof(Record)==12 && offsetof(Record,key)==8);
static_assert(sizeof(S_00ddecf0_Key)==12 && offsetof(S_00ddecf0_Key,b)==8);
static_assert(sizeof(ComparisonResult)==1);
int main() {
    const float eps = DAT_01017d00;
    float samples[] = {-INFINITY,-eps,-0.f,0.f,std::nextafter(eps,0.f),eps,
                       std::nextafter(eps,1.f),INFINITY,NAN};
    for (float x : samples) for (float y : samples) {
        Record a{12,9,x}, b{-8,-3,y};
        assert(bool(Object_CompareField08_00ddcda0(a,b))==(x<y));
        S_00ddecf0_Key c{12,9,x}, d{-8,-3,y};
        assert(bool(AreZDiffering(c,d))==!(std::fabs(x-y)<eps));
    }
    for (unsigned n=1;n<=64;++n) {
        Record keys[64];
        for (unsigned i=0;i<n;++i)
            keys[i]={float(i),-float(i),float((i*17+n)%11)};
        hkAlgorithm_quickSortRecursive_struct_hkEntry_class_hkAlgorithm_less_struct_hkEntry(keys,0,n-1,0);
        bool seen[64]{};
        for (unsigned i=0;i<n;++i) {
            unsigned id=unsigned(keys[i].x);
            assert(id<n && !seen[id] && keys[i].y==-float(id));
            assert(keys[i].key==float((id*17+n)%11));
            if (i) assert(keys[i-1].key<=keys[i].key);
            seen[id]=true;
        }
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-welding-') as tmp:
        cpp = Path(tmp) / 'welding.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: welding comparisons and histogram key sort passed')


if __name__ == '__main__':
    run()
