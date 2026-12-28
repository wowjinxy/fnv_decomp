#pragma once

namespace FnvPhysics {
void* createCylinder(const void* top, const void* bottom, float radius, int sides, int heights);
void buildCylinder(void* cylinder);
}
