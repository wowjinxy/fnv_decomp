#pragma once

struct SubdivMesh;
void __cdecl _subdivideRecursive(SubdivMesh*, int index, float radius, float levels);

namespace FnvPhysics {
void* createSphere(const void* centerAndRadius, int sides, int rings);
void buildSphere(void* sphere);
}
