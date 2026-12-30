"""Run the generated Win32 encounter/actor level chain against isolated records."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_encounter_level import ACTOR, BASE, WORLD, ZONE


def run():
    world, zone, actor, base = map(source, (WORLD, ZONE, ACTOR, BASE))
    assignment = method(world, 'void WorldSpaceAssignment::TES_SetWorldSpace(')
    assert assignment.index('pWorldSpace = apWorldSpace;') < assignment.index(
        'apWorldSpace->FindEncounterZone()') < assignment.index('pObj->DetermineLevel();')
    ref = (ROOT / 'tools/x64/fnv_native_tes_reference_cell.inl').read_text(encoding='latin1')
    body = '\n'.join([
        next(line for line in ref.splitlines() if line.startswith('TESBoundObject* TESObjectREFR::GetObjectReference() {')),
        method(source('src/bscore/memorymanager.cpp'), 'bool TESActorBaseData::GetFlag(unsigned int flag) const'),
        method(source('src/fallout_shared/tesdatahandler.cpp'), 'bool TESActorBaseData::GetMatchesPCLevel()'),
        method(base, 'bool TESActorBaseData::GetFlagBit('),
        *(method(base, 'unsigned short TESActorBaseData::' + name + '()') for name in
          ('GetLevelExact', 'GetLevel', 'GetCalcLevelMin_0047d390', 'GetAnimGroupType_0047d3b0')),
        method(actor, '::TESActorBase* Actor::GetActorBase()'),
        method(actor, 'unsigned short TESActorBaseData::TESActorBaseData_GetLevel()'),
        method(actor, 'unsigned short ::Actor::GetLevel_0087f9f0()'),
        method(actor, 'unsigned short Actor::GetLevel()'),
        method(actor, 'unsigned short PlayerCharacter::GetLevel()'),
        method(zone, 'BGSEncounterZone* TESWorldSpace::FindEncounterZone() const'),
        method(zone, 'unsigned char BGSEncounterZone::GetByteAt1D()'),
        method(zone, 'bool BGSEncounterZone::QMatchPCBelowMin()'),
        method(zone, 'unsigned short BGSEncounterZone::GetCalculatedLevel()'),
        method(zone, 'void BGSEncounterZone::SetZoneLevel('),
        method(zone, 'void BGSEncounterZone::DetermineLevel()'),
    ])
    check('encounter_level', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "ActorBaseAttributes.h"
#include "CellDetachData.h"

struct TESBoundObject { char prefix[0x30]; };
struct TESActorBaseData {
    int other = -1;
    ActorBaseAttributes actorData{};
    bool GetFlag(unsigned int) const;
    bool GetFlagBit(int);
    bool GetMatchesPCLevel();
    unsigned short GetLevelExact();
    unsigned short GetLevel();
    unsigned short GetCalcLevelMin_0047d390();
    unsigned short GetAnimGroupType_0047d3b0();
    unsigned short TESActorBaseData_GetLevel();
};
struct TESActorBase : TESBoundObject, TESActorBaseData {};
struct TESObjectREFR {
    char before[0x20]{};
    struct { TESBoundObject* m_pPlacedObject; } data{};
    TESBoundObject* GetObjectReference();
};
struct Actor : TESObjectREFR {
    TESActorBase* GetActorBase();
    unsigned short GetLevel_0087f9f0();
    unsigned short GetLevel();
};
struct PlayerCharacter : Actor { unsigned short GetLevel(); };
PlayerCharacter* _g_thePlayer;
namespace FnvGame {
    struct Scale {
        int reads = 0;
        float value = 0.6f;
        float* Float() { ++reads; return &value; }
    } Float36;
}
struct BGSEncounterZone {
    char before[0x1d]{};
    struct { unsigned char m_ucByteBeforeFlags, cFlags, pad; } Data{};
    CellDetachData GameData{};
    unsigned changes = 0;
    unsigned short observed = 0;
    void MarkAsModified(unsigned mask) {
        assert(mask == 0x80000000u);
        observed = GameData.m_usDetachRecordValue;
        ++changes;
    }
    unsigned char GetByteAt1D();
    bool QMatchPCBelowMin();
    unsigned short GetCalculatedLevel();
    void SetZoneLevel(unsigned short);
    void DetermineLevel();
};
struct TESWorldSpace {
    BGSEncounterZone* pEncounterZone;
    BGSEncounterZone* FindEncounterZone() const;
};
static_assert(offsetof(TESActorBase, actorData) == 0x34);
static_assert(offsetof(BGSEncounterZone, GameData) == 0x20);
''' + body + r'''
int main() {
    TESActorBase pc{}, npc{};
    PlayerCharacter player{};
    Actor actor{};
    actor.data.m_pPlacedObject = &npc;
    player.data.m_pPlacedObject = &pc;
    _g_thePlayer = &player;
    auto& raw = pc.actorData.sLevel;
    auto& a = npc.actorData;
    raw = 10;
    a.sLevel = 700;
    a.m_usField0A = 14;
    a.m_usField0C = 9;
    a.m_uiActorFlags = 0x40000000;
    assert(npc.GetFlagBit(0x40000000) && !npc.GetFlagBit(0x80));
    assert(actor.GetLevel() == 700 && player.GetLevel() == 10);
    a.m_uiActorFlags |= 0x80;
    assert(npc.GetLevel() == 700 && actor.GetLevel() == 14); // minimum wins
    a.m_usField0A = 0;
    assert(actor.GetLevel() == 6); // 0.7f times 10 before rounding the product
    a.sLevel = 1300;
    assert(actor.GetLevel() == 9);
    a.m_usField0C = 0;
    a.sLevel = 2000;
    raw = 40000;
    assert(actor.GetLevel() == (80000 & 0xffff));
    player.data.m_pPlacedObject = nullptr;
    assert(actor.GetLevel() == 2000);
    a.m_usField0C = 12;
    assert(actor.GetLevel() == 12);
    player.data.m_pPlacedObject = &pc;
    BGSEncounterZone zone;
    TESWorldSpace ws{&zone};
    auto& scale = FnvGame::Float36;
    assert(ws.FindEncounterZone() == &zone);
    raw = 5;
    zone.Data.m_ucByteBeforeFlags = 240;
    zone.Data.cFlags = 1;
    assert(zone.GetCalculatedLevel() == 240);
    zone.Data.cFlags = 2;
    assert(zone.GetCalculatedLevel() == 5 && scale.reads == 0);
    zone.Data.m_ucByteBeforeFlags = 5;
    assert(zone.GetCalculatedLevel() == 5 && scale.reads == 1);
    raw = 19;
    std::memset(&zone.GameData, 0xa5, sizeof(zone.GameData));
    zone.GameData.m_usDetachRecordValue = 0;
    auto expected = zone.GameData;
    expected.m_usDetachRecordValue = 13;
    ws.FindEncounterZone()->DetermineLevel();
    assert(zone.changes == 1 && zone.observed == 13 && scale.reads == 2);
    assert(!std::memcmp(&expected, &zone.GameData, sizeof(expected)));
    raw = 45;
    scale.value = 1.2f;
    zone.DetermineLevel();
    assert(zone.changes == 1 && zone.observed == 13 && scale.reads == 2);
    zone.GameData.m_usDetachRecordValue = 0;
    zone.DetermineLevel();
    assert(zone.changes == 2 && zone.observed == 53 && scale.reads == 3);
    return 0;
}
''')


if __name__ == '__main__':
    run()
