#pragma once
#include "fnv_win32_hk_ptr_lookup.h"

// Three words at HavokError +14. The default handler instead embeds
// the bare map at +08 and passes the allocator explicitly.
struct FnvHkKeyMap : FUN_00cb18f0_t {
    explicit FnvHkKeyMap(int count);
    ~FnvHkKeyMap();
    void reserve(int count);
    void put(int key, int value);
};
struct FnvHkErrorKeys : FnvHkKeyMap {
    FnvHkErrorKeys();
    ~FnvHkErrorKeys();
    void disable(int key, int value);
    int get(int key, int fallback);
    void enable(int key);
    void reset();
};
static_assert(sizeof(FnvHkErrorKeys) == 12);
