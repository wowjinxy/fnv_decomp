#pragma once
#include <cstddef>

// DF6850 passes an hkAabb, DF6950 a command starting with the same
// 32 bytes. The cursor advances by one 32-bit primitive ID per hit.
struct QueryObj;
template<class T> class hkArrayBase;
class hkKdTreeCastCollector;
void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative(
    const void* tree, const void* bounds, hkArrayBase<unsigned long>& hits);
void __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative_00d1b9b0(
    const void* tree, const void* bounds, hkKdTreeCastCollector* collector);
int __cdecl hkKdTreeAabbQueryUtils_queryAabbIterative_00d1b930(
    QueryObj* tree, const void* bounds, unsigned** hits, int limit);
