"""Probe production Win32 NiObject clone registration under collisions."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    copy = method(source('tools/x64/fnv_native_niobject.inl'), 'void NiObject::CopyMemberData(')
    check('clone_map', r'''
#include <cstring>
#include "archive_clone_map_test.h"
class CloningProcess {
public:
    CloneTestMap* table;
    void* processed;
};
class NiObject {
public:
    unsigned refs = 5;
    void CopyMemberData(NiObject*, CloningProcess&);
};
''' + copy + r'''
int main()
{
    CloneTestTable map;
    NiObject a, b, c;
    CloningProcess context{&map, &c};
    a.CopyMemberData(&b, context);
    assert(map.buckets[1] == &map.entries[0] && !map.entries[0].m_pkNext);
    assert(map.entries[0].m_key == &a && map.entries[0].m_val == &b);
    b.CopyMemberData(&b, context);
    assert(map.buckets[1] == &map.entries[1] && map.entries[1].m_pkNext == &map.entries[0]);
    assert(map.entries[1].m_key == &b && map.entries[1].m_val == &b);
    a.CopyMemberData(&c, context);
    assert(map.entries[0].m_key == &a && map.entries[0].m_val == &c);
    assert(!map.buckets[0] && map.buckets[1] == &map.entries[1]);
    assert(map.entries[1].m_pkNext == &map.entries[0] && !map.entries[0].m_pkNext);
    assert(map.allocated == 2 && map.assigned == 2 && map.m_kItemCount.m_uiCount == 2);
    assert(map.comparisons == 3 && context.processed == &c);
    assert(a.refs == 5 && b.refs == 5 && c.refs == 5);
}
''')


if __name__ == '__main__':
    run()
