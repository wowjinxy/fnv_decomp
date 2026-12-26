#pragma once
#include <cstddef>

namespace FnvHavok {
// E1C860, E19BAD and E22D31: the low two bits of an edge ID are
// packed only at bind time. The sentinel itself is two full words.
struct MeshEdgeId {
    unsigned triangle;
    unsigned index;
};
static_assert(sizeof(void*) == 4 && sizeof(MeshEdgeId) == 8);
struct MeshEdgeStorage {
    MeshEdgeId empty;
    unsigned flags;
};
static_assert(offsetof(MeshEdgeStorage, flags) == 8);
extern MeshEdgeStorage meshEdgeStorage; // 0126EBE8 .. 0126EBF3

inline MeshEdgeId emptyMeshEdge() {
    if (!(meshEdgeStorage.flags & 1u)) {
        meshEdgeStorage.flags |= 1u;
        meshEdgeStorage.empty = {};
    }
    return meshEdgeStorage.empty;
}
}
