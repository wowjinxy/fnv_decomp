"""Win32 audio name/ID resolution, cache and handoff. No device or files."""

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_audio_manager import BASE, MANAGER
from x86_sound_list import HANDLES


PREFIX = r'''
#include <windows.h>
#include <cassert>
#include <cstring>
#include "BSSoundHandle.h"

class TESSound {};
static TESSound settings;
using CritSecA = CRITICAL_SECTION;
static unsigned now, resolutions, creates, handoffs, callbacks;
static bool accepted, loop;
static unsigned expectedFlags;
struct BSGameSound {
    unsigned iSoundID, iSoundTypeFlags, iModifierFlags, iSoundHash, iDirectoryHash;
    unsigned iLoopStart, iLoopEnd;
    bool loaded;
    bool LoadFromFilename(bool resolve) {
        assert(!resolve && !loaded && iSoundID == now && iSoundTypeFlags == expectedFlags);
        loaded = true;
        return true;
    }
    static unsigned ComputeSoundNameHash(const char*);
};
static BSGameSound item;
static bool __cdecl points(TESSound* data, int* start, int* end) {
    assert(data == &settings && !*start && !*end);
    *start = 19;
    *end = 43;
    return loop;
}
static unsigned __cdecl apply(BSSoundHandle* handle, void* data, unsigned* value) {
    assert(item.loaded && data == &settings && !*value && handle->iSoundID == now);
    assert(!handle->bAssumeSuccess && !handle->eState);
    *value = 71;
    ++callbacks;
    return 5;
}
static bool __cdecl resolve(const char* name, char* path, unsigned* flags, void** data) {
    assert(!strcmp(name, "UIMenuMode") && *flags == 2 && !*data);
    ++resolutions;
    strcpy_s(path, 260, "original");
    *flags = 8;
    *data = &settings;
    return accepted;
}
static bool __cdecl byId(unsigned id, char* path, unsigned* flags, void** data) {
    assert(id == 401);
    return resolve("UIMenuMode", path, flags, data);
}
struct BSAudio {
    bool bAudioEnabled;
    void *pfnNameCallback, *pfnIDCallback, *pfnSettingsCallback;
    bool hasPoints;
    auto GetPfnB() { return hasPoints ? points : nullptr; }
    void vfn_18(char* path) {
        assert(!strcmp(path, "original"));
        strcpy_s(path, 260, "normalized");
    }
    BSGameSound* Create(const char* name) {
        assert(!strcmp(name,"original"));
        ++creates;
        item = {};
        item.iLoopStart = item.iLoopEnd = 99;
        return &item;
    }
};
static BSAudio audio{};
static auto* DAT_011f6d98 = &audio;
struct Node { Node* m_pkNext; BSGameSound* m_element; };
struct BSAudioManager {
    struct { Node* m_pkHead; } CachedSoundList{};
    CritSecA CacheCritSection[1];
    unsigned GetNextID() { return ++now; }
    void BSAudioManager_Precache(char*, unsigned);
    void Precache_00add630(unsigned, unsigned);
    void BSAudioManager_Precache_00add6f0(const char*, unsigned, void*);
    bool BSAudioManager_IsInCache(unsigned, bool);
    void BSAudioManager_Precache_00add960(BSGameSound* sound) {
        assert(sound == &item && sound->loaded && !CacheCritSection->RecursionCount);
        ++handoffs;
    }
};
BSSoundHandle::~BSSoundHandle() = default;
'''

TEST = r'''
int main() {
    BSAudioManager mgr;
    InitializeCriticalSection(mgr.CacheCritSection);
    char name[] = "UIMenuMode";
    mgr.BSAudioManager_Precache(name, 2);
    audio.pfnNameCallback = reinterpret_cast<void*>(resolve);
    audio.pfnIDCallback = reinterpret_cast<void*>(byId);
    mgr.BSAudioManager_Precache(name, 2);
    mgr.Precache_00add630(401, 2);
    assert(!resolutions);
    audio.bAudioEnabled = true;
    mgr.BSAudioManager_Precache(name, 2);
    mgr.BSAudioManager_Precache_00add6f0(nullptr, 0, nullptr);
    assert(resolutions == 1 && !now);
    accepted = true;
    BSGameSound cached{};
    cached.iSoundHash = 17;
    cached.iDirectoryHash = BSGameSound::ComputeSoundNameHash("normalized");
    Node tail{nullptr, &cached}, head{&tail, nullptr};
    mgr.CachedSoundList.m_pkHead = &head;
    assert(!mgr.BSAudioManager_IsInCache(0, true));
    assert(mgr.BSAudioManager_IsInCache(17, false));
    assert(!mgr.BSAudioManager_IsInCache(cached.iDirectoryHash, false));
    mgr.BSAudioManager_Precache(name, 2);
    assert(now == 1 && !creates && !handoffs);
    mgr.CachedSoundList.m_pkHead = nullptr;
    expectedFlags = 2;
    mgr.BSAudioManager_Precache(name, 2);
    assert(!item.iModifierFlags && item.iLoopStart == 99 && item.iLoopEnd == 99);
    audio.pfnSettingsCallback = reinterpret_cast<void*>(apply);
    audio.hasPoints = true;
    mgr.BSAudioManager_Precache(name, 2);
    assert(item.iModifierFlags == 71 && item.iLoopStart == 99 && item.iLoopEnd == 99);
    loop = true;
    expectedFlags = 10;
    mgr.Precache_00add630(401, 2);
    assert(item.iLoopStart == 19 && item.iLoopEnd == 43 && item.iModifierFlags == 71);
    assert(now == 4 && resolutions == 5 && creates == 3 && handoffs == 3 && callbacks == 2);
    DeleteCriticalSection(mgr.CacheCritSection);
}
'''


def run():
    base, variant = source(BASE), source(MANAGER)
    check('audio_precache', '\n'.join([
        PREFIX,
        method(source(HANDLES), 'BSSoundHandle::BSSoundHandle(unsigned int id)'),
        method(source('src/bsaudio/bsgamesound.cpp'), 'unsigned int BSGameSound::ComputeSoundNameHash('),
        method(base, 'bool BSAudioManager::BSAudioManager_IsInCache('),
        method(base, 'void BSAudioManager::Precache_00add630('),
        method(variant, 'void BSAudioManager::BSAudioManager_Precache('),
        method(variant, 'void BSAudioManager::BSAudioManager_Precache_00add6f0('),
        TEST,
    ]))


if __name__ == '__main__':
    run()
