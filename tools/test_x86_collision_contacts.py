"""Win32: contact times and swapped normals through E9C950's actual dispatch."""
from textwrap import dedent
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_collision_pairs import DISPATCH, HALF, OWNER


def run():
    dispatcher, half = source(DISPATCH), source(HALF)
    adapter = source('tools/x64/fnv_win32_collision_contacts.inl')
    adapter = dedent(adapter.split('{', 1)[1].rsplit('}', 1)[0])
    slots = [line for line in source(OWNER).splitlines()
             if 'b[' in line and 'reinterpret_cast<PFN>(FnvCollision::Find' in line]
    assert len(slots) == 10
    check('collision_contacts', '\n'.join([
        '#include <cassert>\n#include "fnv_win32_collision_tables.inl"',
        '#include "fnv_win32_collision_pairs.h"',
        dispatcher[dispatcher.index('using FUN_00e9c950_handler'):
                   dispatcher.index('// Looks up a handler in DAT_0126fa98')].replace('();', '() = 0;'),
        method(dispatcher, 'bool __cdecl DispatchPairHandler('),
        method(dispatcher, 'struct FNVItemHolder {') + ';',
        method(dispatcher, 'struct E9EB60_Item\n') + ';',
        method(dispatcher, 'bool __cdecl FnvCollision::FindUnionOther('),
        method(dispatcher, 'bool __cdecl FnvCollision::FindUnionUnion('),
        half[half.index('struct BvPt\n'):half.index('struct SphBV :')],
        FIXTURE,
        method(half, '__forceinline bool SweepContact('),
        method(half, 'bool NiHalfSpaceBV_HalfSpaceSphereFindIntersect('),
        'namespace FnvCollision {', method(adapter, 'bool __cdecl FindHalfSphere('), '}',
        'void setup(FnvCollision::Callback* b) { using PFN = FnvCollision::Callback;',
        *[line for line in slots if 'FindUnion' in line or 'FindHalfSphere' in line],
        '}', TEST,
    ]))


FIXTURE = r'''
struct NiBoundingVolume : FUN_00e9c950_cls_key {
    void Slot0() override { assert(false); }
    void Slot1() override { assert(false); }
    void Slot2() override { assert(false); }
};
struct NiPlane { BvPt normal; float m_fConstant; };
template<class T> const T& PlaneNormal(const NiPlane& p) { return p.normal; }
struct NiSphere { BvPt center; float m_fRadius; };
struct NiHalfSpaceBV : NiBoundingVolume {
    NiPlane m_kHalfSpacePlane;
    int Slot3() override { return 5; }
};
struct SphBV : NiBoundingVolume {
    NiSphere m_kBoundingSphere;
    int Slot3() override { return 0; }
};
struct Group : NiBoundingVolume {
    int pad;
    void** items;
    unsigned short capacity, count;
    int other, found;
    int Slot3() override { return 4; }
};
static_assert(sizeof(Group) == sizeof(E9EB60_Item));
static_assert(sizeof(Group) == sizeof(FNVItemHolder));
'''

TEST = r'''
int main()
{
    FnvCollision::Callback entries[36] = {};
    FnvCollision::tables.find = entries;
    setup(entries);
    NiHalfSpaceBV h;
    h.m_kHalfSpacePlane = {BvPt(1,0,0), 0};
    SphBV ball, farBall;
    ball.m_kBoundingSphere = {BvPt(-2,0,0),1};
    farBall.m_kBoundingSphere = {BvPt(-12,0,0),1};
    BvPt moving(1,2,0), rest(0,0,0), point(9,9,9), left(8,0,0), right(7,0,0);
    float time = -1;
    assert(!DispatchPairHandler(.99f, &h, &rest, &ball, &moving, &time, &point, true, &left, &right));
    assert(time == -1 && point.x == 9 && left.x == 8 && right.x == 7);
    assert(DispatchPairHandler(1, &h, &rest, &ball, &moving, &time, &point, false, &left, &right));
    // PC E9D439/E9D448 skips the normal writes but E9D49C still reads
    // the second normal. The contact x is (-2 + 1) + 1 * 7 here.
    assert(time == 1 && point.x == 6 && point.y == 2 && left.x == 8 && right.x == 7);
    assert(DispatchPairHandler(1, &ball, &moving, &h, &rest, &time, &point, false, &left, &right));
    assert(point.x == 7 && left.x == 8 && right.x == 7);
    assert(DispatchPairHandler(1, &h, &rest, &ball, &moving, &time, &point, true, &left, &right));
    assert(point.x == 0 && left.x == -1 && right.x == 1);
    assert(DispatchPairHandler(1, &ball, &moving, &h, &rest, &time, &point, true, &left, &right));
    assert(time == 1 && point.y == 2 && left.x == 1 && right.x == -1);
    Group balls{}, planes{};
    void* children[] = {&farBall, &ball};
    void* bounds[] = {&h};
    balls.items = children; balls.count = 2;
    planes.items = bounds; planes.count = 1;
    balls.found = planes.found = -1;
    assert(DispatchPairHandler(1, &balls, &moving, &planes, &rest, &time, &point, true, &left, &right));
    assert(time == 1 && balls.found == 1 && planes.found == 0);
    balls.found = -1;
    assert(DispatchPairHandler(1, &h, &rest, &balls, &moving, &time, &point, true, &left, &right));
    assert(balls.found == 1 && left.x == -1 && right.x == 1);
}
'''


if __name__ == '__main__':
    run()
