#pragma once

class ActorValueInfo;

// PC 0066EF90 initializes 77 pointers. The CRT owner and its users
// must agree on the entire allocation, not just its first word.
class GlobalObject_0066ef90
{
public:
    ActorValueInfo* values[77];
    GlobalObject_0066ef90();
    ~GlobalObject_0066ef90();
};
static_assert(sizeof(GlobalObject_0066ef90) == 77 * sizeof(void*), "actor value table");
extern GlobalObject_0066ef90 g_011d61c8;
