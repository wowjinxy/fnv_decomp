#include "fnv_win32_route.h"
#include "fnv_combat_array.inl"

static_assert(sizeof(PathingPath) == 0x38 && offsetof(PathingPath, Spaces) == 0);
static_assert(offsetof(PathingPath, Doors) == 0x10 && offsetof(PathingPath, Start) == 0x20);
static_assert(offsetof(PathingPath, End) == 0x2C);

// 006F48B0, 006F4930. Empty owned arrays, untouched NiPoint3 coordinates.
// The arrays release only the buffers, doors first. Entries borrow game objects.
PathingPath::PathingPath() = default;
PathingPath::~PathingPath() = default;

// 0044DDC0; 006A7AF0 -> 006A1440. No capacity check or copy.
template<> unsigned int PathSpaces::GetSize() { return iSize; }
template<> ParentSpaceNode& PathSpaces::GetAt(unsigned int i) { return pBuffer[i]; }
