#include "fnv_win32_hk_snapshot_config.h"
#include "fnv_win32_hk_config_copy.h"
#include "fnv_setting_globals.h"

extern int DAT_011afe5c;
namespace {
class GameWorldConfig final : public SnapshotConfig {
public:
    GameWorldConfig();
};

// @fnv 0x00c681c0
GameWorldConfig::GameWorldConfig()
{
    m_mtPostponeAndSortBroadPhaseBorderCallbacks = false;
    m_collisionTolerance = .1f;
    m_contactRestingVelocity = 3.40282e38f;
    m_gravity.y = 0.f;
    m_gravity.z = -9.81f * 10.f;
    m_simulationType = static_cast<hkInt8>(DAT_011afe5c);
    m_shouldActivateOnRigidBodyTransformChange = false;
    m_broadPhaseBorderBehaviour = 3;
    m_expectedMinPsiDeltaTime = g_01267b34.uValue.f;
}
static_assert(sizeof(GameWorldConfig) == 0xf0 && alignof(GameWorldConfig) == 16);
static_assert(offsetof(Setting, uValue) == 4);
}

hkpWorldCinfo* FnvWorld::createGameConfig()
{
    return new GameWorldConfig;
}
