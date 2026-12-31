"""Win32 face node field copy and 006E5CC0 reference order."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    face = source('src/fallout_shared/facegen/bsfacegenninode.cpp')
    first = face.index('struct FUN_00663c30_shell : NiNode')
    layout = face[first:face.index('// @fnv 0x00663c30', first)]
    copy = method(face, 'void FUN_00663c30_shell::BSFaceGenNiNode_CopyMembers(')
    check('face_node_copy', r'''
#include <cassert>
class CloningProcess {};
static int events;
struct NiNode {
    void CopyMemberData(NiNode*, CloningProcess&) { events = 1; }
};
struct NiRefObject {
    int refs = 1;
    void DecRefCount() { events = events * 10 + 2; --refs; }
    void IncRefCount() { events = events * 10 + 3; ++refs; }
};
''' + layout + copy + r'''
int main() {
    CloningProcess p;
    FUN_00663c30_shell a{}, b{};
    NiRefObject sourceRef, oldRef;
    a.animation = &sourceRef;
    b.animation = &oldRef;
    a.block.values[8] = 37;
    a.value_d4 = 0x41;
    a.value_d7 = 0x80;
    a.value_dc = 3.5f;
    a.value_e1 = 0xfa;
    b.padding_d8[0] = 19;
    a.BSFaceGenNiNode_CopyMembers(nullptr, &p);
    assert(!events);
    a.BSFaceGenNiNode_CopyMembers(&b, &p);
    assert(events == 123 && oldRef.refs == 0 && sourceRef.refs == 2 && b.animation == a.animation);
    assert(b.block.values[8] == 37 && b.value_d4 == 0x41 && b.value_d7 == 0x80);
    assert(b.value_dc == 3.5f && b.value_e1 == 0xfa && b.padding_d8[0] == 19);
    a.BSFaceGenNiNode_CopyMembers(&b, &p);
    assert(events == 1 && sourceRef.refs == 2);
    a.animation = nullptr;
    a.BSFaceGenNiNode_CopyMembers(&b, &p);
    assert(events == 12 && sourceRef.refs == 1 && !b.animation);
}
''')


if __name__ == '__main__':
    run()
