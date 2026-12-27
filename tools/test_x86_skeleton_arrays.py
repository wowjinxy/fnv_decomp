"""Win32 skeleton helper ownership, array growth and bucket lifetime."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import COPIES


def run():
    path = 'src/fallout/ai/actor_o2_nood_variant'
    owner = source(path + '.cpp')
    alt = path + '_rtm_variant.cpp'
    other = source(alt)
    for signature in COPIES[alt]:
        assert owner.count(signature) == 1 and signature not in other
    arrays = owner[owner.index('template<class T> struct HkArrayLocalForm'):owner.index('// The shared hkaSkeleton')]
    table = owner[owner.index('struct NiTMapBase_NiAVObject_short {'):owner.index('template<class T> struct PlainPtr')]
    memory = Path(__file__).with_name('x64').joinpath('fnv_native_havok_memory.cpp').read_text()
    reserve = memory[memory.index('namespace {', memory.index('// PC 0x00C908C0')):memory.index('// PC 0x00C90940')]
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <new>
#include "hkArray.h"
int live, bytes, bones, clears, maps;
class hkMemoryAllocator {
public:
    void* bufAlloc(int& n) { ++live; bytes=n; return malloc(n); }
    void* bufRealloc(void* p,int old,int& n) {
        assert(old==bytes); bytes=n; return realloc(p,n);
    }
    void blockFree(void* p,int n) { assert(n==bytes); --live; free(p); }
} heap;
hkMemoryAllocator* HeapAllocator() { return &heap; }
struct Bone { int a,b; Bone(){++bones;} ~Bone(){--bones;} };
struct Transform { float v[12]; };
struct NiAVObject;
template<class K,class V> struct NiTMapItem;
void* _NiMalloc_00aa1070(unsigned n) {
    assert(n==148 && !maps); ++maps; return memset(malloc(n),0xcc,n);
}
void _NiFree_00aa10f0(void* p) { assert(maps==1 && clears==2); --maps; free(p); }
#define _fnv_zlib_memset memset
''' + reserve + arrays + table + r'''
unsigned NiTMapBase_NiAVObject_short::KeyToHashIndex(int k) const { return k%m_uiHashSize; }
void NiTMapBase_NiAVObject_short::RemoveAll() {
    assert(maps==1 && m_uiHashSize==37 && m_uiCount==0);
    for (int i=0;i<37;++i) assert(!m_ppkHashTable[i]);
    ++clears;
}
int main() {
    { BoneRecordMap map; }
    assert(!maps && clears==2);
    {
        HkArrayLocalForm<Bone> a;
        a.setSizeObj(2); assert(bytes==16 && bones==2);
        a.setSizeObj(1); assert(bones==1);
    }
    assert(!bones && !live);
    {
        short indices[]={5,8};
        HkArrayLocalForm<short> a;
        a.m_data=indices; a.m_iCapacityState|=2; a.m_iElementCount=2;
        a.setSizePod(3); assert(bytes==8 && a[1]==8 && a.m_data!=indices);
        a.reserveExactly(7); assert(bytes==14 && a[0]==5 && a.GetLogicalSize()==3);
    }
    {
        HkArrayLocalForm<Transform> a;
        a.setSizePod(2); assert(bytes==96);
    }
    assert(!live);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-skeleton-') as tmp:
        cpp = Path(tmp) / 'arrays.cpp'
        cpp.write_text(code, encoding='latin1')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(Path('include').resolve()), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: skeleton array strides, bone lifetime and map storage passed')


if __name__ == '__main__':
    run()
