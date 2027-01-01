// PC E8BAE0 / E8B630. The manager embeds a map, not a virtual
// manager base. Deleting just the map would lose the light ownership.
#include <d3d9.h>
#include "fnv_win32_light_manager.h"
#include "fnv_win32_light_types.h"
#include "fnv_win32_geometry_maps.inl"
#include "NiTListItem.h"
#include "NiDirectionalLight.h"
#include "NiSpotLight.h"

using LightMapBase = NiTMapBase<NiTPointerAllocator<unsigned>, NiLight*, FnvLights::LightEntry*>;
template<> LightMapBase::NiTMapBase(unsigned n) { initializeGeometryMap(*this, n); }

static_assert(offsetof(NiLight, switchState) == 0x9c && offsetof(NiLight, effectType) == 0x9d);
static_assert(offsetof(NiLight, revID) == 0xa8 && offsetof(NiLight, m_fDimmer) == 0xc4);
static_assert(offsetof(NiLight, m_kAmb) == 0xc8 && offsetof(NiLight, m_pMaterialData) == 0xec);
static_assert(offsetof(NiLight, m_kWorld) + offsetof(NiTransform, m_Translate) == 0x8c);
static_assert(offsetof(NiPointLight, m_afAttenuation) == 0xf0 && offsetof(NiDirectionalLight, m_kDirection) == 0xf0);
static_assert(offsetof(NiSpotLight, m_kWorldDir) == 0xfc && offsetof(NiSpotLight, m_f0110) == 0x110);

class NiDX9LightManager::LightEntry : public NiMemObject
{
public:
    D3DLIGHT9 light;
    unsigned revision;
    unsigned index;
    bool stale, applied;

    // E8B4B0: zero revision is not a special case in the PC comparison.
    LightEntry(NiLight* source, unsigned slot)
        : revision(0), index(slot), stale(false), applied(false)
    {
        UpdateFromSource(source);
    }
    bool UpdateFromSource(NiLight*);
};
using FnvLightEntry = NiDX9LightManager::LightEntry;
static_assert(sizeof(FnvLightEntry) == 0x74 && offsetof(FnvLightEntry, revision) == 0x68);
static_assert(offsetof(FnvLightEntry, index) == 0x6c && offsetof(FnvLightEntry, applied) == 0x71);

// E8B250: only the D3D portion is cleared. FC7580 initializes
// 0126F9C4 to float(sqrt(FLT_MAX)), 5F7FFFFF.
bool FnvLightEntry::UpdateFromSource(NiLight* source)
{
    if (revision == source->revID)
        return false;
    revision = source->revID;
    light = {};
    auto vector = [](const NiPoint3& p) -> D3DVECTOR { return {p.x, p.y, p.z}; };
    if (source->effectType == 3) {
        light.Type = D3DLIGHT_DIRECTIONAL;
        light.Direction = vector(static_cast<NiDirectionalLight*>(source)->m_kDirection);
    } else if (source->effectType == 2 || source->effectType == 4) {
        light.Type = D3DLIGHT_POINT;
        light.Position = vector(source->m_kWorld.m_Translate);
        const auto* coeff = static_cast<NiPointLight*>(source)->m_afAttenuation;
        light.Attenuation0 = coeff[0];
        light.Attenuation1 = coeff[1];
        light.Attenuation2 = coeff[2];
        light.Range = 1.8446742974197924e19f;
        if (source->effectType == 4) {
            const auto* spot = static_cast<NiSpotLight*>(source);
            light.Type = D3DLIGHT_SPOT;
            light.Direction = vector(spot->m_kWorldDir);
            light.Phi = static_cast<float>(spot->m_f0108 * 3.1415927410125732421875 / 90.0);
            light.Falloff = spot->m_f0110;
        }
    }
    auto scaled = [source](const NiColor& c) -> D3DCOLORVALUE {
        float f = source->m_fDimmer;
        return {c.r * f, c.g * f, c.b * f, 1};
    };
    light.Ambient = scaled(source->m_kAmb);
    light.Diffuse = scaled(source->m_kDiff);
    light.Specular = scaled(source->m_kSpec);
    return true;
}

NiDX9LightManager::NiDX9LightManager(void* renderState, IDirect3DDevice9* d)
    : entries(37), active{}, device(d), state(renderState), invalid(reinterpret_cast<void*>(~0u))
{
    device->AddRef();
    m_nextIndex = 0;
    for (auto& word : m_bits)
        word = 0;
    InitRenderModes();
}

NiDX9LightManager* NiDX9LightManager::Create(FnvStartup::DX9RenderState* state, IDirect3DDevice9* device)
{
    return new NiDX9LightManager(state, device);
}

NiDX9LightManager* NiDX9LightManager::CreateLegacy(void* state, IDirect3DDevice9* device)
{
    return new NiDX9LightManager(state, device);
}

// E8B170
void NiDX9LightManager::InitRenderModes()
{
    SetState(D3DRS_AMBIENT, 0);
    SetState(D3DRS_LIGHTING, 0);
    kind = 0;
    enabled = false;
    mode = 0;
    SetState(D3DRS_EMISSIVEMATERIALSOURCE, 0);
    SetState(D3DRS_AMBIENTMATERIALSOURCE, 0);
    SetState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
    oldEnabled = false;
    cached = invalid;
}

