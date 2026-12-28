#include "fnv_win32_collision_tables.h"

namespace FnvCollision
{
    Tables tables = {};
    bool initialized = false;
}

// 0109B0E8, also used by the NiCollisionData RTTI initializer.
const char g_0126fab4_arg0[] = "NiCollisionData";
