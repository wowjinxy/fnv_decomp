#include <xmmintrin.h>
#include "bounds_provider.inl"
#include "random_provider.inl"
#include "edge_provider.inl"

int main()
{
    using Node = FnvHavok::MeshPositionNode;
    alignas(16) Node first{nullptr, {}, {5, -2, 6, -8}};
    alignas(16) Node second{nullptr, {}, {7, -3, 1, 4}};
    alignas(16) Node last{nullptr, {}, {-3, 0, 9, 1}};
    S_00e11530_Owner mesh{{}, &first};
    __m128 packets[2];
    if (mesh.ProcessEntries_00e11530(packets) != packets ||
        std::memcmp(packets, first.position, 16) || std::memcmp(packets + 1, first.position, 16))
        return 1;

    first.next = &second;
    second.next = &last;
    const float expected[] = {-3, -3, 1, -8, 7, 0, 9, 4};
    if (mesh.ProcessEntries_00e11530(packets) != packets ||
        std::memcmp(packets, expected, sizeof(expected)))
        return 2;

    // MINPS/MAXPS select the second operand for equal or unordered inputs.
    first.next = &last;
    const unsigned bits[] = {0x7fc01234, 0, 0x80000000, 0x7fc05678};
    first.position[1] = -0.0f;
    first.position[2] = 0.0f;
    std::memcpy(last.position, bits, 16);
    mesh.ProcessEntries_00e11530(packets);
    if (std::memcmp(packets, bits, 16) || std::memcmp(packets + 1, bits, 16))
        return 3;

    // PC D5C305 initializes both words; DEDC53 advances existing state.
    FUN_00d5d660_cls random{7, 7};
    alignas(16) float sample[4];
    const unsigned firstDraw[] = {0x3e7482f7, 0x3f69dab2, 0x3f1ccc41, 0x3f6d4ea8};
    const unsigned secondDraw[] = {0x3d4a19f9, 0x3f5b14a2, 0x3eb8d30c, 0x3d598609};
    random.NextFloat4(sample);
    if (random.m_i00 != 7 || unsigned(random.m_i04) != 0xed4ea82b ||
        std::memcmp(sample, firstDraw, 16))
        return 4;
    random.NextFloat4(sample);
    if (random.m_i00 != 7 || random.m_i04 != 0x0d98608f ||
        std::memcmp(sample, secondDraw, 16))
        return 5;
    // Float rounding permits 1.0f when the new state is UINT_MAX.
    random.m_i04 = 0x26f5b720;
    random.NextFloat4(sample);
    if (sample[0] != 1.0f || random.m_i00 != 7)
        return 6;
    random.m_i04 = 0x25d60fe5;
    random.NextFloat4(sample);
    if (sample[0] != 0.0f || random.m_i00 != 7)
        return 7;
    auto& storage = FnvHavok::meshEdgeStorage;
    storage = {{123, 2}, 4};
    EdgeNode node, peer;
    for (int i = 0; i != 3; ++i) {
        node.edges[i] = 99;
        registerEdge(&node, i);
        if (node.edges[i] || storage.flags != 5)
            return 8;
    }
    storage.empty = {reinterpret_cast<unsigned>(&peer), 1};
    registerEdge(&node, 2);
    MeshHit hit;
    if (node.edges[2] != reinterpret_cast<unsigned>(&peer) + 1 ||
        peer.edges[1] != reinterpret_cast<unsigned>(&node) + 2 || hit.m_type ||
        hit.m_loc.m_tri != storage.empty.triangle || hit.m_loc.m_uiEdgeIndex != 1)
        return 9;
    return 0;
}
