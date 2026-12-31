"""Exercise the shared Win32 A93C50 entry from a separate switch caller."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    geometry = source('src/gamebryo2.2/corelibs/niconsolerenderer/nidynamicgeometrygroup.cpp')
    switch = source('include/NiSwitchNode.h')
    entry = 'template unsigned NiTArray<unsigned, NiTMallocInterface<unsigned>>::RemoveAt(unsigned);'
    assert geometry.count(entry) == 1 and 'extern ' + entry in switch
    provider = method(geometry, 'template <class T, class TAlloc>\ninline T NiTArray<T, TAlloc>::RemoveAt(')
    header = '#include "NiTMallocInterface.h"\n#include "NiTArray.h"\n'
    check('switch_revision', header + 'extern ' + entry + r'''
#include <cassert>
using Revisions = NiTArray<unsigned, NiTMallocInterface<unsigned>>;
// Supply a fixed backing store to catch out-of-range writes.
static unsigned slots[] = {11, 22, 0, 0, 0xffffffffu, 77};
template<> Revisions::NiTArray(unsigned size, unsigned step)
    : m_pBase(slots), m_usMaxSize(6), m_usSize(5), m_usESize(3), m_usGrowBy(1) {}
template<> Revisions::~NiTArray() {}
int main()
{
    Revisions r;
    assert(!r.RemoveAt(5) && !r.RemoveAt(~0u));
    assert(r.RemoveAt(1) == 22 && !r.RemoveAt(1));
    assert(!slots[1] && r.m_usSize == 5 && r.m_usESize == 2);
    assert(r.RemoveAt(4) == ~0u && !slots[4]);
    assert(r.m_usSize == 4 && r.m_usESize == 1);
    assert(!r.RemoveAt(3) && r.m_usSize == 3 && r.m_usESize == 1);
    assert(slots[0] == 11 && slots[5] == 77 && r.m_usMaxSize == 6);
}
''', companions=[header + provider + '\n' + entry])


if __name__ == '__main__':
    run()
