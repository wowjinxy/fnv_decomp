#pragma once
#include "PathingPath.h"
#include <cstddef>
#include <type_traits>

class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;

// Both records borrow their game pointers. A space is not a NiPoint3,
// despite sharing a 12-byte stride and a reserve routine in the PC image.
class ParentSpaceNode
{
public:
    bool m_bIsWorldspace;
    TESWorldSpace* m_pContainingWorldspace;
    TESObjectCELL* m_pReferenceCell;
};
class TeleportLink
{
public:
    TESObjectREFR* pPathNodeDoor;
    NiPoint3 m_kDestinationPosition;
};

static_assert(sizeof(ParentSpaceNode) == 12 && offsetof(ParentSpaceNode, m_pContainingWorldspace) == 4);
static_assert(offsetof(ParentSpaceNode, m_pReferenceCell) == 8);
static_assert(sizeof(TeleportLink) == 16 && offsetof(TeleportLink, m_kDestinationPosition) == 4);
static_assert(std::is_trivially_copyable_v<ParentSpaceNode> && std::is_trivially_copyable_v<TeleportLink>);
using PathSpaces = BSSimpleArray<ParentSpaceNode, 1024>;
using PathDoors = BSSimpleArray<TeleportLink, 1024>;
static_assert(offsetof(PathSpaces, pBuffer) == 4 && offsetof(PathSpaces, iSize) == 8);
static_assert(offsetof(PathSpaces, SimpleArrayStorage) == 12 && sizeof(PathSpaces) == 16);
static_assert(offsetof(PathDoors, SimpleArrayStorage) == 12 && sizeof(PathDoors) == 16);

template<> void PathSpaces::SetReservedSize(unsigned int);
template<> void PathDoors::SetReservedSize(unsigned int);
template<> unsigned int PathSpaces::Add(const ParentSpaceNode&);
