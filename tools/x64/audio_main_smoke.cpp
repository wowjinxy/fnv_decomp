// Isolate the manager's startup methods; use the actual BSMain settings and
// BSCore thread lifetime, without starting playback or touching installed INIs.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#ifdef NDEBUG
#error This startup test requires assertions
#endif
#include <windows.h>
#include <intrin.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include "audio_sound_map.h"
#include "BSAudioManagerThread.h"
#include <fnv_setting_globals.h>
#include "INIPrefSettingCollection.h"
#include "SettingT.h"
#include <fnv_native_nirefobject.inl>
#include <fnv_audio_message.inl>
#include <fnv_audio_message_stack.inl>

static_assert(sizeof(BSAudioManagerThread) == 0x4c);
static_assert(offsetof(BSAudioManagerThread, doneSemaphore30) == 0x30);
static_assert(offsetof(BSAudioManagerThread, workSemaphore3c) == 0x3c);
static_assert(offsetof(BSAudioManagerThread, waiting48) == 0x48);

// Fixture boundaries: no live scene objects, no worker execution, empty cache.
void NiObjectGarbage_Add(NiRefObject*) { std::abort(); }
unsigned BSAudioManagerThread::ThreadProc() { std::abort(); }
BSAudioManager::BSAudioManager()
    : iWeatherFlags(17), pUpdateThread(nullptr), fMasterVolume(-1), pPauseEntries(nullptr), iPauseListSize(0) {}
BSAudioManager::~BSAudioManager()
{
    delete pUpdateThread;
    delete[] pPauseEntries;
}

static unsigned flushes, warnings;
void BSAudioManager::AddToCache(BSGameSound* sound)
{
    assert(!sound && !g_011f6ebc.uValue.b);
    ++flushes;
}
extern "C" void __cdecl Warning_005b5e40(const char*, int) { ++warnings; }

#include "audio_main_bodies.inl"

static void writeIni(const char* path, const char* values)
{
    FILE* file = nullptr;
    assert(fopen_s(&file, path, "w") == 0);
    assert(std::fputs("[Audio]\n", file) >= 0);
    assert(std::fputs(values, file) >= 0);
    assert(std::fclose(file) == 0);
}

static unsigned int syncLimit(int overrideValue)
{
    *g_011dcfd4.Int() = overrideValue;
    unsigned int syncLimitTmp;
#include "audio_threshold.inl"
    return syncLimitTmp;
}

static void checkSettings()
{
    const int original = *g_011dcfd4.Int();
    assert(original == 0 && syncLimit(original) == 500);
    assert(syncLimit(-42) == 500 && syncLimit(175) == 675);
    assert(syncLimit(0x7fffffff) == 500); // x86 ADD wraps before the signed maximum
    *g_011dcfd4.Int() = original;
    BSAudioManager defaults;
    defaults.InitAudioVolumes();
    assert(defaults.fMasterVolume == 1.f && defaults.fFootVolume == .5f && defaults.fVoiceVolume == .6f);
    assert(defaults.fEffectsVolume == 1.f && defaults.fMusicVolume == .6f && defaults.fRadioVolume == .5f);
    assert(g_011f6d9c.uValue.b && defaults.BSAudioManager_IsEnableAudioCache());
    assert(defaults._BSAudioManager_AudioCacheSize() == 2048);
    writeIni("test.ini", "bEnableAudio=0\niAudioCacheSize=1234\nfMasterVolumeMult=2\nfDefaultMasterVolume=0.05\n");
    writeIni("prefs.ini", "iAudioCacheSize=42\nbEnableAudio=1\nfDefaultMasterVolume=0.125\n"
             "fDefaultFootVolume=0.25\nfDefaultVoiceVolume=0.375\nfDefaultEffectsVolume=0.5\n"
             "fDefaultMusicVolume=0.625\nfDefaultRadioVolume=0.75\n");
    auto* settings = SettingT<INISettingCollection>::GetCollection();
    auto* preferences = SettingT<INIPrefSettingCollection>::GetCollection();
    settings->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z("test.ini");
    assert(g_011f6e14.uValue.f == 1.f);
    preferences->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z("prefs.ini");
    assert(!g_011f6d9c.uValue.b && defaults._BSAudioManager_AudioCacheSize() == 1234);
}

