"""Win32 dual-table pathing array construction, storage and deleting entries."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_avoid_array import ARRAY, ROOT, LIFETIME, DERIVED


def run():
    assert LIFETIME in source(ROOT + '.cpp')
    assert DERIVED == source(ROOT + '_o2_variant.cpp')
    setup = method(source('src/bscore/bssimplearray.h'),
                   'void BSSimpleArray<PathingAvoidNode, 1024>::_InitialSetup(')
    check('avoid_array', r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <new>
#include "PathingAvoidNode.h"
#include "PathingAvoidNodeArray.h"
static void* owner;
static void* buffer;
static int sequence;
void* NiMemObject::operator new(size_t n) {
    assert(!sequence && n == 0x18);
    return owner = malloc(n);
}
void NiMemObject::operator delete(void* p, size_t n) {
    assert(sequence == 12 && p == owner && n == 0x18);
    sequence = 123;
    free(p);
}
NiRefObject::NiRefObject() : m_uiRefCount(0) {
    assert((char*)this == (char*)owner + 0x10);
}
NiRefObject::~NiRefObject() {
    assert(sequence == 1 && (char*)this == (char*)owner + 0x10);
    sequence = 12;
}
void NiRefObject::DeleteThis() { delete this; }
void* FormHeap_Allocate(unsigned n) {
    assert(n == 72 && !buffer);
    return buffer = malloc(n);
}
void* Reallocate(void* p, unsigned n) {
    assert(n == 108 && p == buffer);
    return buffer = realloc(p, n);
}
void FormHeapFreeAndLog_00401030(void* p) {
    assert(!sequence && p == buffer);
    sequence = 1;
    free(p);
    buffer = nullptr;
}
''' + 'template<> ' + setup + '\n' + LIFETIME + DERIVED + r'''
// Neither the zero-sized constructor nor the reserve-only setup creates items.
template<> void AvoidStorage::InitializeItems(PathingAvoidNode*, unsigned) { abort(); }

template<class T> void exercise(unsigned flags) {
    sequence = 0;
    auto* a = new T;
    assert(!a->pBuffer && !a->iSize && !a->SimpleArrayStorage && !a->m_uiRefCount);
    a->_InitialSetup(2,0);
    assert(a->SimpleArrayStorage == 2 && a->pBuffer == buffer);
    a->pBuffer = a->_Reallocate(a->pBuffer,3);
    a->SimpleArrayStorage = 3;
    a->iSize = 2;
    a->Clear(false);
    assert(!a->iSize && a->pBuffer == buffer && a->SimpleArrayStorage == 3);
    a->iSize = 1;
    auto* ref = static_cast<NiRefObject*>(a);
    using Destroy = void* (__thiscall*)(NiRefObject*,unsigned);
    auto destroy = (*reinterpret_cast<Destroy**>(ref))[0];
    assert(destroy(ref,flags) == owner);
    assert(sequence == ((flags&1) ? 123 : 12));
    if (!(flags&1)) free(owner);
}
int main() {
    for (unsigned i=0;i<4;++i) {
        exercise<AvoidOwner>(i);
        exercise<PathingAvoidNodeArray>(i);
    }
}
''', [ARRAY])


if __name__ == '__main__':
    run()