void NiDX9LightManager::Unlink(NiTListItem<void*>* node)
{
    if (node->m_pkNext)
        node->m_pkNext->m_pkPrev = node->m_pkPrev;
    else
        active.m_pkTail = node->m_pkPrev;
    if (node->m_pkPrev)
        node->m_pkPrev->m_pkNext = node->m_pkNext;
    else
        active.m_pkHead = node->m_pkNext;
    node->m_element = nullptr;
    active.m_kItemCount.Deallocate(node);
    --active.m_kItemCount.m_uiCount;
}

void NiDX9LightManager::RemoveActive(NiLight* source)
{
    for (auto* node = active.m_pkHead; node; node = node->m_pkNext)
        if (node->m_element == source) {
            Unlink(node);
            return;
        }
}

static FnvLightEntry* entryOf(NiLight* light)
{
    return static_cast<FnvLightEntry*>(light->m_pMaterialData);
}

// E8B740: stale entries leave the active list, but remain in the map.
void NiDX9LightManager::UpdateLights(const Effects* effects)
{
    float r = 0, g = 0, b = 0;
    for (auto* node = active.m_pkHead; node; node = node->m_pkNext)
        entryOf(static_cast<NiLight*>(node->m_element))->stale = true;
    unsigned count = 0;
    for (auto* node = enabled && effects ? effects->head : nullptr; node && count < 8; node = node->next) {
        auto* source = node->light;
        if (!source->switchState || source->m_fDimmer < 0.01f)
            continue;
        if (!source->effectType) {
            double f = source->m_fDimmer;
            r = static_cast<float>(r + source->m_kAmb.r * f);
            g = static_cast<float>(g + source->m_kAmb.g * f);
            b = static_cast<float>(b + source->m_kAmb.b * f);
            continue;
        }
        auto* entry = entryOf(source);
        bool upload = true;
        if (entry) {
            upload = entry->UpdateFromSource(source);
        } else {
            int slot = AllocateBitIndex();
            if (slot < 0)
                continue;
            entry = new LightEntry(source, slot);
            entries.SetAt(source, entry);
            source->m_pMaterialData = entry;
        }
        if (upload)
            device->SetLight(entry->index, &entry->light);
        if (!entry->applied)
            active.AddHead(source);
        entry->stale = false;
        ++count;
    }
    for (auto* node = active.m_pkHead; node;) {
        auto* link = node;
        node = node->m_pkNext;
        auto* entry = entryOf(static_cast<NiLight*>(link->m_element));
        if (entry->stale) {
            device->LightEnable(entry->index, FALSE);
            entry->applied = false;
            Unlink(link);
        }
    }
    for (auto* node = active.m_pkHead; node; node = node->m_pkNext) {
        auto* entry = entryOf(static_cast<NiLight*>(node->m_element));
        if (!entry->stale && !entry->applied) {
            device->LightEnable(entry->index, TRUE);
            entry->applied = true;
        }
    }
    auto component = [](float c) {
        // The PC truncates to a signed qword and clamps its low DWORD unsigned.
        unsigned n = static_cast<unsigned>(static_cast<long long>(c * 255.0));
        return n > 255 ? 255u : n;
    };
    SetState(D3DRS_AMBIENT, D3DCOLOR_ARGB(255, component(r), component(g), component(b)));
}

// E8B560: per-scene reset retains all light entries.
void NiDX9LightManager::ClearActive()
{
    while (auto* node = active.m_pkHead) {
        auto* light = static_cast<NiLight*>(node->m_element);
        Unlink(node);
        auto* entry = entryOf(light);
        device->LightEnable(entry->index, FALSE);
        entry->applied = false;
    }
    cached = invalid;
}

// E71CC0. Only a light can be used as the key of E8BD40.
void NiDX9LightManager::PurgeEffect(NiDynamicEffect* effect)
{
    if (effect)
        if (auto* light = effect->DynamicCast(&FnvLightTypes::Light))
            RemoveLight(static_cast<NiLight*>(light));
}

// E8BD40: the map-only fallback clears the slot but does NOT own the entry.
void NiDX9LightManager::RemoveLight(NiLight* source)
{
    auto* entry = entryOf(source);
    LightEntry* found = nullptr;
    bool mapped = entries.GetAt(source, found);
    if (entry) {
        device->LightEnable(entry->index, FALSE);
        entry->applied = false;
    } else if (!mapped) {
        return;
    }
    entries.RemoveAt(source);
    RemoveActive(source);
    source->m_pMaterialData = nullptr;
    unsigned slot = (entry ? entry : found)->index;
    m_bits[slot >> 5] &= ~(1u << (slot & 31));
    delete entry;
}

// E8BE20: device reset does not free slot bits or reset the cursor.
void NiDX9LightManager::ReleaseLights()
{
    for (void* pos = entries.GetFirstPos(); pos;) {
        NiLight* source;
        LightEntry* entry;
        entries.GetNext(pos, source, entry);
        if (entry) {
            device->LightEnable(entry->index, FALSE);
            entry->applied = false;
            entries.RemoveAt(source);
            RemoveActive(source);
            source->m_pMaterialData = nullptr;
            delete entry;
        }
    }
}

NiDX9LightManager::~NiDX9LightManager()
{
    for (void* pos = entries.GetFirstPos(); pos;) {
        NiLight* source;
        LightEntry* entry;
        entries.GetNext(pos, source, entry);
        entries.RemoveAt(source);
        source->m_pMaterialData = nullptr;
        m_bits[entry->index >> 5] &= ~(1u << (entry->index & 31));
        delete entry;
    }
    while (active.m_pkHead)
        Unlink(active.m_pkHead);
    if (device)
        device->Release();
    device = nullptr;
}
