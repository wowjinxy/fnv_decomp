"""Check Win32's real pair dispatcher, union recursion and half-space/sphere test."""
from textwrap import dedent
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_collision_pairs import DISPATCH, HALF, OWNER


def run():
    dispatcher = source(DISPATCH)
    half = source(HALF)
    adapters = dedent(source('tools/x64/fnv_win32_collision_half.inl').split('{', 1)[1].rsplit('}', 1)[0])
    owner = source(OWNER)
    assignments = [line for line in owner.splitlines()
                   if 'a[' in line and 'reinterpret_cast<PFN>(FnvCollision::' in line]
    assert len(assignments) == 15
    check('collision_pairs', '\n'.join([
        '#include <cassert>\n#include <cstddef>\n#include "fnv_win32_collision_tables.inl"',
        '#include "fnv_win32_collision_pairs.h"',
        dispatcher[dispatcher.index('typedef bool (__cdecl *FNV_CondFn_e9c8c0)'):
                   dispatcher.index('// Looks up a function pointer in DAT_0126fa94')].replace('();', '() = 0;'),
        method(dispatcher, 'bool __cdecl NiBoundingVolume_TestIntersect('),
        method(dispatcher, 'struct ItemArrayOwner {') + ';',
        method(dispatcher, 'bool __cdecl NiUnionBV_UnionUnionTestIntersect('),
        method(dispatcher, 'bool __cdecl FnvCollision::UnionUnion('),
        method(half, 'struct D_00e9e980\n') + ';',
        method(half, 'bool __cdecl NiUnionBV_UnionOtherTestIntersect('),
        FIXTURES,
        method(half, 'struct Sphere\n') + ';',
        method(half, 'bool __cdecl NiHalfSpaceBV_HalfSpaceSphereTestIntersect('),
        'namespace FnvCollision {',
        method(adapters, 'bool __cdecl UnionOther('),
        method(adapters, 'bool __cdecl HalfSphere('),
        '}',
        'void setup(FnvCollision::Callback* a) { using PFN = FnvCollision::Callback;',
        *[line for line in assignments if '::Union' in line or '::HalfSphere' in line],
        '}', TEST,
    ]))

FIXTURES = r'''
struct LocalVec3 { float x, y, z; };
struct Plane { float m_kNormal, y, z, m_fConstant; };
struct NiHalfSpaceBV { void* vtable; Plane m_kHalfSpacePlane; };

template<unsigned ID>
struct Indexed : FUN_00e9c8c0_obj
{
    void unk00() override { assert(false); }
    void unk04() override { assert(false); }
    void unk08() override { assert(false); }
    unsigned GetIndex() override { return ID; }
};

struct Ball : Indexed<0> { float x, y, z, radius; };
struct Boundary : Indexed<5> { Plane plane; };
struct Collection : Indexed<4>
{
    int pad;
    void** items;
    unsigned short capacity, count;
    int other, found;
};
static_assert(sizeof(Collection) == sizeof(ItemArrayOwner));
static_assert(sizeof(Collection) == sizeof(D_00e9e980));
static_assert(sizeof(Ball) == 20);
'''

TEST = r'''
int main()
{
    using namespace FnvCollision;
    Callback entries[36] = {};
    tables.test = entries;
    setup(entries);
    Boundary h{};
    h.plane.m_kNormal = 1;
    Ball near{}, far{};
    near.x = -2; far.x = -10;
    near.radius = far.radius = 1;
    LocalVec3 rest{}, velocity{1,0,0};
    assert(!NiBoundingVolume_TestIntersect(.99f, &h, &rest, &near, &velocity));
    assert(NiBoundingVolume_TestIntersect(1, &h, &rest, &near, &velocity));
    assert(NiBoundingVolume_TestIntersect(1, &near, &velocity, &h, &rest));
    assert(!NiBoundingVolume_TestIntersect(1, &near, &rest, &h, &velocity));

    Collection balls{}, planes{};
    void* children[] = {&far, &near};
    void* bounds[] = {&h};
    balls.items = children; balls.count = 2;
    planes.items = bounds; planes.count = 1;
    balls.found = planes.found = -1;
    assert(!NiBoundingVolume_TestIntersect(.99f, &balls, &velocity, &planes, &rest));
    assert(balls.found == -1 && planes.found == -1);
    assert(NiBoundingVolume_TestIntersect(1, &balls, &velocity, &planes, &rest));
    assert(balls.found == 1 && planes.found == 0);
    balls.found = -1;
    assert(NiBoundingVolume_TestIntersect(1, &h, &rest, &balls, &velocity));
    assert(balls.found == 1);
    balls.count = 0;
    assert(!NiBoundingVolume_TestIntersect(1, &balls, &velocity, &h, &rest));
}
'''


if __name__ == '__main__':
    run()
