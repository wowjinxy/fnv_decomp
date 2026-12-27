#pragma once
#include "fnv_win32_hk_stats.h"

class hkOstream;
namespace FnvHkStats {
struct ByType {
    Node total;
    hkArrayBase<Node> parents, children;
    ByType() : total(nullptr, nullptr, 0) {}
};
static_assert(sizeof(ByType) == 0x70 && offsetof(ByType, total) == 0 &&
              offsetof(ByType, parents) == 0x58 && offsetof(ByType, children) == 0x64);
int __cdecl lessBySize(const ByType*, const ByType*);
void __cdecl printByType(hkOstream*, const Node*, float);
}
