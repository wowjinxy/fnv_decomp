"""Isolated Win32 NPC secondary calls, with recording base and stream."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_npc_entries import NPC, VARIANT


def run():
    npc = source(NPC)
    secondary = source(VARIANT)
    size = npc[npc.index('#include "fnv_win32_npc_save.h"'):npc.index('struct TESNPCDeleteAccess')]
    io = npc[npc.index('// PC 00608E00/00608E80'):npc.index('namespace fnv_006046a0')]
    entries = secondary[secondary.index('struct NPCSpellEntry'):]
    check('npc_entries', r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <initializer_list>
static unsigned flags, step;
static void* receiver;
static unsigned char data[14];
struct TESForm {
    char prefix[0x7c];
    void SaveGameDataOLD(void* p,unsigned n) {
        assert(this == receiver && n == 14 && step++ == 1);
        memcpy(data,p,n);
    }
    void LoadGameDataOLD(void* p,unsigned n) {
        assert(this == receiver && n == 14 && step++ == 1);
        memcpy(p,data,n);
    }
};
struct TESSpellList { int v; char spellList[16]; };
struct TESAIForm { int v; char aggression; };
struct TESActorBase : TESForm, TESSpellList, TESAIForm {
    unsigned short GetSaveSize_005f16f0(unsigned f) {
        assert(this == receiver && f == flags && step++ == 0);
        return 65530;
    }
    void SaveGame_005f18c0(unsigned f) { assert(this == receiver && f == flags && step++ == 0); }
    void LoadGame_005f1b30(unsigned f,unsigned c) {
        assert(this == receiver && f == flags && c == 0xfe23 && step++ == 0);
    }
};
struct TESNPC : TESActorBase {
    char gap[0x114-sizeof(TESActorBase)];
    struct Data { unsigned char ucSkillValues[14], ucSkillOffsets[14]; } kData;
};
''' + size + io + entries + r'''
template<class E> void exercise(TESNPCSaveSizeQueries& actor, E* entry) {
    for (unsigned f : {0u, 1u, 0x200u, 0xffffffffu}) {
        flags = f;
        const bool changed = !!(f & 0x200);
        step = 0;
        assert(entry->Size(f) == (changed ? 8 : 65530) && step == 1);
        memset(&actor.kData,0xa5,sizeof(actor.kData));
        for (int i=0;i<14;i++) actor.kData.ucSkillValues[i] = i;
        memset(data,0x78,14);
        step = 0;
        entry->Save(f);
        assert(step == 1 + changed);
        memset(actor.kData.ucSkillValues,0xed,14);
        step = 0;
        entry->Load(f,0xfe23);
        assert(step == 1 + changed);
        for (int i=0;i<14;i++) {
            assert(data[i] == (changed ? i : 0x78));
            assert(actor.kData.ucSkillValues[i] == (changed ? i : 0xed));
            assert(actor.kData.ucSkillOffsets[i] == 0xa5);
        }
    }
}
int main() {
    TESNPCSaveSizeQueries actor{};
    receiver = &actor;
    auto* bytes = reinterpret_cast<char*>(&actor);
    exercise(actor,reinterpret_cast<NPCSpellEntry*>(bytes + 0x7c));
    exercise(actor,reinterpret_cast<NPCAIEntry*>(bytes + 0x90));
}
''')


if __name__ == '__main__':
    run()
