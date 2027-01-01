#pragma once
struct IDirect3DDevice9;

namespace FnvAdditionalDepth {
void ShutdownAll();
void RecreateAll(IDirect3DDevice9* device);

// E73437 calls E69D00 then E69C90 once on the original color target.
// This is not necessarily the windowed desktop format.
constexpr unsigned DisplayFormat(unsigned hint)
{
    switch (hint) {
    case 20: case 23: case 27: return hint;
    case 21: case 22: return 22;
    case 24: case 25: return 24;
    case 26: case 30: return 30;
    default: return 0;
    }
}
}
