"""Exercise production Win32 slot-36 bodies independently of rendering."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_vertex_counts import GEOMETRY, PARTICLES
from x86_dynamic_triangles import LIST_HEADER, STRIP_HEADER


def run():
    base = definition(source(GEOMETRY), 'unsigned short NiGeometryData::GetVertexCount()')
    cases = []
    for name, path, member in [('Shape', LIST_HEADER, 'm_usActiveVertices'), ('Strip', STRIP_HEADER, 'm_usActiveVertices'),
                               ('Particles', PARTICLES, 'm_usActive')]:
        getter = definition(source(path), '    unsigned short GetVertexCount() override')
        offset = 0x58 if path == LIST_HEADER else 0x50
        cases.append(f'''struct {name} : NiGeometryData {{
    unsigned char rest[{offset} - sizeof(NiGeometryData)] = {{}};
    unsigned short {member} = 456, neighbor = 789;
    {getter}
    void exercise() {{
        for (unsigned value : {{0u, 1u, 0x8001u, 0xffffu}}) {{
            {member} = static_cast<unsigned short>(value);
            verify(this, value);
            assert(neighbor == 789);
        }}
    }}
}};
static_assert(offsetof({name}, {member}) == {offset});''')
    check('vertex_counts', '\n'.join([LAYOUT, base, *cases, TEST]))


LAYOUT = r'''
#include <cassert>
#include <cstddef>
#include <initializer_list>
struct NiGeometryData {
    virtual unsigned short GetVertexCount();
    unsigned refs = 1;
    unsigned short m_usVertices = 123, id = 455;
};
static_assert(offsetof(NiGeometryData, m_usVertices) == 8);
__declspec(noinline) void verify(NiGeometryData* data, unsigned expected) {
    assert(data->GetVertexCount() == expected);
    assert(data->NiGeometryData::GetVertexCount() == 123);
    assert(data->id == 455 && data->refs == 1);
}
'''

TEST = r'''
int main() {
    NiGeometryData base;
    verify(&base, 123);
    Particles().exercise();
    Strip().exercise();
    Shape().exercise();
}
'''

if __name__ == '__main__':
    run()
