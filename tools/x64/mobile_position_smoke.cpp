#include <cassert>
#include "PlacedObjectInfo.h"

struct MobileObjectCellAccess {
    bool water;
    bool FUN_004518e0() const { return water; }
};
using TESObjectCELL = MobileObjectCellAccess;
struct MobileObjectWaterPositionHeight { float waterHeight, heightOffset; };
struct MobileObject {
    PlacedObjectInfo data;
    bool swimming;
    float level;
    TESObjectCELL* cell;
    bool IsSwimming_005a2030() const { return swimming; }
    float GetRelevantWaterHeight() const { return level; }
    float GetActorHeight() const { return 8; }
    TESObjectCELL* GetParentCell() { return cell; }
    NiPoint3* GetPos() const;
};

// Test inputs, not production constants.
constexpr double DAT_010241b0 = -100, DAT_01020998 = 1, DAT_0101de30 = .5;
static NiPoint3 DAT_011df7a0[5];
static int DAT_011df880 = 4;
#include "position.inl"

// Call the generated methods with a small fixture. The production units
// separately check the actor/mover offsets and virtual dispatch slot.
struct ActorMover {
    virtual unsigned int GetMoveMode();
    unsigned int GetActorStateFlags();
    unsigned int GetPreferredMoveModeType();
    unsigned int uiPreferredMoveMode, iCachedLastValidMoveMode;
    bool bPathingFailed;
};
struct PlayerMover : ActorMover {
    unsigned int GetMoveMode() override;
    unsigned int GetActorStateFlags();
    unsigned int MoveMode;
};
struct Actor {
    char padding[0x190];
    ActorMover* pActorMover;
    unsigned int GetActorStateFlags();
    unsigned int GetActorStateFlags() const;
};
#include "movement.inl"
#include "fnv_native_actor_move_mode.inl"

static void checkMovement()
{
    Actor actor{};
    const Actor& view = actor;
    assert(!actor.GetActorStateFlags() && !view.GetActorStateFlags());
    ActorMover mover{};
    actor.pActorMover = &mover;
    mover.iCachedLastValidMoveMode = 0x81001234;
    mover.uiPreferredMoveMode = 0xABCDEF12;
    assert(view.GetActorStateFlags() == 0x81001234);
    mover.bPathingFailed = true;
    assert(actor.GetActorStateFlags() == 0xEF00);
    PlayerMover player{};
    actor.pActorMover = &player;
    player.MoveMode = 0x01020304;
    player.bPathingFailed = true;
    assert(actor.GetActorStateFlags() == 0x01020304);
    player.bPathingFailed = false;
    assert(view.GetActorStateFlags() == 0x01020304);
}

int main()
{
    checkMovement();
    MobileObject actor{};
    NiPoint3* raw = &actor.data.Location;
    raw->x = 1; raw->y = 2; raw->z = 3;
    assert(actor.GetPos() == raw);
    actor.swimming = true;
    actor.level = -100;
    assert(actor.GetPos() == raw && DAT_011df880 == 4);
    actor.level = 30;
    assert(actor.GetPos() == DAT_011df7a0 && DAT_011df7a0[0].z == 3);
    TESObjectCELL cell{false};
    actor.cell = &cell;
    assert(actor.GetPos()->z == 3);
    cell.water = true;
    assert(actor.GetPos()->z == 7);
    actor.level = 6;
    assert(actor.GetPos()->z == 5);
    assert(raw->x == 1 && raw->y == 2 && raw->z == 3);
}
