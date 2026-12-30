"""Win32 world/cell impact swaps and the shared footstep sound table."""
from x86_doors import block, edit

API = '#include "fnv_win32_footsteps.h"\n'
SWAP = '''#include "fnv_native_tes_world_form_deps.h"
#include "fnv_win32_footsteps.h"

// Legacy Compare still receives two PC maps, not native WRLD vectors.
struct ImpactSwap
{
    NiTPointerMap<BGSImpactData*, BGSImpactData*>* maps[12];
    char names[300];
    BGSImpactData* GetSwappedImpactData(int, BGSImpactData*);
};
static_assert(sizeof(ImpactSwap) == 0x15c);
static_assert(offsetof(BGSImpactDataSet, ppImpactData) == 0x1c);
NativeWorldImpactSwap* DAT_011ca834 = nullptr;
'''

MAP_READ = '''// @fnv 0x0058f6f0
BGSImpactData* ImpactSwap::GetSwappedImpactData(int material, BGSImpactData* original)
{
    const auto* map = maps[material];
    if (!map)
        return original;
    for (auto* item = map->m_ppkHashTable[map->KeyToHashIndex(original)]; item; item = item->m_pkNext)
        if (map->IsKeysEqual(original, item->m_key))
            return item->m_val;
    return nullptr;
}

'''

TABLES = '''unsigned char g_bFootstepsInit_011dd85c = 0;
TESSound* g_footstepSounds[13][10]{};
static_assert(sizeof(g_footstepSounds) == 0x208);

namespace fnv_00839ab0 {
static constexpr const char* g_apszFootstepTypes_011a18bc[10] = {
    "WalkL", "WalkR", "RunR", "RunL", "SneakL", "SneakR", "StairsL", "StairsR", "Land", "Jump"
};
static constexpr int g_aiMaterialFallback_011a17c4[13] = {13,0,0,2,3,0,7,0,7,0,7,0,0};

'''

MATERIALS = '''static constexpr int DAT_011a17f8[36] = {
    0,0,7,0,8,2,0,0,9,5,0,2,5,2,0,0,3,4,6,1,2,2,3,4,6,4,2,2,5,5,2,5,10,11,12,7
};'''


def world(s):
    zone = '#include "../../include/BGSEncounterZone.h"\n'
    s = edit(s, zone, '')
    header = '#include "../../include/TESWorldSpace.h"\n'
    s = edit(s, header, header + zone + '#include "../../include/BGSImpactDataSet.h"\n')
    s = edit(s, 'struct WS458200_Quest;', '''static_assert(offsetof(TESWorldSpace, pImpactSwap) == 0x48);
static_assert(offsetof(TES, pWorldSpace) == 0x88);''')
    s = edit(s, '    WS458200_Quest* FUN_006733e0();\n', '')
    s = edit(s, 'void __cdecl FUN_0058eeb0(WS458200_Quest*);\n', '')
    s = edit(s, 'FUN_0058eeb0(apWorldSpace->FUN_006733e0());',
             'BGSImpactDataSet::RefreshImpactData(apWorldSpace->pImpactSwap);')
    s = edit(s, 'void ReloadAttachManager(void*);\n', '', 2)
    s = edit(s, 'ReloadInterior* interiorData5;', 'BGSEncounterZone* interiorData5;')
    s = edit(s, 'interiorData5 = destination->FUN_00546c20();',
             '''auto* destinationCell = reinterpret_cast<::TESObjectCELL*>(destination);
        interiorData5 = destinationCell->FindEncounterZone();''')
    s = edit(s, 'ReloadAttachManager(destination->GetImpactSwap());',
             'BGSImpactDataSet::RefreshImpactData(destinationCell->GetImpactSwap());')
    # 004544D1 reloads TES +88 after the terrain calls.
    return edit(s, '''if (name)
        ReloadAttachManager(name->FUN_006733e0());''',
                '''if (auto* current = reinterpret_cast<::TES*>(this)->pWorldSpace)
        BGSImpactDataSet::RefreshImpactData(current->pImpactSwap);''')


