"""Exercise the production Win32 converter slot, including reentrant observation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_converter import CONVERTER, DEV, SDM, RENDERER


def run():
    unit = source(CONVERTER)
    assert 'fnv_00a76b60::AssignImageConverter(::CreateDevImageConverter());' in source(RENDERER)
    dev = source(DEV)
    check('converter_allocation', '\n'.join([
        ALLOCATION,
        method(dev, 'NiImageConverter* CreateDevImageConverter()'),
        method(dev, 'void* NiDevImageConverter::DestroyIfFlagged('),
        ALLOCATION_TEST,
    ]))
    assert 'fnv_00a76b30::NiImageConverter__SDMShutdown();' in source(SDM)
    check('converter', '\n'.join([
        SETUP,
        unit[unit.index('NiImageConverter* DAT_011f4a7c ='):unit.index('extern long volatile DAT_011f4400;')],
        method(unit, 'inline void NiRefObject::DecRef()'),
        method(unit, 'inline void NiRefObject::AcquireReference()'),
        unit[unit.index('namespace fnv_00a76b30 {'):unit.index('}  // namespace fnv_00a76b60')+1],
        TEST,
    ]))


ALLOCATION = r'''
#include <cassert>
#include <cstring>
#include <new>
#include "NiMemObject.h"
#include "fnv_win32_converter.h"
class NiImageConverter {};
static unsigned attempts, frees, constructions, cleanups;
static bool fail, unwind;
alignas(16) static unsigned char bytes[0xa00];
class NiDevImageConverter : public NiImageConverter {
public:
    unsigned char known[0x99c];
    void ProcessEntries_00a7aff0() { ++cleanups; }
    void* DestroyIfFlagged(unsigned);
};
void* NiMemObject::operator new(size_t n) {
    assert(n == sizeof(bytes));
    ++attempts;
    return fail ? nullptr : bytes;
}
void NiMemObject::operator delete(void* p, size_t n) {
    assert(n == sizeof(bytes) && p == bytes);
    ++frees;
}
NiDevImageConverter* __fastcall NiDevImageConverter_ctor(NiDevImageConverter* self) {
    assert(static_cast<void*>(self) == bytes);
    ++constructions;
    if (unwind) throw 42;
    return ::new (self) NiDevImageConverter;
}
'''

ALLOCATION_TEST = r'''
int main() {
    memset(bytes, 0x73, sizeof(bytes));
    fail = true;
    assert(!CreateDevImageConverter() && attempts == 1 && !constructions && !frees);
    fail = false;
    unwind = true;
    try { CreateDevImageConverter(); assert(false); }
    catch (int e) { assert(e == 42 && frees == 1 && !cleanups); }
    unwind = false;
    auto* object = static_cast<NiDevImageConverter*>(CreateDevImageConverter());
    assert(object && attempts == 3 && constructions == 2);
    assert(object->DestroyIfFlagged(2) == object && frees == 1 && cleanups == 1);
    assert(object->DestroyIfFlagged(1) == object && frees == 2 && cleanups == 2);
    for (unsigned i = 0x99c; i < sizeof(bytes); ++i) assert(bytes[i] == 0x73);
}
'''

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
