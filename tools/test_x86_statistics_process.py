"""Win32 statistics-process cleanup through both actual base interfaces."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_statistics_process import UNIT


def run():
    source = unit(UNIT)
    assert 'AdjustDerived' not in source and 'hkMemoryRouter_getInstance' not in source
    section = source[source.index('__forceinline void FreeAudioArray('):
                     source.index('#pragma pack(push, 8)', source.index('struct hkStatisticsProcess :'))]
    # Provide only fixture construction and boundaries. All destructors
    # of the process and arrays, and the operator delete, are production.
    section = section.replace('    ~hkStatisticsProcess() throw() override;',
                              '''    hkStatisticsProcess() : hkProcess(true) {}
    ~hkStatisticsProcess() throw() override;''')
    code = r'''
#include <cassert>
#include <new>
#include "hkProcess.h"
#include "hkReferencedObject.h"
static int order, flags;
static unsigned char* expected;
static char data[32];
static void* targets[3];
int hkStatisticsProcess_m_tag=31;
hkProcess::hkProcess(hkBool) {}
hkProcess::~hkProcess() throw() {}
int hkProcess::GetOperationType() { assert(false); return 0; }
void hkProcess::CollectProcessCommands(hkUint8*&, int&) { assert(false); }
void hkProcess::ExecuteCommand(hkUint8) { assert(false); }
bool hkProcess::isActive() { assert(false); return false; }
void hkProcess::init() { assert(false); }
void hkProcess::step(float) { assert(false); }
void hkReferencedObject::operator delete(void*) { assert(false); }
const hkClass* hkReferencedObject::getClassType() const { assert(false); return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector*, const hkClass*) const { assert(false); }
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void alloc() { assert(false); }
    virtual void blockFree(void* p,int size) {
        assert(p==expected && size==0x8123 && order==3);
        ++order;
    }
    virtual void allocBuffer() { assert(false); }
    virtual void bufFree(void* p, unsigned n) {
        if (p==data+16) assert(order++==0 && n==16);
        else if (p==data) assert(order++==1 && n==8 && !(flags&1));
        else {
            assert(p==targets && n==12);
            if (flags&1) assert(order++==1);
            assert(order++==2);
        }
    }
};
struct hkMemoryRouter {
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator& heap() { return *m_heap; }
    static hkMemoryRouter& getInstance() {
        static hkMemoryAllocator allocator;
        static hkMemoryRouter router{&allocator};
        return router;
    }
};
''' + section + r'''
void hkStatisticsProcess::step(float) { assert(false); }
__declspec(noinline) void dispose(hkProcess* p) { delete p; }
__declspec(noinline) void dispose(hkReferencedObject* p) { delete p; }
int main() {
    alignas(16) unsigned char storage[0x44];
    for (flags=0;flags<6;++flags) {
        order=0;
        expected=storage;
        auto p=::new (storage) hkStatisticsProcess;
        p->m_memSizeAndFlags=0x8123;
        p->m_contexts.m_ppData=targets;
        p->m_contexts.m_uCapacity=0x40000003;
        p->m_infoBuffer.m_pData=data;
        p->m_infoBuffer.m_iCapacity=(flags&1)?0x80000008:8;
        p->m_strBuffer.m_pData=data+16;
        p->m_strBuffer.m_iCapacity=16;
        hkProcess* proc=p;
        assert((unsigned char*)proc==storage+8 && proc->GetOperationType()==31);
        if (flags<2) dispose(proc);
        else if (flags<4) dispose(static_cast<hkReferencedObject*>(p));
        else p->~hkStatisticsProcess();
        assert(order==(flags<4?4:3));
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-statistics-') as folder:
        work = Path(folder)
        (work / 'statistics.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), 'statistics.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'statistics process deletion and borrowed buffers passed')


if __name__ == '__main__':
    run()
