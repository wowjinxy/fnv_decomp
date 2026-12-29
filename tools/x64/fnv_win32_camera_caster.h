#pragma once

class bhkWorld;
class bhkWorldObject;

namespace FnvCellPhysics {
// The first two words of the camera caster are borrowed here, never assigned.
struct CameraCaster {
    bhkWorldObject* objects[2];
    void Add(bhkWorld*);
};
static_assert(sizeof(CameraCaster) == 8);

// 0056D2C0 / 00621370. Slot 39 accepts the new world, including null.
inline unsigned char SetWorld(bhkWorldObject* object, bhkWorld* world)
{
    using Set = unsigned char (__thiscall*)(bhkWorldObject*, bhkWorld*);
    return object ? (*reinterpret_cast<Set**>(object))[39](object, world) : 0;
}
}

unsigned __cdecl PackBytesBigEndian(unsigned char, unsigned char, unsigned char, unsigned char);
