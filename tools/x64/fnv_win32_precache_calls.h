#pragma once

class NiDX9Renderer;
// E74120. Terrain units have their own partial renderer views.
namespace FnvPrecache {
void Perform(NiDX9Renderer*);
}
