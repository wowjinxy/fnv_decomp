"""Drive the actual Win32 handler destructor with instrumented surrounding services."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_hk_handler import HANDLER


def run():
    cl, env = find_msvc('x86')
    src = unit(HANDLER)
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
static int events[16], count;
static void* released;
static int bytes;
struct hkMemoryAllocator {
    void blockFree(void* p, int size) {
        assert(!released);
        events[count++] = 9;
        released = p;
        bytes = size;
    }
};
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter r; return r; }
    hkMemoryAllocator& heap() { static hkMemoryAllocator h; return h; }
};
struct hkReferencedObject {
    virtual ~hkReferencedObject() { events[count++] = 8; }
    unsigned short m_memSizeAndFlags, refs;
};
template<class T> struct hkArray {
    T* m_data;
    int m_iElementCount, capacity;
};
''' + src[src.index('class hkMapBaseD610\n'):src.index('class hkInnerD611\n')] + r'''
void hkMapBaseD610::ProcessArgument(hkMemoryAllocator&) throw() { events[count++]=6; }
void hkMapBaseD610::Object_DoNothing() throw() { events[count++]=7; }
hkOwnedD610::~hkOwnedD610() throw() {}
struct Child : hkOwnedD610 {
    int n;
    explicit Child(int n) : n(n) {}
    ~Child() { events[count++]=n; }
};
__declspec(noinline) void destroyA(hkInterfaceAD610* a) { delete a; }
__declspec(noinline) void destroyB(hkInterfaceBD610* b) { delete b; }
int main() {
    for (int way=0; way<3; ++way) {
        count=0; released=nullptr; bytes=0;
        void* storage = ::operator new(sizeof(FUN_00d610e0));
        auto* p = ::new (storage) FUN_00d610e0{};
        p->m_memSizeAndFlags=0x8050;
        hkOwnedD610* items[] = {new Child(1), nullptr, new Child(2)};
        p->m_38.m_data=items;
        p->m_38.m_iElementCount=3;
        p->m_14=new Child(3);
        p->m_18=new Child(4);
        p->m_1c=new Child(5);
        hkInterfaceAD610* a=p;
        hkInterfaceBD610* b=p;
        assert((char*)a-(char*)p==8 && (char*)b-(char*)p==12);
        if (way==0) p->~FUN_00d610e0();
        if (way==1) destroyA(a);
        if (way==2) destroyB(b);
        const int order[] = {1,2,3,4,5,6,7,8,8,9};
        assert(count == (way ? 10 : 9) && !std::memcmp(order, events, count*sizeof(int)));
        assert(released == (way ? storage : nullptr) && bytes == (way ? 0x8050 : 0));
        ::operator delete(storage);
    }
}
'''
    with TemporaryDirectory(prefix='hk-handler-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode, str(cpp),
                            '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'handler interface adjustments, member order and sized release passed')


if __name__ == '__main__':
    run()
