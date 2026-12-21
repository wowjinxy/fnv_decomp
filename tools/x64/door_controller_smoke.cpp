// Only supply the player, RTTI cast and inputs here; production Update owns
// the comparison and callback. No test objects enter the game link.
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstring>
#include "BSPlayerDistanceCheckController.h"
#include "NiObjectTypeChecks.h"
#include "NiUpdateData.h"
#include "PlayerCharacter.h"
#include "PlayerGlobals.h"

static_assert(offsetof(PlayerCharacter, doorActivationReference) == 0x688);
static_assert(offsetof(NiAVObject, m_kWorld) + offsetof(NiTransform, m_Translate) == 0x8c);
PlayerCharacter* g_thePlayer;
NiRTTI::NiRTTI(const char* name, const NiRTTI* base) : m_pcName(name), m_pkBaseRTTI(base) {}
const NiRTTI FnvStartup::NiAVObjectRTTI("NiAVObject", nullptr);
NiUpdateData::NiUpdateData() : fTime(0) {}

namespace {
NiPoint3 position;
NiAVObject* expected;
unsigned casts, positions, calls;
bool validTarget;
NiPoint3* __fastcall getPosition(TESObjectREFR* player)
{
    assert(player == g_thePlayer);
    ++positions;
    return &position;
}
void __cdecl onApproach(NiAVObject* node)
{
    assert(node == expected);
    ++calls;
}
}

NiObject* __cdecl NiObject_DynamicCast(const NiRTTI* type, NiObject* object)
{
    assert(type == &FnvStartup::NiAVObjectRTTI);
    assert(object == nullptr || object == expected);
    ++casts;
    return validTarget ? object : nullptr;
}

#include "door_controller_bodies.inl"

int main()
{
    alignas(PlayerCharacter) unsigned char actor[sizeof(PlayerCharacter)]{};
    alignas(NiAVObject) unsigned char node[sizeof(NiAVObject)]{};
    alignas(BSPlayerDistanceCheckController) unsigned char bytes[sizeof(BSPlayerDistanceCheckController)]{};
    void* slots[0x1f4 / 4 + 1]{};
    slots[0x1f4 / 4] = reinterpret_cast<void*>(&getPosition);
    auto table = slots;
    std::memcpy(actor, &table, sizeof(table));
    auto* controller = reinterpret_cast<BSPlayerDistanceCheckController*>(bytes);
    expected = reinterpret_cast<NiAVObject*>(node);
    NiUpdateData update;
    auto tick = [&] { controller->BSPlayerDistanceCheckController::Update(update); };
    controller->m_pkTarget = expected;
    controller->pfnCallback = onApproach;
    controller->fCheckDistance = 6;
    tick(); // no player
    g_thePlayer = reinterpret_cast<PlayerCharacter*>(actor);
    controller->pfnCallback = nullptr;
    tick();
    controller->pfnCallback = onApproach;
    controller->fCheckDistance = -1;
    tick();
    assert(!casts && !positions && !calls);
    controller->fCheckDistance = 6;
    tick(); // wrong target type
    validTarget = true;
    controller->m_pkTarget = nullptr;
    tick();
    assert(casts == 2 && !positions && !calls);
    controller->m_pkTarget = expected;
    NiPoint3& world = expected->m_kWorld.m_Translate;
    world.x = 2; world.y = -1; world.z = 11;
    position.x = 5; position.y = -1; position.z = 15;
    controller->fCheckDistance = 5;
    tick();
    controller->fCheckDistance = 4;
    tick();
    assert(positions == 2 && !calls);
    controller->fCheckDistance = 6;
    tick();
    assert(positions == 3 && calls == 1);
    position = world;
    controller->fCheckDistance = 0;
    tick();
    assert(positions == 4 && calls == 1);
    g_thePlayer->unk684 = 19;
    g_thePlayer->unk68C = 21;
    g_thePlayer->SetDoorActivationReference(g_thePlayer);
    assert(g_thePlayer->doorActivationReference == g_thePlayer);
    g_thePlayer->SetDoorActivationReference(nullptr);
    assert(!g_thePlayer->doorActivationReference);
    assert(g_thePlayer->unk684 == 19 && g_thePlayer->unk68C == 21);
}
