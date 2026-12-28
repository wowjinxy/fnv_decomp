#pragma once

namespace FnvPhysics {
void* createCapsule(const void* a, const void* b, float radius, int sides, int heights);
void* capsuleMesh(void* capsule);
}
