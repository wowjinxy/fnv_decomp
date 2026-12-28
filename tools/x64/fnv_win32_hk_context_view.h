#pragma once
#include "hkArrayBase.h"
class hkVisualDebugger;
// Non-owning Win32 view. Array storage belongs to the context; CD2690
// releases it after unregistering each world. The owner and deletion
// callbacks enter on different subobjects, not the primary receiver.
#include "hkpPhysicsContextWorldListener.h"
namespace FnvPhysics {
using WorldObserver = hkpPhysicsContextWorldListener;
static_assert(sizeof(WorldObserver) == 4);

struct ProcessView {
    void* table;
    hkVisualDebugger* owner;
    char monitors[0x48];
    void setOwner(hkVisualDebugger*);
};
struct DeletionView {
    void* table;
    void worldDeletedCallback(hkpWorld*);
};
struct ContextView {
    char referenced[8];
    ProcessView process;
    DeletionView deletion;
    void* listeners[4];
    hkArrayBase<hkpWorld*> worlds;
    char configurations[12];
    hkArrayBase<WorldObserver*> observers;

    int findWorld(hkpWorld*) const;
    void addWorldAddedListener(WorldObserver*);
    void removeWorldAddedListener(WorldObserver*);
    void addWorld(hkpWorld*);
    void removeWorld(hkpWorld*);
    void addForInspection(hkpWorld*);
    void removeFromInspection(hkpWorld*);
};
static_assert(offsetof(ContextView, process) == 8 && offsetof(ProcessView, owner) == 4);
static_assert(offsetof(ContextView, deletion) == 0x58);
static_assert(offsetof(ContextView, worlds) == 0x6c);
static_assert(offsetof(ContextView, configurations) == 0x78);
static_assert(offsetof(ContextView, observers) == 0x84 && sizeof(ContextView) == 0x90);
} // namespace FnvPhysics
