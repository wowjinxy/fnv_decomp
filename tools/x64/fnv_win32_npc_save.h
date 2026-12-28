#pragma once
// Included after TESNPC.h. The complete receiver is shared by the AI and
// spell-list views. These are direct entry adapters, not new vtable slots.
struct TESNPCSaveSizeQueries : TESNPC
{
    unsigned short __thiscall TESNPC_GetSaveSize(unsigned int aiFlags);
    void TESNPC_SaveGame(unsigned int aiFlags);
    void TESNPC_LoadGame(unsigned int aiFlags, unsigned int aiCurrentFlags);
};
static_assert(offsetof(TESNPC, kData) == 0x114);
static_assert(sizeof(TESNPC::Data::ucSkillValues) == 14);
static_assert(offsetof(TESNPC, spellList) - offsetof(TESSpellList, spellList) == 0x7c);
static_assert(offsetof(TESNPC, aggression) - offsetof(TESAIForm, aggression) == 0x90);
