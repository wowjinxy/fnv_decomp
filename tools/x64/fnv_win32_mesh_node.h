#pragma once
#include <cstddef>

namespace FnvHavok {
struct MeshPositionNode {
    MeshPositionNode* next;
    unsigned char padding[12];
    float position[4];
};
static_assert(offsetof(MeshPositionNode, position) == 0x10);
}
