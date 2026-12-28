#pragma once
#include "TESCreature.h"
static_assert(offsetof(TESCreature, m_ucField00) == 0x12d);
static_assert(offsetof(TESCreature, m_ucField01) == 0x12e);
static_assert(offsetof(TESCreature, m_ucField02) == 0x12f);

struct CreatureSaveSize {
    unsigned short GetSaveSize(unsigned);
};
namespace p07 {
struct DelStandIn {
    void* FUN_005f75b0(unsigned);
};
}
struct CreatureSpellEntry {
    unsigned short SaveSize(unsigned);
    void Save(unsigned);
    void Load(unsigned, unsigned);
};
struct CreatureAIEntry {
    unsigned short SaveSize(unsigned);
    void Save(unsigned);
    void Load(unsigned, unsigned);
};
struct CreatureDamageEntry {
    void* Destroy(unsigned);
};
