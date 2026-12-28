"""Win32 triangle selection: exercise both dispatchers and real union loops."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_collision_triangles import DISPATCH, CAPSULE, OWNER


def run():
    main, union = source(DISPATCH), source(CAPSULE)
    init = source(OWNER)
    slots = [line for line in init.splitlines() if 'Table' in line and 'UnionTriangle' in line]
    assert len(slots) == 2
    check('collision_triangles', '\n'.join([
        '#include <cassert>\n#include "fnv_win32_collision_tables.inl"',
        '#include "fnv_win32_collision_triangles.h"',
        method(main, 'struct DispatchObj_b4010 {').replace('();', '() = 0;') + ';',
        method(main, 'struct FUN_00e9ca50_Object {').replace('();', '() = 0;') + ';',
        'struct Item9ea;',
        method(main, 'struct Seq9ea\n') + ';', method(union, 'struct MatchList\n') + ';',
        'using DispatchFn_b4010 = FnvCollision::TriTest*;',
        'using FUN_00e9ca50_Entry = FnvCollision::TriFind*;',
        method(main, 'bool __cdecl NiBoundingVolume_TestTriIntersect('),
        method(main, 'bool __cdecl NiBoundingVolume_FindTriIntersect('),
        method(union, 'bool __cdecl FnvCollision::FindUnionTriangle('),
        method(main, 'bool __cdecl FnvCollision::TestUnionTriangle('),
        'using PFN = FnvCollision::Callback;\nvoid setup(PFN* pTableC, PFN* pTableD) {',
        *slots, '}', TEST,
    ]))

TEST = r'''
struct Shape : DispatchObj_b4010 {
    void v0() override { assert(false); }
    void v1() override { assert(false); }
    void v2() override { assert(false); }
    int v3() override { return id; }
    int id;
    void** items;
    unsigned short capacity, count;
    int pad, found;
};
static_assert(sizeof(Shape) == sizeof(Seq9ea));
static_assert(sizeof(Shape) == sizeof(MatchList));

static Shape first, second;
static int tag[8], calls;
static float time;
bool test(float t, void* shape, void* v, void* a, void* b, void* c, void* w)
{
    assert(t == 4 && v == tag && a == tag+1 && b == tag+2 && c == tag+3 && w == tag+4);
    ++calls;
    return shape == &second;
}
bool findContact(float t, void* shape, void* v, void* a, void* b, void* c, void* w,
                 float* output, void* point, bool normals, void* left, void* right)
{
    assert(output == &time && point == tag+5 && normals && left == tag+6 && right == tag+7);
    if (!test(t,shape,v,a,b,c,w)) return false;
    *output = 2;
    return true;
}

int main()
{
    using namespace FnvCollision;
    Callback tests[6] = {}, contacts[6] = {};
    tables.triangleTest = tests;
    tables.triangleFind = contacts;
    setup(tests, contacts);
    tests[1] = reinterpret_cast<PFN>(test);
    contacts[1] = reinterpret_cast<PFN>(findContact);
    Shape group{};
    group.id = 4;
    first.id = second.id = 1;
    void* items[] = {&first, &second, &second};
    group.items = items;
    for (int n=0; n<=3; ++n) {
        group.count = n;
        calls = 0;
        group.found = -1;
        bool match = NiBoundingVolume_TestTriIntersect(4,&group,tag,tag+1,tag+2,tag+3,tag+4);
        assert(match == (n >= 2) && group.found == (match ? 1 : -1));
        assert(calls == (match ? 2 : n));
        calls = 0;
        group.found = -1;
        time = -1;
        assert(NiBoundingVolume_FindTriIntersect(4,&group,tag,tag+1,tag+2,tag+3,tag+4,
                                               &time,tag+5,true,tag+6,tag+7) == match);
        assert(calls == (match ? 2 : n) && group.found == (match ? 1 : -1));
        assert(time == (match ? 2 : -1));
    }
}
'''


if __name__ == '__main__':
    run()
