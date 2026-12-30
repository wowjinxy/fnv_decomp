"""Keep Win32 world, actor and raw template level reads distinct."""
from x86_doors import block, edit

ZONE = 'src/bgsencounterzone.cpp'
ACTOR = 'src/fallout/ai/actor.cpp'
WORLD = 'src/fallout_shared/tes.cpp'
BASE = 'src/fallout_shared/tesactorbasedata.cpp'

ZONE_FIELDS = '''extern PlayerCharacter* _g_thePlayer; // 011DEA3C
static_assert(offsetof(BGSEncounterZone, Data) + offsetof(EncounterZoneData, m_ucByteBeforeFlags) == 0x1d);
static_assert(offsetof(BGSEncounterZone, Data) + offsetof(EncounterZoneData, cFlags) == 0x1e);
static_assert(offsetof(BGSEncounterZone, GameData) + offsetof(CellDetachData, m_usDetachRecordValue) == 0x2c);

// 00663A50: the minimum is an unsigned byte, not the adjacent rank or flags.
unsigned char BGSEncounterZone::GetByteAt1D()
{
    return Data.m_ucByteBeforeFlags;
}
'''

# 0047D370 is also called by TESCreature::CopyFromTemplateForm. It does
# not scale or clamp the raw field. 0047D3B0 is the upper bound here.
RAW = '''// 00461580: the const unsigned-mask reader already lives in memorymanager.cpp.
bool TESActorBaseData::GetFlagBit(int flag)
{
    return GetFlag(static_cast<unsigned int>(flag));
}

unsigned short TESActorBaseData::GetLevel()
{
    return GetLevelExact();
}

unsigned short TESActorBaseData::GetAnimGroupType_0047d3b0()
{
    return actorData.m_usField0C;
}

'''

ACTOR_LEVEL = '''unsigned short Actor::GetLevel()
{
    return GetLevel_0087f9f0();
}

unsigned short PlayerCharacter::GetLevel()
{
    return Actor::GetLevel_0087f9f0();
}

'''


def encounter_level(s, path):
    if path == WORLD:
        s = block(s, 'struct WS458200_Obj\n', 'struct WS458200_Quest;',
                  '#include "../../include/BGSEncounterZone.h"\n')
        s = edit(s, '    WS458200_Obj* GetFieldD0();\n', '')
        return edit(s, 'WS458200_Obj* pObj = apWorldSpace->GetFieldD0();',
                    'BGSEncounterZone* pObj = apWorldSpace->FindEncounterZone();')
    if path == ZONE:
        s = edit(s, 'extern PlayerCharacter* g_thePlayer;', ZONE_FIELDS)
        s = edit(s, 'g_thePlayer->GetLevel()', '::_g_thePlayer->GetLevel()')
        return edit(s, 'level = (unsigned short)(GetByteAt1D() + (level - GetByteAt1D()) * ::FnvGame::Float36.Float()[0]);',
                    '''const int minimum = GetByteAt1D();
        const double difference = level - GetByteAt1D();
        const double scaled = minimum + difference * ::FnvGame::Float36.Float()[0];
        level = static_cast<unsigned short>(static_cast<int>(scaled));''')
    if path == BASE:
        head = 'unsigned short TESActorBaseData::GetLevelExact()\n'
        return edit(s, head, RAW + head)
    if path == ACTOR:
        s = block(s, 'struct FUN_0047ded0_shell :', 'extern ::PlayerCharacter* pPlayer;', '''extern ::PlayerCharacter* _g_thePlayer; // 011DEA3C
static_assert(offsetof(TESActorBaseData, actorData) == 4);
static_assert(offsetof(TESActorBase, actorData) == 0x34);
static_assert(offsetof(ActorBaseAttributes, sLevel) == 8);
static_assert(offsetof(ActorBaseAttributes, m_usField0A) == 0xa);
static_assert(offsetof(ActorBaseAttributes, m_usField0C) == 0xc);
''')
        s = edit(s, 'unsigned short FUN_0047ded0_shell::TESActorBaseData_GetLevel()',
                 'unsigned short TESActorBaseData::TESActorBaseData_GetLevel()')
        s = block(s, '        ::TESActorBaseData* pPlayerActorBaseData = 0;',
                  '        if (GetCalcLevelMin()', '''        // 007AF430 reads the placed base (+20); do not recurse through Actor::GetLevel.
        auto* base = static_cast<TESActorBase*>(::_g_thePlayer->TESObjectREFR::GetObjectReference());
        if (base)
        {
            const double scaled = static_cast<double>(base->TESActorBaseData::GetLevel()) * fmult;
            usLevel = static_cast<unsigned short>(static_cast<int>(scaled));
        }
''')
        i = s.index('unsigned short TESActorBaseData::TESActorBaseData_GetLevel()')
        j = s.index('\n}', i)
        body = edit(s[i:j], 'GetCalcLevelMin()', 'GetCalcLevelMin_0047d390()', 3)
        body = edit(body, 'GetCalcLevelMax()', 'GetAnimGroupType_0047d3b0()', 3)
        s = s[:i] + body + s[j:]
        s = edit(s, '((::TESActorBaseData*)((char*)GetActorBase() + 0x30))->TESActorBaseData_GetLevel()',
                 'GetActorBase()->TESActorBaseData_GetLevel()')
        return edit(s, 'struct FUN_0087fa10_shell : public Actor', ACTOR_LEVEL + 'struct FUN_0087fa10_shell : public Actor')
    return s
