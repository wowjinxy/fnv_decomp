"""Exercise native shape-builder lifecycle through the shape dispatch boundary."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shape_builder import STAGING, DEBUG, ENTRY


def run():
    init, debug, entry = map(source, (STAGING, DEBUG, ENTRY))
    check('shape_builder', '\n'.join([
        PREFIX,
        method(init, '// @fnv 0x00ddfb70'),
        init[init.index('FUN_00de10b0_cls::FUN_00de10b0_cls'):init.index('// FUN_00dc1660:')],
        method(init, '// @fnv 0x00ddfbb0'),
        debug[debug.index('// @fnv 0x00de10b0'):debug.index('namespace fnv_00dfed30 {')],
        entry[entry.index('#include <xmmintrin.h>'):],
        MAIN,
    ]))


PREFIX = r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <new>
#include "fnv_win32_shape_dispatch.h"
static void* expectedFree;
static unsigned freed;
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter router; return router; }
    hkMemoryRouter& heap() { return *this; }
    void blockFree(void* p, int bytes) {
        assert(p == expectedFree && bytes == 0x8014 && !freed);
        ++freed;
    }
};
void hkReferencedObject::operator delete(void*) { std::abort(); }
const hkClass* hkReferencedObject::getClassType() const { return nullptr; }
void hkReferencedObject::calcContentStatistics(hkStatisticsCollector*, const hkClass*) const {
    std::abort();
}
'''

MAIN = r'''
struct BaseShape {};
struct Display {};
template<class T> struct Array { T* data; int count, capacity; };
static BaseShape shape;
static Display* slots[8];
static int visits;
static XfResult result{slots,5,int(0x80000008u)};

// Stop at DDFD10. Its shape-specific geometry providers are separate.
void Node::hkpShapeDisplayBuilder_buildShapeDisplay(
    const BaseShape* s, const Transform& t, Array<Display*>& out) {
    assert(s == &shape && !current);
    assert(m_kEnvironment.m_iFirstValue == (visits ? 13 : 8));
    assert(m_kEnvironment.m_iSecondValue == (visits ? 17 : 8));
    assert(!(reinterpret_cast<unsigned>(&t) & 15));
    float lanes[16];
    std::memcpy(lanes, &t, sizeof(lanes));
    for (int i=0; i<16; ++i)
        assert(lanes[i] == float(i == 0 || i == 5 || i == 10));
    assert(static_cast<void*>(&out) == &result && !out.count);
    assert(out.data == slots && out.capacity == int(0x80000008u));
    out.count = 2;
    ++visits;
}

int main() {
    FnvPhysics::buildGeometry(&shape, &result);
    assert(visits == 1 && !freed && result.count == 2);
    FUN_00ddfb80_s memory;
    unsigned short bytes = 0x8014;
    std::memcpy(reinterpret_cast<char*>(&memory) + 4, &bytes, 2);
    FUN_00ddfb70_cls env{13,17};
    auto* p = hkpShapeDisplayBuilder_hkpShapeDisplayBuilder(&memory,0,&env);
    assert(p == &memory && !p->builder.current && p->builder.m_referenceCount == 1);
    assert(p->builder.m_memSizeAndFlags == bytes);
    p->builder.current = &shape;
    reinterpret_cast<Node*>(&p->builder)->hkpShapeDisplayBuilder_buildDisplayGeometries(&shape,&result);
    assert(visits == 2 && result.count == 2 && !freed);
    expectedFree = &memory;
    hkReferencedObject* base = &p->builder;
    delete base;
    assert(freed == 1);
}
'''

if __name__ == '__main__':
    run()
