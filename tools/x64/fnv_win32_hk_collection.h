#pragma once
#include "hkArray.h"
class hkpPhysicsSystem;
class hkpWorld;
namespace FnvWorld {
void collectSystems(const hkpWorld*, hkArray<hkpPhysicsSystem*>&);
}
