// Native versions of the CELL world factories, 00552dc0 and 00554010.
#include "fnv_world_factory.h"
#include "fnv_cell_physics.h"
#include "fnv_setting_globals.h"
#include "fnv_contact_listener.h"
#include "fnv_contact_event.h"
#include "hkMemoryRouter.h"
#include "hkpWorld.h"
#include "fnv_world_config.h"
#include "bhkWorld.h"
#include "AutoMemContext.h"
#include "TESObjectCELL.h"
#include "TESTrapListener.h"
#include "TESWaterListener.h"
#include "BGSAcousticSpaceListener.h"
#include "hkpIslandActivationListener.h"
#include <memory>
#include <stdexcept>

extern int DAT_011afe5c;
float NI2HK_004a3e90(float);
unsigned char TES_QCollisionDisableFlag();
bool bhkWorld_IsHavokDebug() { return g_01267b28.GetBoolValue(); }

void FnvCellPhysics::ClampSeenRadius()
{
    auto& radius = *g_011ca094.Float();
    if (radius > 2048.f)
        radius = 2048.f;
}

namespace {
// 00c90b80 + 00c681c0, followed by the CELL overrides. Do not copy
// an x86 byte blob across the filter pointers in hkpWorldCinfo.
void Configure(hkpWorldCinfo& c, float side)
{
    FnvWorld::CellConfig(c, side, DAT_011afe5c, *g_01267b34.Float());
}

// PC 00c99ff0, three vectors after the native bhkWorld base.
class ExteriorWorld final : public bhkWorld
{
public:
    explicit ExteriorWorld(const hkpWorldCinfo& info) : bhkWorld(info)
    {
        for (unsigned i = 0; i < 3; ++i)
        {
            worldSize.elements[i] = NI2HK_004a3e90(262144.f);
            borderSize.elements[i] = NI2HK_004a3e90(63488.f);
        }
        worldSize.w = borderSize.w = 0.f;
        maximum = info.m_broadPhaseWorldAabb.m_kMaximumCorner;
    }
    hkVector4 worldSize, borderSize, maximum;
};
} // namespace

// Retain the distinct callback receivers. The entity and phantom (or
// island) lists receive different base pointers for the same listener.
class TESWindListener : public bhkEntityListener
{
public:
    void EntityAddedCallback(hkpEntity*) override;
    void EntityRemovedCallback(hkpEntity*) override;
    void EntityDeletionCallback(hkpEntity*) override;
};

class TESArrowTargetListener : public bhkEntityListener
{
public:
    void EntityAddedCallback(hkpEntity*) override;
    void EntityRemovedCallback(hkpEntity*) override;
    void EntityDeletionCallback(hkpEntity*) override;
};

class FOIslandActivationListener : public hkpIslandActivationListener, public hkpEntityListener
{
public:
    void vf01() override;
    void vf02() override;
    void EntityAddedCallback(hkpEntity*) override;
};

TESWaterListener::TESWaterListener(float height)
    : levels(new float[1]{NI2HK_004a3e90(height)}), dimension(1) {}

TESWaterListener::TESWaterListener() : levels(nullptr), dimension(g_011c63cc.GetUInt())
{
    if (!dimension || dimension > SIZE_MAX / sizeof(float) / dimension)
        throw std::length_error("invalid exterior water grid size");
    levels = new float[std::size_t(dimension) * dimension]();
}

namespace {
TESWaterListener* exterior;
FOIslandActivationListener* activation;

#if defined(_M_IX86)
} // namespace

// @fnv 0x0062f3d0
TESWaterListener* TESWaterListener::GetExteriorListener()
{
    if (!exterior)
        exterior = new TESWaterListener;
    return exterior;
}

namespace {
#endif
void InstallListeners(bhkWorld& wrapper, TESObjectCELL* cell)
{
    auto& world = *static_cast<hkpWorld*>(wrapper.phkObject);
    auto& heap = hkMemoryRouter::getInstance().heap();
    auto entity = [&](hkpEntityListener* listener) {
        FnvContact::Append(world.m_entityListeners, listener, heap);
        FnvContact::Append(wrapper.pEntityListenerA, listener, heap);
    };
    if (!cell)
        entity(new TESWindListener);
    bhkTrapListener* trap = new TESTrapListener;
    entity(trap);
    FnvContact::Append(world.m_phantomListeners, static_cast<hkpPhantomListener*>(trap), heap);
    wrapper.pTrapListener = trap;
    if (!cell)
    {
#if defined(_M_IX86)
        auto* water = TESWaterListener::GetExteriorListener();
#else
        if (!exterior)
            exterior = new TESWaterListener;
        auto* water = exterior;
#endif
        entity(water);
        wrapper.pWaterListener = water;
    }
    auto* space = new BGSAcousticSpaceListener;
    entity(space);
    wrapper.pAcousticSpaceListener = space;
    if (cell && cell->HasWater())
    {
        auto* water = new TESWaterListener(cell->GetWaterHeight());
        entity(water);
        wrapper.pWaterListener = water;
    }
    RegisterCollisionListener(&wrapper, FOCollisionListener_GetSingleton());
    entity(new TESArrowTargetListener);

    if (!activation)
        activation = new FOIslandActivationListener;
    FnvContact::Append(world.m_islandActivationListeners, static_cast<hkpIslandActivationListener*>(activation), heap);
    FnvContact::Append(world.m_entityListeners, static_cast<hkpEntityListener*>(activation), heap);
}
} // namespace

void FnvCellPhysics::DetachActivation(bhkWorld* wrapper)
{
    auto* world = wrapper ? static_cast<hkpWorld*>(wrapper->phkObject) : nullptr;
    if (!world || !activation)
        return;
    Detach(world->m_islandActivationListeners, static_cast<hkpIslandActivationListener*>(activation));
    Detach(world->m_entityListeners, static_cast<hkpEntityListener*>(activation));
}

void FnvCellPhysics::DestroyActivation()
{
    delete activation;
    activation = nullptr;
}

void FnvCellPhysics::ClearExteriorWater() { exterior = nullptr; }

void FnvCellPhysics::FinishWorld(bhkWorld* world)
{
    world->vf49();
    world->bEnabled = !TES_QCollisionDisableFlag();
}

bhkWorld* FnvCellPhysics::CreateInterior(TESObjectCELL& cell)
{
    AutoMemContext context(16, true, __FILE__, __LINE__);
    hkpWorldCinfo config;
    Configure(config, InteriorSize);
    auto world = std::make_unique<bhkWorld>(config);
    InstallListeners(*world, &cell);
    NiPoint3 center;
    cell.CalcRefCenterPoint(center);
    world->SetOrigin(center);
    world->SetProcessEnabled(bhkWorld_IsHavokDebug());
    return world.release();
}

bhkWorld* TESObjectCELL_CreateWorld(const NiPoint3& center)
{
    AutoMemContext context(16, true, __FILE__, __LINE__);
    hkpWorldCinfo config;
    Configure(config, NI2HK_004a3e90(147456.f));
    auto world = std::make_unique<ExteriorWorld>(config);
    InstallListeners(*world, nullptr);
    NiPoint3 origin = center;
    origin.z = 0;
    world->SetOrigin(origin);
    FnvCellPhysics::FinishWorld(world.get());
    world->SetProcessEnabled(false);
    return world.release();
}
