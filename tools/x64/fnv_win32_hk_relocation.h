#pragma once
#include <cstddef>
#include "fnv_win32_hk_string_map.h"

// E028E0 consumes four {pointer, count, capacity/flags} triples and an
// optional pool. Each caller retains its own element types.
struct FnvHkRelocationFrame {
    struct Lane { void* data; int count; unsigned capacity; } lanes[4];
    FnvHkStringMap* pool;
};
static_assert(sizeof(FnvHkRelocationFrame::Lane) == 12);
static_assert(sizeof(FnvHkRelocationFrame) == 52 && offsetof(FnvHkRelocationFrame, pool) == 48);
void fnvHkInitRelocations(void* frame);
void fnvHkReleaseRelocations(void* frame);
void fnvHkClearPooledStrings(FnvHkStringMap& map);
