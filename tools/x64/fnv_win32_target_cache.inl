// Win32 PC E7CC50..E7CDEB. Borrowed surfaces only: the cache neither owns
// the COM resources nor issues GetRenderTarget queries to reconstruct them.
namespace FnvTargetBinding {
struct Cache {
    IDirect3DSurface9* colors[4]{};  // 0126F580
    IDirect3DSurface9* depth{};      // 0126F590
    unsigned limit{};                // 0126F594
    bool independent{};              // 0126F598
    void Initialize(unsigned count, bool flags) {
        if (!limit) {
            limit = count;
            independent = flags;
        }
    }
    void InvalidatePrimary() {
        colors[0] = nullptr;
        depth = nullptr;
    }
};
Cache bound;

bool SetColor(IDirect3DDevice9* device, unsigned index, IDirect3DSurface9* surface,
              IDirect3DSurface9* multisample)
{
    // E7CD5D is JA, not JAE. Only the four hardware slots have storage.
    if (!surface || index > bound.limit || index >= 4)
        return false;
    auto* selected = multisample ? multisample : surface;
    if (bound.colors[index] != selected) {
        if (FAILED(device->SetRenderTarget(index, selected)))
            return false;
        bound.colors[index] = selected;
    }
    return true;
}

void ClearColor(IDirect3DDevice9* device, unsigned index)
{
    if (index && index < 4 && bound.colors[index]) {
        device->SetRenderTarget(index, nullptr);
        bound.colors[index] = nullptr; // E7CC76: even on driver failure
    }
}

bool ClearDepth(IDirect3DDevice9* device)
{
    if (bound.depth) {
        if (FAILED(device->SetDepthStencilSurface(nullptr)))
            return false;
        bound.depth = nullptr;
    }
    return true;
}
}
