"""Win32 collision checks for D6BEC0, D41860 and E5C370."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_transform_owners import GSK, KEYS, QUAT, SPLICE, TREE

PREFIX = r'''
#include "hkArray.h"
#include "hkVector4.h"
#include "hkQuaternion.h"
#include <cassert>
#include <cstring>
#include <float.h>
#include <new>
using hkUint32 = unsigned int;

// Instrument the allocator underneath the native reserve routine.
class hkMemoryAllocator {
public:
    alignas(16) unsigned char storage[16*32];
    int allocated=0, resized=0;
    void* bufAlloc(int& bytes) {
        assert(!allocated && bytes==6*32);
        allocated=bytes;
        return storage;
    }
    void* bufRealloc(void* p, int oldBytes, int& bytes) {
        assert(p==storage && oldBytes==allocated && bytes==13*32);
        resized=bytes;
        return p;
    }
};
static bool cleaned;
static void hkGskManifold_cleanup(void* data, int mgr, int owner) {
    assert(mgr==27 && owner==44);
    auto p=static_cast<unsigned char*>(data);
    assert(p[0]==99);
    p[0]=2; p[1]=3; p[2]=4;
    cleaned=true;
}
'''

TEST = r'''
void delta(const float* v,const float* q) {
    alignas(16) hkQuaternion a,b;
    hkVector4 out;
    memcpy(&a,v,16);
    memcpy(&b,q,16);
    a.UpdateFields_00d6bec0(b,out);
    float dot=0;
    for (int i=0;i<4;++i) dot+=v[i]*q[i];
    float values[4];
    memcpy(values,&out,16);
    for (int i=0;i<3;++i) {
        int j=(i+1)%3,k=(i+2)%3;
        float value=v[j]*q[k]-v[k]*q[j]-q[3]*v[i]+v[3]*q[i];
        assert(values[i]==value*(dot<0?-2:2));
    }
    unsigned sign;
    memcpy(&sign,&values[3],4);
    assert(sign==(dot<0?0x80000000u:0));
    assert(!memcmp(&a,v,16) && !memcmp(&b,q,16));
}
int main() {
    float cases[][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1},{1,2,-3,-4},{2,-4,6,-1}};
    for(auto& a:cases) for(auto& b:cases) delta(a,b);

    unsigned char rec[96]={}, out[]={1,2,3,4};
    rec[12]=99;
    auto end=Object_ProcessAndReturnValue_00d41860((int)out,(int)rec,27,44);
    assert(cleaned && end==(int)(rec+64) && out[2]==0 && out[1]==2 && out[3]==4);

    using E=S_00e5c370_Elem;
    alignas(16) unsigned char buf[3*32], more[12*32];
    for (int i=0;i<3;++i) memset(buf+i*32,i+1,32);
    for (int i=0;i<12;++i) memset(more+i*32,40+i,32);
    hkMemoryAllocator heap;
    hkArrayBase<E> list(reinterpret_cast<E*>(buf),3,3);
    auto insert=reinterpret_cast<const E*>(more);
    list._spliceInto(heap,1,0,insert,2);
    assert(list.getSize()==5 && list.getCapacity()==6 && buf[32]==2 && buf[64]==3);
    unsigned char first[]={1,40,41,2,3};
    for(int i=0;i<5;++i) for(int j=0;j<32;++j) assert(heap.storage[i*32+j]==first[i]);
    list._spliceInto(heap,1,3,insert,0);
    assert(list.getSize()==2 && heap.storage[32]==3 && !heap.resized);
    list._spliceInto(heap,0,1,insert,12);
    assert(list.getSize()==13 && list.getCapacity()==13 && heap.resized==13*32);
    assert(!memcmp(heap.storage,more,sizeof(more)) && heap.storage[12*32]==3);
}
'''


def run():
    tree, keys, quat = (unit(path) for path in (TREE, KEYS, QUAT))
    assert 'hkQuaternion::UpdateFields_00d6bec0(' not in keys
    splice = unit(SPLICE + '.cpp')
    move = unit('src/havok/common/base/memory/util/hkmemutil.cpp')
    reserve = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    mask, = (line for line in tree.splitlines() if line.startswith('alignas(16) extern const hkUint32 DAT_010c44d0'))
    code = PREFIX + '\n'.join([
        mask,
        definition(keys, '__forceinline hkQuaternion::hkQuaternion()'),
        definition(quat, 'void hkQuaternion::UpdateFields_00d6bec0('),
        definition(unit(GSK + '.cpp'), 'extern "C" int __cdecl Object_ProcessAndReturnValue_00d41860(int apOut,'),
        reserve[reserve.index('namespace {\nstruct ArrayHeader'):reserve.index('// PC 0x00C90940')],
        definition(move, 'void __cdecl CopyMemoryBackward(void* apDest'),
        definition(move, 'void __cdecl hkMemUtil_memCpy_00d2caa0('),
        definition(move, 'void __cdecl hkMemUtil_memMove('),
        splice[splice.index('struct __declspec(align(16)) S_00e5c370_Vec'):],
    ])
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='collision-owners-') as folder:
        work = Path(folder)
        (work / 'collision.cpp').write_text(code + TEST, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), 'collision.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'quaternion delta, post-cleanup stride and 32-byte array splice passed')


if __name__ == '__main__':
    run()
