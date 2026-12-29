"""Exercise the production Win32 converter slot, including reentrant observation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_converter import CONVERTER, SDM, RENDERER


def run():
    unit = source(CONVERTER)
    assert 'fnv_00a76b60::AssignImageConverter(' in source(RENDERER)
    assert 'fnv_00a76b30::NiImageConverter__SDMShutdown();' in source(SDM)
    check('converter', '\n'.join([
        SETUP,
        unit[unit.index('NiImageConverter* DAT_011f4a7c ='):unit.index('extern long volatile DAT_011f4400;')],
        method(unit, 'inline void NiRefObject::DecRef()'),
        method(unit, 'inline void NiRefObject::AcquireReference()'),
        unit[unit.index('namespace fnv_00a76b30 {'):unit.index('}  // namespace fnv_00a76b60')+1],
        TEST,
    ]))


SETUP = r'''
#include <cassert>
#include "fnv_x64.h"
#include "fnv_win32_converter.h"
#include "NiRefObject.h"

NiRefObject::NiRefObject() : m_uiRefCount(0) {}
NiRefObject::~NiRefObject() {}
void NiRefObject::DeleteThis() { assert(false); }
void NiMemObject::operator delete(void*, size_t) { assert(false); }

// Only the reference base is used. Record final releases without destroying
// stack probes; the callback must still see the outgoing object in its slot.
class NiImageConverter : public NiRefObject {
public:
    static NiImageConverter* GetSharedImageConverter();
    unsigned releases = 0;
    void DeleteThis() override {
        assert(GetSharedImageConverter() == this && !m_uiRefCount);
        ++releases;
    }
};
'''

TEST = r'''
int main() {
    using fnv_00a76b60::AssignImageConverter;
    using fnv_00a76b30::NiImageConverter__SDMShutdown;
    auto get = NiImageConverter::GetSharedImageConverter;
    assert(!get());
    NiImageConverter__SDMShutdown();
    NiImageConverter a, b, other;
    AssignImageConverter(&a);
    AssignImageConverter(&a);
    assert(get() == &a && a.GetRefCount() == 1 && !a.releases);
    AssignImageConverter(&b);
    assert(get() == &b && b.GetRefCount() == 1 && a.releases == 1);
    other.AcquireReference();
    AssignImageConverter(&other);
    assert(b.releases == 1 && other.GetRefCount() == 2);
    AssignImageConverter(nullptr);
    assert(!get() && !other.releases && other.GetRefCount() == 1);
    AssignImageConverter(&other);
    other.DecRef();
    NiImageConverter__SDMShutdown();
    NiImageConverter__SDMShutdown();
    assert(!get() && other.releases == 1 && other.GetRefCount() == 0);
}
'''


if __name__ == '__main__':
    run()
