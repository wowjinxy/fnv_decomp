#pragma once

// PC 0044D000 is shared by the task map and the borrowed tree-node map.
// Only the storage initialization is common. No value operations live here.
template<class Owner, class Node>
struct FnvMapWorkerStorage {
    Owner* map;
    Node* volatile* hpNext;
    Node* volatile* hpCurrent;
    Node* volatile* hpPrevious;
    volatile unsigned* previous;
    unsigned current, next;
    Node* retired;
    unsigned retiredCount;

    FnvMapWorkerStorage(Owner* owner, Node** first, Node** second, Node** third)
        : map(owner), hpNext(first), hpCurrent(second), hpPrevious(third),
          previous(nullptr), current(0), next(0), retired(nullptr), retiredCount(0)
    {
    }
};