static void checkCache(BSAudioManager& mgr)
{
    mgr.SetAudioCacheSizeInK(4095);
    assert(!warnings && mgr._BSAudioManager_AudioCacheSize() == 4095);
    mgr.SetAudioCacheSizeInK(4096);
    mgr.SetAudioCacheSizeInK(-1);
    assert(warnings == 2 && mgr._BSAudioManager_AudioCacheSize() == 4095);
    mgr.SetAudioCacheSizeInK(0);
    assert(!mgr._BSAudioManager_AudioCacheSize() && !mgr.BSAudioManager_IsEnableAudioCache());
    mgr.BSAudioManager_SetCacheEnabled(true);
    assert(flushes == 1 && mgr.BSAudioManager_IsEnableAudioCache());
}

static void checkPauses(BSAudioManager& mgr)
{
    assert(mgr.iPauseListSize == 8 && mgr.pPauseEntries);
    for (unsigned i = 0; i < 8; ++i)
        assert(!mgr.pPauseEntries[i].mask && !mgr.pPauseEntries[i].state);
    assert(mgr.AddSlot(3, true));
    assert(!mgr.HasMatchingEntry(1) && mgr.HasMatchingEntry(7));
    assert(!mgr.ClearPausedType(3, 0) && mgr.ClearPausedType(3, 1));
    assert(!mgr.HasMatchingEntry(7));
    for (unsigned i = 0; i < 8; ++i)
        assert(mgr.AddSlot(0x80000000u | (1u << i), false));
    assert(mgr.HasMatchingEntry(0x80000000u) && mgr.HasMatchingEntry(2));
    assert(!mgr.AddSlot(256, true) && !mgr.HasMatchingEntry(256));
    assert(mgr.ClearPausedType(static_cast<int>(0x80000002u), 0));
    assert(!mgr.HasMatchingEntry(2) && mgr.AddSlot(256, true));
}

int main()
{
    checkSettings();
    HANDLE done, work;
    {
        BSAudioManager mgr;
        mgr.BSAudioManager_Initialize();
        assert(!mgr.pUpdateThread && !mgr.pPauseEntries && !mgr.iPauseListSize);
        assert(mgr.iWeatherFlags == 17 && mgr.fMasterVolume == -1);
        assert(!mgr.FreeMessages.iCount && !mgr.FreeQueueMessages.iCount);
        g_011f6d9c.uValue.b = true;
        mgr.BSAudioManager_Initialize();
        assert(mgr.iWeatherFlags == 0 && mgr.fMasterVolume == .125f);
        assert(mgr.GetVolumeValue(1, 8) == .25f * .25f);
        assert(mgr.GetVolumeValue(1, 4) == .25f * .375f);
        assert(mgr.GetVolumeValue(1, 0) == .25f * .5f);
        assert(mgr.GetVolumeValue(1, 0x800) == .25f * .625f);
        assert(mgr.GetVolumeValue(1, 0x100000) == .25f * .75f);
        for (auto* stack : {&mgr.FreeMessages, &mgr.FreeQueueMessages})
        {
            assert(stack->bBottomless && stack->iCount == 256);
            auto* message = stack->pTop;
            for (unsigned i = 0; i < 256; ++i)
            {
                assert(message && !message->sceneObject);
                message = message->Next();
            }
            assert(!message);
        }
        assert(!mgr.GarbageMessages.bBottomless && !mgr.GarbageMessages.iCount);
        checkCache(mgr);
        checkPauses(mgr);
        assert(mgr.pUpdateThread && mgr.pUpdateThread->waiting48);
        done = mgr.pUpdateThread->doneSemaphore30.semaphore;
        work = mgr.pUpdateThread->workSemaphore3c.semaphore;
        assert(done && work && done != work);
        assert(WaitForSingleObject(done, 0) == WAIT_TIMEOUT && WaitForSingleObject(work, 0) == WAIT_TIMEOUT);
    }
    DWORD flags;
    for (auto handle : {done, work})
        assert(!GetHandleInformation(handle, &flags) && GetLastError() == ERROR_INVALID_HANDLE);
    std::puts("Win32 Audio/Main: separate INIs, enabled/disabled startup, volumes, cache limits, pause masks, stacks and semaphores passed");
}
