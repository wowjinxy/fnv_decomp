"""Exercise Win32 sky updates without running the world or a renderer."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_sky_update import SKY, MOON, REFR, WORLD, SAVES


def run():
    moon, sky = source(MOON), source(SKY)
    update = method(sky, 'void Sky::Update(float afSecondsPassed)')
    assert source(SAVES).count('::g_TES->GetSky()->Update(Main_QFrameAnimTime());') == 2
    assert source(WORLD).count('pWeatherSky->Update(') == 2
    assert 'S_004537c0_Sky' not in source(WORLD)
    assert 'UpdateColors_0063b120' not in sky and 'void Sky::UpdateColors()' in sky
    assert 'strTextures[DAT_011cca80]' in moon
    check('sky_update', '\n'.join([
        FIXTURE,
        method(source(REFR), 'float MobileObject::GetRelevantWaterHeight()'),
        moon[moon.index('static unsigned int DAT_011cca80;'):moon.index('struct NiAVObjectFlagQuery')],
        update,
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include <cfloat>
#include <cstring>
struct TESClimate { unsigned char m_ucTimeSettings[6]{}; };
struct Loaded { unsigned first, second; float water; unsigned after; };
struct MobileObject {
    Loaded* pLoadedData{};
    bool pParentCell{};
    float GetRelevantWaterHeight();
};
MobileObject player, *_g_thePlayer = &player;
struct Camera {
    float z;
    const Camera& NiAVObject_GetWorldTranslate() { return *this; }
} camera;
namespace FnvStartup { Camera* WorldCameraRoot() { return &camera; } }
namespace FnvTime {
    unsigned today, reads;
    unsigned DaysPassed() { ++reads; return today; }
    float Hour() { return 13.0f; }
}
struct Sky;
struct SkyObject { void Update(Sky*, float) {} };
struct Moon : SkyObject {
    static bool IsMoonVisible(const Sky*);
    enum UpdateStatus { US_NOT_REQUIRED, NEXT, LOAD } eUpdateMoonTexture{};
};
struct AutoMemHelper { AutoMemHelper(int, bool, const char*, int) {} };
struct Save { bool loading; bool BGSSaveLoadGame_GetSaveGameLoading(){return loading;} } save, *g_BGSSaveLoadGame=&save;
struct Timer { float GetTime(){return 4.0f;} } g_timeGlobal;
namespace FnvGame { struct Setting { float v; float* Float(){return &v;} } Float74{1}; }
struct Renderer { static void SetBackgroundColor(int) {} };
struct Precip { float elapsed{}; void Update(float dt){elapsed += dt;} };
struct Sky {
    TESClimate* pCurrentClimate{};
    unsigned flags{}, eMode{}, m_uiSkyFourthValue{}, transitions{}, colors{};
    float fCurrentGameHour{}, fFlash{}, SkySoundData{};
    int SkyColor[2]{};
    SkyObject *pAtmosphere{}, *pStars{}, *pClouds{}, *pSun{};
    Moon *pMasser{}, *pSecunda{};
    Precip* pPrecip{};
    void Update(float);
    void UpdateWeatherTransition(float){ ++transitions; }
    void UpdateColors(){ ++colors; }
    void HandleClimateChange(){} void UpdateWeather_0063d1d0(){}
    void UpdateFog(){} void UpdateWind(){} void UpdateSound(){}
};
'''


TEST = r'''
int main() {
    Sky sky;
    TESClimate climate;
    assert(!Moon::IsMoonVisible(&sky));
    sky.pCurrentClimate = &climate;
    for (unsigned bits=0; bits<256; ++bits) {
        climate.m_ucTimeSettings[5] = static_cast<unsigned char>(bits);
        const unsigned period=bits & 63;
        FnvTime::reads=0;
        DAT_011cca80=0;
        if (!period) {
            assert(!Moon::IsMoonVisible(&sky) && !FnvTime::reads);
            continue;
        }
        for (unsigned phase=0; phase<=8; ++phase) {
            FnvTime::today = phase*period;
            assert(Moon::IsMoonVisible(&sky) == (phase!=0));
            assert(DAT_011cca80 == (phase%8));
            FnvTime::today += period-1;
            assert(!Moon::IsMoonVisible(&sky));
        }
    }
    assert(player.GetRelevantWaterHeight()==-FLT_MAX);
    Loaded cell{1,2,3.25f,4};
    player.pLoadedData=&cell;
    assert(player.GetRelevantWaterHeight()==3.25f);
    sky.flags=0x83;
    sky.eMode=1;
    sky.Update(1);
    assert(sky.flags==0x83 && sky.fCurrentGameHour==0 && !sky.transitions);
    player.pParentCell=true;
    camera.z=3;
    sky.Update(1);
    assert(sky.flags==0x87 && sky.fCurrentGameHour==13 && sky.transitions==1);
    camera.z=3.25f;
    sky.Update(1);
    assert(sky.flags==0x83 && sky.transitions==2 && !sky.colors);
    Moon first, second;
    sky.pMasser=&first;
    sky.pSecunda=&second;
    Precip rain;
    sky.pPrecip=&rain;
    second.eUpdateMoonTexture=Moon::NEXT;
    climate.m_ucTimeSettings[5]=0xc2;
    FnvTime::today=2;
    save.loading=true;
    sky.Update(.25f);
    assert(sky.colors==1 && sky.flags==0x80 && rain.elapsed==.25f);
    assert(first.eUpdateMoonTexture==Moon::LOAD && second.eUpdateMoonTexture==Moon::NEXT);
    save.loading=false;
    sky.eMode=0;
    sky.flags|=0x20;
    first.eUpdateMoonTexture=Moon::US_NOT_REQUIRED;
    sky.Update(.25f);
    assert(first.eUpdateMoonTexture==Moon::US_NOT_REQUIRED);
    FnvTime::today=4;
    sky.Update(.25f);
    assert(first.eUpdateMoonTexture==Moon::NEXT && sky.m_uiSkyFourthValue==4);
    assert(cell.first==1 && cell.second==2 && cell.after==4);
}
'''


if __name__ == '__main__':
    run()
