#pragma once
#include <cstddef>

class hkpWorld;
void __cdecl hkPhysicsCommandMachineProcess(hkpWorld* world, void* bytes, int size);

struct FnvPhysicsCommand {
    unsigned char tag;
    int object, value, extra;
};

struct FnvFixedPhysicsCommands {
    int offset, size, capacity, reserved;
    FnvPhysicsCommand commands[16];
    FnvFixedPhysicsCommands* initialize();
    FnvPhysicsCommand* end() {
        return reinterpret_cast<FnvPhysicsCommand*>(reinterpret_cast<char*>(this) + offset + size);
    }
};
static_assert(sizeof(FnvPhysicsCommand) == 16 && offsetof(FnvPhysicsCommand, object) == 4 &&
              offsetof(FnvPhysicsCommand, value) == 8);
static_assert(offsetof(FnvFixedPhysicsCommands, commands) == 16 && sizeof(FnvFixedPhysicsCommands) == 0x110);
