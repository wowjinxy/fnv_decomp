"""Native Win32 TES clock, player water level and sky transition path."""
from x86_doors import block, edit
from x86_world_sky import SKY

MOON = 'src/fallout_shared/sky/moon.cpp'
REFR = 'src/fallout_shared/tesobjectrefr.cpp'
WORLD = 'src/fallout_shared/tes.cpp'
SAVES = 'src/fallout/misc/saveload/bgssaveloadmanager.cpp'


def sky_update(text, path):
    if path == 'include/Sky.h':
        text = edit(text, '    void Update_0063ac70(float);\n', '')
        return edit(text, '    void UpdateColors_0063b120();\n', '')
    if path == WORLD:
        text = edit(text, 'struct S_004537c0_Sky : Sky\n{\n    void Update_0063ac70(float f);\n};\n', '')
        return edit(text, '((S_004537c0_Sky*)pWeatherSky)\n        ->Update_0063ac70(', 'pWeatherSky->Update(')
    if path == SAVES:
        # Both 00850A6B and 00850AD3 read TES + 68 via 008D8520.
        for receiver in ('((Sky*)((MobileObject*)g_TES)->GetCurrentAIProcess())',
                         'reinterpret_cast<Sky*>(reinterpret_cast<Actor*>(g_TES)->FUN_008d8520())'):
            text = edit(text, receiver + '->Update(Main_QFrameAnimTime());',
                        '::g_TES->GetSky()->Update(Main_QFrameAnimTime());')
        return text
    if path == REFR:
        return block(text, 'struct FUN_0057b0a0_shell : public TESObjectREFR',
                     'float __cdecl NI2HK_004a3e90(float);', WATER)
    if path == MOON:
        return block(text, '// pdb: class Calendar, size 0x1c', 'struct NiAVObjectFlagQuery', PHASE)
    if path != SKY:
        return text
    text = block(text, 'namespace fnv_0063ac70 {', '// @fnv 0x0063ac70', SLOTS)
    text = edit(text, '    using namespace fnv_0063ac70;\n', '')
    text = edit(text, 'void Sky::Update_0063ac70(', 'void Sky::Update(')
    text = edit(text, 'void Sky::UpdateColors_0063b120()', 'void Sky::UpdateColors()')
    text = edit(text, 'reinterpret_cast<const BSOcclusionPlane*>(g_thePlayer)->GetCullResult()',
                '::_g_thePlayer->pParentCell', 2)
    text = edit(text, 'if (g_thePlayer && ::_g_thePlayer->pParentCell &&',
                'if (::_g_thePlayer && ::_g_thePlayer->pParentCell &&')
    text = edit(text, 'NiAVObject_GetWorldTranslate(BSSceneGraph_GetCameraRoot(Main_GetWorldSceneGraph())).z'
                ' < ((MobileObject*)g_thePlayer)->GetRelevantWaterHeight()',
                'FnvStartup::WorldCameraRoot()->NiAVObject_GetWorldTranslate().z'
                ' < ::_g_thePlayer->GetRelevantWaterHeight()')
    return edit(text, 'bnewPhase = FUN_006368f0(this);', 'bnewPhase = Moon::IsMoonVisible(this);')


SLOTS = '''#include "fnv_startup_scene.h"
extern PlayerCharacter* _g_thePlayer; // 011DEA3C
static_assert(offsetof(PlayerCharacter, pParentCell) == 0x40);
static_assert(offsetof(Sky, m_uiSkyFourthValue) == 0x108);
static_assert(offsetof(Sky, flags) == 0x118);
static_assert(offsetof(Moon, eUpdateMoonTexture) == 0x70);

'''

WATER = '''#include <cfloat>
#include <cstring>
static_assert(offsetof(MobileObject, pLoadedData) == 0x64);

// @fnv 0x0057b0a0
float MobileObject::GetRelevantWaterHeight()
{
    if (!pLoadedData)
        return -FLT_MAX;
    float height;
    std::memcpy(&height, reinterpret_cast<const unsigned char*>(pLoadedData) + 8, sizeof(height));
    return height;
}

'''


PHASE = '''#include "../../../include/Sky.h"
#include "../../../include/TESClimate.h"
static_assert(offsetof(Sky, pCurrentClimate) == 0x0c);
static_assert(offsetof(TESClimate, m_ucTimeSettings) + 5 == 0x55);

static unsigned int DAT_011cca80; // shared with the texture index at 00636288

// @fnv 0x00636980
static unsigned int MoonPhaseDays(const TESClimate* climate)
{
    return climate->m_ucTimeSettings[5] & 0x3f;
}

// @fnv 0x006368f0
// Despite the reconstructed name, this reports a change to the shared phase.
bool __cdecl Moon::IsMoonVisible(const Sky* apSky)
{
    if (!apSky->pCurrentClimate)
        return false;
    const unsigned int days = MoonPhaseDays(apSky->pCurrentClimate);
    if (!days)
        return false;
    const unsigned int phase = (::FnvTime::DaysPassed() % (days * 8)) / days;
    if (phase == DAT_011cca80)
        return false;
    DAT_011cca80 = phase;
    return true;
}

'''
