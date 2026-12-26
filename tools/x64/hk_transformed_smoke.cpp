#include <cassert>
#include <cstring>
#include "transform.inl"

int main()
{
    Node nodes[5]{};
    alignas(16) hkVector4 source[11]{}, motion[44];
    Entry root{nodes, 123, source, nullptr}, bodies[5]{};
    unsigned char flags[] = {0x59, 0, 0x69};
    // The packet type's default constructor does not initialize its lanes.
    memset(nodes, 0, sizeof(nodes));
    memset(source, 0, sizeof(source));
    auto run = [&]() {
        return hkAgentMachine_processTransformedShapes(
            reinterpret_cast<const hkpCdBody*>(&root), reinterpret_cast<hkpCdBody*>(bodies),
            reinterpret_cast<hkMotionState*>(motion), 4, &flags[1]);
    };
    memset(motion, 0x55, sizeof(motion));
    assert(run() == reinterpret_cast<const hkpCdBody*>(&root));
    assert(flags[1] == 0 && !bodies[0].parent);

    source[0].x = source[1].y = source[2].z = 1;
    source[3].x = 10;
    source[4].y = 11;
    source[5].z = 12;
    source[6].w = source[7].w = 1;
    source[8].x = 9;
    source[9].y = 6;
    source[10].x = 7;
    for (int i = 0; i < 4; ++i) {
        auto& n = nodes[i];
        n.type = 15;
        n.next = &nodes[i+1];
        n.rows.c0.x = n.rows.c1.y = n.rows.c2.z = n.v20.w = 1;
        n.rows.c3.x = 2;
    }
    assert(run() == reinterpret_cast<const hkpCdBody*>(&bodies[3]));
    assert(flags[0] == 0x59 && flags[1] == 8 && flags[2] == 0x69);
    for (int i = 0; i < 4; ++i) {
        auto& child = bodies[i];
        assert(child.node == &nodes[i+1] && child.unk4 == 0);
        assert(child.parent == (i ? &bodies[i-1] : &root));
        auto m = child.data;
        assert(m == motion + 11*i && m[3].x == 12 + 2*i);
        assert(m[4].y == 11 && m[5].z == 12 && m[6].w == 1 && m[7].w == 1);
        assert(m[8].x == 7 - 2*i && m[9].y == 6 && m[10].x == 7);
        for (int k = 4; k < 16; ++k)
            assert(reinterpret_cast<const unsigned char*>(&m[10])[k] == 0x55);
    }
    assert(!bodies[4].parent && root.unk4 == 123 && source[3].x == 10);
    // A half turn around X in the parent followed by a half turn around
    // Y in the child. The reversed quaternion product would yield -Z.
    nodes[1].type = 0;
    source[1].y = source[2].z = -1;
    source[6].w = source[7].w = 0;
    source[6].x = source[7].x = 1;
    nodes[0].v20.w = 0;
    nodes[0].v20.y = 1;
    nodes[0].rows.c0.x = nodes[0].rows.c2.z = -1;
    nodes[0].rows.c3.y = 3;
    assert(run() == reinterpret_cast<const hkpCdBody*>(&bodies[0]));
    assert(motion[0].x == -1 && motion[1].y == -1 && motion[2].z == 1);
    assert(motion[3].x == 12 && motion[3].y == -3);
    assert(motion[6].z == 1 && motion[7].z == 1 && motion[6].w == 0 && motion[7].w == 0);
    assert(motion[8].x == -7 && motion[8].y == -3);
    nodes[0].type = 0;
    assert(run() == reinterpret_cast<const hkpCdBody*>(&root) && flags[1] == 8);
}
