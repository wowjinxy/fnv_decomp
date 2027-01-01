#pragma once
#include "NiMemObject.h"
#include "NiTPointerListBase.h"
#include "NiTPointerMap.h"

class NiLight;
class NiDynamicEffect;
struct IDirect3DDevice9;
namespace FnvStartup { class DX9RenderState; }

// E73597: device is held; state is borrowed and is destroyed BEFORE
// the manager. The original renderer and the native cache have distinct ABIs.
class NiDX9LightManager : public NiMemObject
{
public:
    class LightEntry;
    struct LightNode { LightNode* next; NiLight* light; };
    struct Effects { unsigned header[3]; LightNode* head; };
    struct Extra { unsigned header[2]; int active; };
    struct Descriptor { unsigned header[6]; unsigned short flags; unsigned short pad; unsigned reserved; Extra** extra; };
    struct Modes { unsigned header[6]; unsigned short flags; };
    using List = NiTPointerListBase<NiTPointerAllocator<unsigned>, void*>;

    static NiDX9LightManager* Create(FnvStartup::DX9RenderState*, IDirect3DDevice9*);
    static NiDX9LightManager* CreateLegacy(void* state, IDirect3DDevice9*);
    ~NiDX9LightManager();
    void InitRenderModes();
    void ApplyRenderModes(void* effects, void* descriptor, const Modes*);
    void UpdateLights(const Effects*);
    void ClearActive();
    void ReleaseLights();
    void PurgeEffect(NiDynamicEffect*);
    void RemoveLight(NiLight*);
    int AllocateBitIndex();

    NiTPointerMap<NiLight*, LightEntry*> entries;
    List active;
    IDirect3DDevice9* device;
    void* state;
    void* invalid;
    void* cached;
    bool oldEnabled;
    bool enabled;
    unsigned kind;
    unsigned mode;
    unsigned m_nextIndex;
    unsigned m_bits[128];

private:
    NiDX9LightManager(void*, IDirect3DDevice9*);
    void SetState(unsigned id, unsigned value);
    void Unlink(NiTListItem<void*>*);
    void RemoveActive(NiLight*);
};
using FnvLights = NiDX9LightManager;
static_assert(sizeof(FnvLights) == 0x23c && offsetof(FnvLights, active) == 0x10);
static_assert(offsetof(FnvLights, device) == 0x1c && offsetof(FnvLights, state) == 0x20);
static_assert(offsetof(FnvLights, enabled) == 0x2d && offsetof(FnvLights, kind) == 0x30);
static_assert(offsetof(FnvLights, m_nextIndex) == 0x38 && offsetof(FnvLights, m_bits) == 0x3c);
static_assert(offsetof(FnvLights::Descriptor, extra) == 0x20 && offsetof(FnvLights::Effects, head) == 0xc);
