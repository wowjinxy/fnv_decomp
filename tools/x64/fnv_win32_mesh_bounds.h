#pragma once
#include <cstddef>
#include <cstring>
#include "fnv_win32_mesh_node.h"

// E11530: shared Win32 prefix for the three caller views. The caller
// supplies a pair of aligned packets; this method returns that buffer.
struct S_00e11530_Owner {
    int prefix[5];
    FnvHavok::MeshPositionNode* head;
    __m128* ProcessEntries_00e11530(__m128* out);
};
static_assert(offsetof(S_00e11530_Owner, head) == 20 && sizeof(S_00e11530_Owner) == 24);
