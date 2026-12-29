"""Exercise the native audio bootstrap and event callback against recording services."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_system_callback import CACHE, UNIT


def run():
    text = source(UNIT)
    check('system_callback', '\n'.join([
        FIXTURE,
        method(source(CACHE), 'void BSFileCache::ForcePauseAndWaitForIdle()'),
        method(text, 'static void InitializeMainAudio('),
        method(text, 'void __cdecl RunModeSwitch('),
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include <cstddef>
#include <string>

std::string logCalls;
int window;
using AudioCallback = void (*)();
#include "fnv_win32_audio_lookup.h"
bool GetSoundPathAndFlags(unsigned, char*, unsigned*, TESSound**) { return false; }
bool FalloutAudio::ResolveSoundName(const char*, char*, unsigned*, void**) { return false; }
bool __cdecl FindDialogueFile(char*) { return false; }
class BSSoundHandle;
unsigned __cdecl ApplySoundFormToGameSound(BSSoundHandle*, void*, unsigned*) { return 0; }
void FalloutRadio_RadioSynchPaused() {}
namespace FalloutRadio { void RadioSynchUnPaused() {} }
void GetSoundLoopPoints() {}
struct Audio {
    void *pfnIDCallback, *pfnNameCallback, *pfnRandomFilenameCallback;
    void *pfnSettingsCallback, *pfnSynchPausedCallback, *pfnSynchUnPausedCallback;
    void vfn_0c(AudioCallback);
    void vfn_04(void*);
    void vfn_08() { logCalls += 'A'; }
} first, second;
Audio* current;
Audio* BSAudio_QInstance() { logCalls += 'q'; return current; }
void BSWin32Audio_Create() { current = &first; logCalls += '+'; }
void Audio::vfn_0c(AudioCallback cb)
{
    assert(this == &first && cb == GetSoundLoopPoints);
    current = &second;
    logCalls += 'L';
}
void Audio::vfn_04(void* p) { assert(this == &second && p == &window); logCalls += 'W'; }
void FalloutAudioMedia_Startup() { logCalls += 'S'; }
bool renderer;
bool NiXenonRenderer_GetRenderer() { logCalls += 'r'; return renderer; }
void BGSMoviePlayer_Destroy() { logCalls += 'D'; }
namespace FnvStartup {
    void PauseWorldLoading() { logCalls += 'p'; }
    void RequestWorldLoadingExit() { logCalls += 'w'; }
    void ResumeWorldLoading() { logCalls += 'R'; }
}
enum FILE_CACHE_STATE {
    FILE_CACHING_DISABLED, FILE_CACHING_IN_PROGRESS, FILE_CACHING_PAUSED,
    FILE_CACHING_FORCE_PAUSED, FILE_CACHING_FINISHED
};
struct BSFileCache {
    unsigned char pad[0x47];
    bool bInPauseLoop;
    unsigned char next[0x14];
    volatile FILE_CACHE_STATE eFileCacheState;
    void* hFileCachingThreadHandle;
    static BSFileCache& GetRandomGenerator();
    void ForcePauseAndWaitForIdle();
    void vf02();
} cache, stopCache;
int polls;
void Sleep(unsigned long interval) {
    assert(interval == 10 && cache.eFileCacheState == FILE_CACHING_FORCE_PAUSED);
    assert(++polls <= 2);
    if (polls == 2) cache.bInPauseLoop = true;
    logCalls += 'i';
}
BSFileCache& BSFileCache::GetRandomGenerator() {
    logCalls += 'c';
    return polls == 2 ? stopCache : cache;
}
void BSFileCache::vf02() { assert(this == &stopCache); logCalls += 's'; }
namespace FnvMedia { void Close() { logCalls += 'C'; } }
void FalloutAudioMedia_Shutdown() { logCalls += 'M'; }
void UpdateSystemUtility() { logCalls += 'u'; }
void ResetSystemUtility() { logCalls += 'x'; }
struct Tasks { void ShutdownThreads() { logCalls += 'T'; } } tasks;
Tasks& GetTaskletManager() { return tasks; }
'''

TEST = r'''
int main()
{
    InitializeMainAudio(&window);
    assert(logCalls == "+qqqqqqqLqWS");
    assert(first.pfnIDCallback == (void*)&GetSoundPathAndFlags);
    assert(first.pfnNameCallback == (void*)&FalloutAudio::ResolveSoundName);
    assert(first.pfnRandomFilenameCallback == (void*)&FindDialogueFile);
    assert(first.pfnSettingsCallback == (void*)&ApplySoundFormToGameSound);
    assert(first.pfnSynchPausedCallback == (void*)&FalloutRadio_RadioSynchPaused);
    assert(first.pfnSynchUnPausedCallback == (void*)&FalloutRadio::RadioSynchUnPaused);
    logCalls.clear();
    for (int i : {-1,0,1,3}) RunModeSwitch(i);
    assert(logCalls.empty());
    for (bool thread : {false, true})
        for (bool idle : {false, true})
            for (int state = 0; state <= 4; ++state) {
                cache.hFileCachingThreadHandle = thread ? &window : nullptr;
                cache.eFileCacheState = FILE_CACHE_STATE(state);
                cache.bInPauseLoop = idle;
                polls = 0;
                cache.ForcePauseAndWaitForIdle();
                const bool paused = thread && state >= 1 && state <= 3;
                assert(cache.eFileCacheState == (paused ? 3 : state));
                assert(polls == (paused && !idle ? 2 : 0));
                logCalls.clear();
            }
    for (bool present : {false, true}) {
        renderer = present;
        cache.eFileCacheState = FILE_CACHING_IN_PROGRESS;
        cache.bInPauseLoop = false;
        polls = 0;
        RunModeSwitch(2);
        assert(logCalls == (present ? "rrDpwRciicsCMqAuxTp" : "rDpwRciicsCMqAuxTp"));
        logCalls.clear();
    }
}
'''


if __name__ == '__main__':
    run()
