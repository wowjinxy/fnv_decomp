#include "fnv_native_weather_sound.h"

extern Setting g_011ccb8c;
BSAudio* BSAudio_QInstance();
bool Interface_IsInMenuMode();
#if defined(_M_IX86)
#include "fnv_loading_menu_state.h"
#else
bool FUN_00705ea0();
#endif

// 0x0063ddb0. A form may be active in two different weather transitions.
void Sky::ActivateWeatherSounds(TESWeather* weather)
{
    if (!weather)
        return;
    using Entries = BSSimpleList<TESWeather__WeatherSound*>;
    for (Entries* node = &weather->soundList; node && node->m_item; node = node->m_pkNext) {
        const auto& entry = *node->m_item;
        BSSoundHandle handle;
        if (*g_011ccb8c.Bool() || entry.type != 1) {
            const unsigned flags = entry.type == 3 ? 0x21u : 0x31u;
            handle = BSAudio_QInstance()->GetSoundHandleByFormID_00ad73b0(entry.formID, flags);
        }
        bool duplicate = false;
        for (auto* link = pSkySoundList; link && link->m_item; link = link->m_pkNext) {
            const auto& existing = *link->m_item;
            if (existing.iSoundFormID == entry.formID && existing.m_pWeatherObject == weather &&
                existing.eType == entry.type) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            handle.Release();
            continue;
        }
        pSkySoundList->AddHead(new SkySound(handle, weather, entry.type, entry.formID));
        if (entry.type == 3)
            ++FnvSky::thunderCount;
    }
}

// 0x0063e0d0. The playback key is a form ID, not a pointer to a string.
void SkySound::SkySound_Play(float volume)
{
#if defined(_M_IX86)
    if (Interface_IsInMenuMode() || FnvStartup::IsLoadingMenuEnabled())
#else
    if (Interface_IsInMenuMode() || FUN_00705ea0())
#endif
        return;
    if (!hSound.IsValid())
        hSound = BSAudio_QInstance()->GetSoundHandleByFormID_00ad73b0(iSoundFormID, 0x20u);
    if ((eType == 3 || SkySound_HandleCheckTime(1000)) && !hSound.IsPlaying())
        hSound.Play(eType != 3);
    if (std::abs(hSound.GetVolume() - volume) > 0.01f)
        hSound.SetVolume(volume);
}
