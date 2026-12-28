"""Exercise the generated Win32 contact collector and sized release."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_collector_owners import OWNER, JOB, CAST
from x86_cast_delete import RAY
from x86_curve_owners import definition


def run():
    owner, job, cast = map(source, (OWNER, JOB, CAST))
    ray = source(RAY)
    text = r'''
#include <cassert>
#include <cstring>
#include "hkpFixedBufferCdPointCollector.h"
class RootContactPoint { public: int value; };
void hkpFixedBufferCdPointCollector::AddCdPoint(const ContactPointPair&) { assert(false); }
static void* expected;
static int bytesExpected;
static int freed;
struct TestRouter {
    TestRouter& heap() { return *this; }
    void blockFree(void* ptr, int bytes) {
        assert(ptr==expected && bytes==bytesExpected && !freed);
        ++freed;
        ::operator delete(ptr);
    }
};
TestRouter* hkMemoryRouter_getInstance() {
    static TestRouter router;
    return &router;
}
'''
    for prefix in ('void hkpCdPointCollector::reset(', 'hkpCdPointCollector::hkpCdPointCollector(',
                   'hkpCdPointCollector::~hkpCdPointCollector(',
                   '__forceinline hkpFixedBufferCdPointCollector::hkpFixedBufferCdPointCollector('):
        text += definition(owner, prefix) + '\n'
    text += definition(job, '__forceinline hkpFixedBufferCdPointCollector::~hkpFixedBufferCdPointCollector(') + '\n'
    ctor = 'FUN_00df71d0::FUN_00df71d0()'
    text += cast[cast.index('struct S_00df71d0_B0\n'):cast.index(ctor)] + definition(cast, ctor)
    text += '\n' + ray[ray.index('namespace fnv_00df9470 {'):ray.index('}  // namespace fnv_00df9470')+1]
    text += r'''
template <class Base> __declspec(noinline) void releaseVia(Base* entry) { delete entry; }
template <class Owner, class Base> void checkFree(int offset, int size) {
    freed=0;
    auto* obj=new Owner;
    expected=obj;
    bytesExpected=size;
    auto* entry=static_cast<Base*>(obj);
    assert(reinterpret_cast<char*>(entry)-reinterpret_cast<char*>(obj)==offset);
    releaseVia(entry);
    assert(freed==1);
}
unsigned distanceBits(const hkpCdPointCollector& c) {
    unsigned bits;
    std::memcpy(&bits, &c.m_earlyOutDistance, sizeof(bits));
    return bits;
}
int main() {
    RootContactPoint points[2]={{17},{31}};
    for (int n=0; n<=2; ++n) {
        auto* start=n ? points : nullptr;
        hkpFixedBufferCdPointCollector c(start,n);
        assert(distanceBits(c)==0x7f7fffee);
        assert(c.m_pointsArrayBase==start && c.m_nextFreePoint==start);
        assert(c.m_capacity==n && !c.m_numPoints);
        c.m_earlyOutDistance=-1;
        if (n) { ++c.m_nextFreePoint; ++c.m_numPoints; }
        static_cast<hkpCdPointCollector&>(c).reset();
        assert(distanceBits(c)==0x7f7fffee);
        assert(c.m_pointsArrayBase==start && c.m_nextFreePoint==(n ? points+1 : nullptr));
        assert(c.m_capacity==n && c.m_numPoints==(n!=0));
    }
    assert(points[0].value==17 && points[1].value==31 && !freed);
    checkFree<FUN_00df71d0,S_00df71d0_B0>(0,0x90);
    checkFree<FUN_00df71d0,S_00df71d0_B1>(4,0x90);
    checkFree<FUN_00df71d0,S_00df71d0_B2>(8,0x90);
    checkFree<FUN_00df71d0,S_00df71d0_B3>(12,0x90);
    using namespace fnv_00df9470;
    checkFree<MultiBaseOwner,BaseA>(0,0x80);
    checkFree<MultiBaseOwner,BaseB>(4,0x80);
    checkFree<MultiBaseOwner,BaseC>(8,0x80);
    checkFree<MultiBaseOwner,BaseD>(12,0x80);
    for (unsigned flags=0; flags<4; ++flags) {
        freed=0;
        auto* owner=new MultiBaseOwner;
        expected=owner;
        auto* result=owner->FUN_00df9470(flags);
        assert(result==expected && freed==(flags&1));
        if (!freed) ::operator delete(expected);
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-collector-') as tmp:
        cpp = Path(tmp) / 'collector.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: point collector and router release passed')


if __name__ == '__main__':
    run()
