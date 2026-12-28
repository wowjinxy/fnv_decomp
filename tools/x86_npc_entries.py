"""Type and connect both secondary NPC save interfaces in Win32."""
from x86_doors import block, edit

NPC = 'src/fallout_shared/tesnpc.cpp'
VARIANT = 'src/fallout_shared/tesnpc_o2_variant.cpp'

IO = '''// PC 00608E00/00608E80 only transfer the 14 skill values.
// The separate combat-style paths have a literal zero mask in both bodies.
// @fnv 0x00608e00
void TESNPCSaveSizeQueries::TESNPC_SaveGame(unsigned int aiFlags)
{
    TESActorBase::SaveGame_005f18c0(aiFlags);
    if (aiFlags & 0x200)
        TESForm::SaveGameDataOLD(kData.ucSkillValues, sizeof(kData.ucSkillValues));
}

// @fnv 0x00608e80
void TESNPCSaveSizeQueries::TESNPC_LoadGame(unsigned int aiFlags, unsigned int aiCurrentFlags)
{
    TESActorBase::LoadGame_005f1b30(aiFlags, aiCurrentFlags);
    if (aiFlags & 0x200)
        TESForm::LoadGameDataOLD(kData.ucSkillValues, sizeof(kData.ucSkillValues));
}

'''


def view(name, base, size, save, load):
    return f'''
struct {name}
{{
    unsigned short Size(unsigned flags);
    void Save(unsigned flags);
    void Load(unsigned flags, unsigned current);
}};

// @fnv 0x{size}
unsigned short {name}::Size(unsigned flags)
{{
    return static_cast<TESNPCSaveSizeQueries*>(reinterpret_cast<{base}*>(this))->TESNPC_GetSaveSize(flags);
}}
// @fnv 0x{save}
void {name}::Save(unsigned flags)
{{
    static_cast<TESNPCSaveSizeQueries*>(reinterpret_cast<{base}*>(this))->TESNPC_SaveGame(flags);
}}
// @fnv 0x{load}
void {name}::Load(unsigned flags, unsigned current)
{{
    static_cast<TESNPCSaveSizeQueries*>(reinterpret_cast<{base}*>(this))->TESNPC_LoadGame(flags, current);
}}
'''


def npc_entries(text, path):
    header = '#include "fnv_win32_npc_save.h"\n'
    if path == VARIANT:
        start = text.index('// FUN_0060c450 is a MSVC')
        tail = text[start:]
        if tail.count('// @fnv') != 5 or not tail.rstrip().endswith('// namespace fnv_0060c4a0'):
            raise ValueError('Review NPC secondary entries')
        return (text[:start] + header
                + view('NPCSpellEntry', 'TESSpellList', '0060c450', '0060c4a0', '0060c480')
                + view('NPCAIEntry', 'TESAIForm', '0060c490', '0060c470', '0060c460'))
    if path != NPC:
        return text
    text = block(text, 'struct TESNPCSaveSizeQueries : TESNPC', '// Accumulates the base size from FUN_005f16f0', header)
    return block(text, 'struct FUN_00608e00_shell', 'namespace fnv_006046a0 {', IO)
