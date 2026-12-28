#include "fnv_win32_creature_entries.h"

// All six secondary save entries use direct calls, not virtual redispatch.
template<int Offset, class T>
static TESCreature* creature(T* part) {
    return reinterpret_cast<TESCreature*>(reinterpret_cast<unsigned char*>(part) - Offset);
}
// @fnv 0x005fbf80
void CreatureSpellEntry::Load(unsigned flags, unsigned current) {
    creature<0x7c>(this)->TESCreature::LoadGameLegacy(flags, current);
}
// @fnv 0x005fbfb0
void CreatureSpellEntry::Save(unsigned flags) {
    creature<0x7c>(this)->TESCreature::SaveGameLegacy(flags);
}
// @fnv 0x005fbfd0
unsigned short CreatureAIEntry::SaveSize(unsigned flags) {
    return reinterpret_cast<CreatureSaveSize*>(creature<0x90>(this))->GetSaveSize(flags);
}
// @fnv 0x005fbff0
void* CreatureDamageEntry::Destroy(unsigned flags) {
    return reinterpret_cast<p07::DelStandIn*>(creature<0xdc>(this))->FUN_005f75b0(flags);
}
// @fnv 0x005fc010
void CreatureAIEntry::Load(unsigned flags, unsigned current) {
    creature<0x90>(this)->TESCreature::LoadGameLegacy(flags, current);
}
// @fnv 0x005fc030
unsigned short CreatureSpellEntry::SaveSize(unsigned flags) {
    return reinterpret_cast<CreatureSaveSize*>(creature<0x7c>(this))->GetSaveSize(flags);
}
// @fnv 0x005fc040
void CreatureAIEntry::Save(unsigned flags) {
    creature<0x90>(this)->TESCreature::SaveGameLegacy(flags);
}
