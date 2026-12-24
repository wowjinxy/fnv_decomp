// Unit-private weather entries and APIs not yet declared by the shared headers.
#ifndef FNV_TESCLIMATE_TYPES_H
#define FNV_TESCLIMATE_TYPES_H

extern int __cdecl Warning();
extern unsigned int __cdecl SetWarningState(bool);
// pdb: structure WeatherEntry, size 0xc, 3 members
class WeatherEntry
{
  public:
    TESWeather* pWeather; // src: XBOX_RETAIL_PDB +0x0 (old: m_pWeatherObject)
    unsigned int uiChance; // src: XBOX_RETAIL_PDB +0x4 (old: m_uiWeatherChance)
    TESGlobal* pChanceVar; // src: XBOX_RETAIL_PDB +0x8 (old: m_pWeatherChanceGlobal)
    WeatherEntry();
};
#include "../include/TESWeatherList.h"
#include "../include/TESClimate.h"
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 18
FNV_STATIC_ASSERT(sizeof(TESModel) == 24);
FNV_STATIC_ASSERT(sizeof(TESTexture) == 12);
FNV_STATIC_ASSERT(sizeof(TESWeatherList) == 8);
FNV_STATIC_ASSERT(sizeof(WeatherEntry) == 12);
FNV_STATIC_ASSERT(sizeof(TESClimate) == 88);
#endif
#line 23
FNV_STATIC_ASSERT(offsetof(TESClimate, m_kStarsModel) == 24);
FNV_STATIC_ASSERT(offsetof(TESClimate, weatherList) == 48);
FNV_STATIC_ASSERT(offsetof(TESClimate, m_kSunTextures) == 56);
FNV_STATIC_ASSERT(offsetof(TESClimate, m_ucTimeSettings) == 80);
extern int __cdecl Warning(const char* format, ...);
#endif

