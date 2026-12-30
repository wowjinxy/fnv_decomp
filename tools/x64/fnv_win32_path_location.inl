#include <cstddef>

static_assert(offsetof(PathingLocation, Location) == 4 && sizeof(NiPoint3) == 12);
static_assert(offsetof(PathingLocation, pCell) == 0x18 && offsetof(PathingLocation, pWorldSpace) == 0x1C);
static_assert(offsetof(PathingLocation, iCellKey) == 0x20);

// 005C3420 returns a copy through the caller's 12-byte result buffer.
// The explicit specializations are confined to the verified NiPoint3
// instantiations: some other units use private point layouts.
NiPoint3 PathingLocation::GetLocation() const { return Location; }
NiPoint3 PathingLocation::GetLocation() { return Location; }
NiPoint3 PathingLocation::GetPoint() const { return Location; }
NiPoint3 PathingLocation::FUN_005c3420() const { return Location; }
template<> NiPoint3 PathingLocation::GetLocation<NiPoint3>() const { return Location; }
template<> NiPoint3 PathingLocation::GetPoint<NiPoint3>() const { return Location; }
template<> NiPoint3 PathingLocation::FUN_005c3420<NiPoint3>() const { return Location; }

// 00441110 is a field read. Only 006DD4F0 does the cell-key lookup.
TESWorldSpace* PathingLocation::GetWorldspaceSimple() { return pWorldSpace; }
TESWorldSpace* PathingLocation::GetParentWorldspace() { return pWorldSpace; }
TESWorldSpace* PathingLocation::FUN_00441110() const { return pWorldSpace; }