def mixer(s, variant):
    s = block(s, 'struct BGSImpactDataEntry\n', 'struct TESWorldSpace;', '')
    s = block(s, 'struct FootstepEntry\n', 'extern FootstepEntry DAT_011dd650[];', '')
    s = edit(s, 'extern FootstepEntry DAT_011dd650[];\n', '')
    s = edit(s, 'extern int DAT_011a17f8[0x24];', '' if variant else MATERIALS)
    if variant:
        return API + edit(s, 'extern SoundOps* DAT_011dd86', 'extern TESSound* DAT_011dd86', 4)

    s = block(s, 'namespace fnv_00839ab0 {\n\nstruct DataHandlerFootstep',
              'static const char s_szFootstepFormat[]', TABLES)
    s = edit(s, 'g_aapkFootstepImpacts_011dd650', 'g_footstepSounds', 8)
    s = edit(s, 'g_akImpactData_011dd670[iIndexZ].pkImpact', 'g_footstepSounds[iIndexZ][8]')
    s = edit(s, 'DAT_011dd650[water].sounds[special]', 'g_footstepSounds[water][special]')
    s = edit(s, 'DAT_011dd650[typeY].sounds[idx11]', 'g_footstepSounds[typeY][idx11]')
    s = edit(s, 'BGSImpactData* pImpact', 'TESSound* pImpact', 2)
    s = edit(s, 'bool __cdecl SoundDistanceTest(BGSImpactData* apSound, NiPoint3 aLoc, float aMod);\n', '')
    for ptr in ('pImpactX', 'pImpact_', '(TESSound*)impact1', '(TESSound*)second9'):
        s = edit(s, '!SoundDistanceTest(' + ptr + ',',
                 '!FalloutAudio::SoundDistanceTest(' + ptr.removeprefix('(TESSound*)') + ',')
    s = edit(s, '->GetHavokWorldObjectCountInSceneGraph_0084e3a0(), static_cast<unsigned int>(',
             '->TESForm::GetFormID(), static_cast<unsigned int>(', 6)
    for var in ('860', '864', '868', '86c', '870', '874'):
        s = edit(s, 'extern SoundOps* DAT_011dd' + var + ';', 'TESSound* DAT_011dd' + var + ' = nullptr;')
    for name in ('armorPowerRightName', 'armorPowerLeftName', 'armorRightName', 'armorLeftName'):
        s = edit(s, f'reinterpret_cast<SoundOps*>(g_dataHandler_011c3f2c->GetSound({name}))',
                 f'::g_dataHandler->GetSound({name})')
    s = edit(s, '(SoundOps*)g_dataHandler_011c3f2c->GetSound(', '::g_dataHandler->GetSound(', 2)
    s = edit(s, 'g_dataHandler_011c3f2c->GetSound(', '::g_dataHandler->GetSound(', 5)
    for call in ('creature->PickCreatureSound(aiFootType)', 'creature6->PickCreatureSound(0x14)'):
        s = edit(s, call, f'reinterpret_cast<TESSound*>({call})')
    s = edit(s, 'SoundOps* ', 'TESSound* ', 6)
    return API + '''#include "../../../include/TESDataHandler.h"
#include "fnv_win32_audio_lookup.h"
extern TESDataHandler* g_dataHandler;
int __cdecl BSsprintf(char*, int, const char*, ...);
''' + s


def footsteps(s, path):
    if path == 'src/fallout_shared/magic/effectitemlist.cpp':
        # 00406D00 passes its size and va_list to the checked CRT
        # formatter 00EC6BB5, not an external C++ _vsprintf_s overload.
        s = edit(s, 'int __cdecl _vsprintf_s(char*, int, const char*, char*);',
                 '#include <cstdarg>\n#include <cstdio>')
        s = edit(s, 'int sprintf_s(char*, size_t, const char*, ...);\n', '')
        return edit(s, '''    char* vList = (char*)(&apFormat + 1);
    return _vsprintf_s(apString1, aiSize, apFormat, vList);''',
                    '''    va_list vList;
    va_start(vList, apFormat);
    int result = vsprintf_s(apString1, aiSize, apFormat, vList);
    va_end(vList);
    return result;''')
    if path == 'src/fallout_shared/tes.cpp':
        return world(s)
    if path in ('include/BGSImpactDataSet.h', 'src/bgsimpactdataset.cpp'):
        s = edit(s, 'RefreshImpactData(ImpactSwap* apSwap)', 'RefreshImpactData(NativeWorldImpactSwap* apSwap)')
        if path.startswith('include/'):
            return edit(s, 'class ImpactSwap;', 'class NativeWorldImpactSwap;')
        s = block(s, '// pdb: class ImpactSwap, size 0x15c', 'void __cdecl ResetFootstepSounds();', SWAP)
        s = edit(s, 'void __cdecl ResetFootstepSounds();\n', '')
        return block(s, 'struct FUN_0058f6f0\n', 'struct FUN_0058f820\n', MAP_READ)
    if path == 'src/fallout/audio/falloutaudio.cpp':
        return API + edit(s, '    ImpactMixer_InitFootsteps();', '    ::fnv_00839ab0::ImpactMixer_InitFootsteps();')
    if path in ('src/fallout/audio/impactmixer.cpp', 'src/fallout/audio/impactmixer_ob1_variant.cpp'):
        return mixer(s, path.endswith('_variant.cpp'))
    if path == 'src/staging/blk_00820000_od.cpp':
        return block(s, 'extern int DAT_011a1888[];', 'struct S7010\n{', '#include "fnv_win32_footsteps.inl"\n\n')
    if path == 'src/staging/blk_00820000_od_decl_variant.cpp':
        return block(s, 'extern int DAT_011a1888[];', 'extern "C" void* DAT_0107d9c4;', API)
    return s
