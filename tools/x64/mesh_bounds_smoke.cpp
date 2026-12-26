#include <xmmintrin.h>
#include "bounds_provider.inl"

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
    return 0;
}
