#pragma once
#include <cstddef>

struct ObjectLink;
struct Event;
struct EventMeta;

// D02E70 reads only this prefix. Its third argument points at the
// embedded critical section at +100, not the queue at +30.
struct FnvToiSimulation {
    unsigned char prefix[12];
    ObjectLink* owner0c;
    unsigned char state[32];
    Event* items30;
    int count34;
    unsigned capacity38;
    void addToiEventWithCriticalSectionLock(void* output, void* agent, void* lock);
};
static_assert(offsetof(FnvToiSimulation, items30) == 0x30 && sizeof(FnvToiSimulation) == 0x3c);
