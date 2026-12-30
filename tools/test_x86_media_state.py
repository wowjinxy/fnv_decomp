"""Win32: exercise the actual MediaClear with the native storage and PC copy helper."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_media_state import COPY, START, MEDIA
from x86_media_access import GLOBALS
from x86_radio_stations import RADIO
from x86_media_open import CREDITS


def run():
    threads = source('tools/x64/fnv_native_media_threads.cpp')
    selector = next(line for line in threads.splitlines() if line.startswith('int DAT_011dd36c ='))
    copy = source('src/fallout/misc/taskqueueinterface.cpp')
    audio = source(MEDIA)
    credits = source(CREDITS)
    owner = next(line for line in source(GLOBALS).splitlines() if line == 'FnvMedia::Access g_011dd3d8;')
    check('media_clear', '\n'.join([
        '#define WIN32_LEAN_AND_MEAN\n#include <windows.h>\n#include <thread>',
        '#include <cassert>\n#include <cstring>\n#include "fnv_win32_media_state.inl"',
        '#include "fnv_win32_media_access.inl"', owner,
        '#include "fnv_win32_media_playback.h"',
        selector, COPY,
        method(copy, 'void TaskQueueInterface::CopyStringToBuffer('),
        method(source(START), 'void __cdecl FalloutAudioMedia_MediaClear()'),
        method(audio, 'void FnvMedia::Close()'),
        method(audio, 'void __cdecl FalloutAudioMedia_MediaMenuPause()'),
        method(audio, 'void FalloutAudioMedia_MediaMenuUnPause()'),
        method(audio, 'void FalloutAudioMedia_MediaPause()'),
        method(audio, 'void ResetThreadFlags()'),
        method(audio, 'void FalloutAudioMedia::EndMediaUpdate()'),
        method(audio, 'char FalloutAudioMedia::IsRadioPlaying()'),
        method(audio, 'bool __cdecl FalloutAudioMedia_MediaIsPlaying('),
        method(audio, 'unsigned int FalloutAudioMedia_MediaGetDuration('),
        method(source(RADIO), 'void FalloutAudioMedia_MediaSetRadio('),
        '#include "fnv_win32_media_open.h"',
        next(line for line in credits.splitlines() if line == 'unsigned char DAT_011dcfa5;'),
        method(credits, 'void FalloutAudio_SetMainMenuMusic(unsigned char value)'),
        OBSERVERS, 'namespace fnv_008300c0 {', method(audio, 'void __cdecl PlayAudioMedia('), '}',
        TEST,
    ]))


OBSERVERS = r'''
// Keep both slots, locking and command sequencing in the production code.
static int checks, warnings, commands;
static bool present;
struct BSFile {
    BSFile(const char* name, int mode, int size, bool flag) {
        assert(*name && !mode && size==0x4000 && !flag);
        ++checks;
    }
    bool Write() { return present; }
};
void FNV_Warning(const char* s, ...) { assert(*s); ++warnings; }
struct Clock { unsigned GetSynchTime() { return 4000; } } clockProbe;
Clock* BSAudio_QInstance() { return &clockProbe; }
float ComputeAttenuatedVolume(int type, float value) { return type + value; }
int FnvMedia::NextTrack() { return commands + 1; }
void FnvMedia::Signal(int track, int channel) {
    assert(channel==DAT_011dd36c && channel==(commands & 1));
    ++commands;
    assert(track==commands);
}
'''

TEST = r'''
static_assert(sizeof(g_011dd3d8) == sizeof(CRITICAL_SECTION));
static_assert(alignof(FnvMedia::Access) == alignof(CRITICAL_SECTION));

// A different thread probes the actual critical section, not a timing guess.
bool available()
{
    bool result = false;
    std::thread other([&] {
        auto* lock = reinterpret_cast<CRITICAL_SECTION*>(g_011dd3d8.storage);
        if (TryEnterCriticalSection(lock)) {
            result = true;
            LeaveCriticalSection(lock);
        }
    });
    other.join();
    return result;
}

int main()
{
    float* volumes[] = {&DAT_011dd300, &DAT_011dd304, &DAT_011dd308, &DAT_011dd30c,
                        &DAT_011dd338, &DAT_011dd33c, &DAT_011dd340, &DAT_011dd344};
    unsigned long* ids[] = {&DAT_011dd314, &DAT_011dd318, &DAT_011dd31c, &DAT_011dd320, &DAT_011dd324,
                            &DAT_011dd328, &DAT_011dd32c, &DAT_011dd330, &DAT_011dd334,
                            &DAT_011dd348, &DAT_011dd34c, &DAT_011dd350, &DAT_011dd354, &DAT_011dd358,
                            &DAT_011dd35c, &DAT_011dd360, &DAT_011dd364, &DAT_011dd368};
    assert(!*DAT_011dd0f0 && !*DAT_011dd1f8 && !DAT_011dd310 && !DAT_011dd311);
    assert(!DAT_011dd312 && !DAT_011dd313 && !DAT_011dd36c);
    for (auto p : volumes) { assert(!*p); *p = 1.0f; }
    for (auto p : ids) { assert(!*p); *p = 0xffffffff; }
    memset(DAT_011dd0f0, 'A', 260);
    memset(DAT_011dd1f8, 'B', 260);
    DAT_011dd36c = 1;
    DAT_011dd310 = DAT_011dd311 = 0x7f;
    DAT_011dd312 = 0xa5;
    DAT_011dd313 = 0x5a;
    for (int n = 0; n < 2; ++n) {
        FalloutAudioMedia_MediaClear();
        assert(!strcmp(DAT_011dd0f0, "NONE") && !strcmp(DAT_011dd1f8, "NONE"));
        for (int i = 5; i < 260; ++i)
            assert(DAT_011dd0f0[i] == 'A' && DAT_011dd1f8[i] == 'B');
        for (auto p : volumes) assert(*p == 0.0f);
        for (auto p : ids) assert(!*p);
        assert(!DAT_011dd310 && !DAT_011dd311 && !DAT_011dd36c);
        assert(DAT_011dd312 == 0xa5 && DAT_011dd313 == 0x5a);
    }
    assert(available());
    FalloutAudioMedia_MediaAccessEnter();
    assert(!available());
    FalloutAudioMedia_MediaMenuPause();
    DAT_011dd310 = 0x18;
    DAT_011dd311 = 0x21;
    FalloutAudioMedia_MediaPause();
    assert(DAT_011dd310 == 0x1c && DAT_011dd311 == 0x25);
    ResetThreadFlags();
    assert(DAT_011dd310 == 0x18 && DAT_011dd311 == 0x21);
    FnvMedia::Close();
    assert(!DAT_011dd310 && !DAT_011dd311 && DAT_011dd312 == 1);
    assert(!available());
    FalloutAudioMedia_MediaAccessLeave();
    assert(available());
    FalloutAudioMedia_MediaMenuUnPause();
    assert(!DAT_011dd312 && DAT_011dd313 == 0x5a && available());
    assert(FalloutAudioMedia::IsRadioPlaying());
    for (unsigned byte=0; byte!=256; ++byte) {
        FalloutAudioMedia_MediaSetRadio(static_cast<unsigned char>(byte));
        assert(!DAT_011dd312 && DAT_011dd313==byte && !DAT_011dd310 && !DAT_011dd311);
    }
    FalloutAudioMedia_MediaSetRadio(0);
    assert(!FalloutAudioMedia::IsRadioPlaying());
    DAT_011dd334 = 37;
    DAT_011dd368 = 42;
    DAT_011dd314 = 7;
    DAT_011dd348 = 2;
    DAT_011dd320 = 0x80000001u;
    DAT_011dd354 = 224;
    assert(FalloutAudioMedia::IsRadioPlaying());
    for (int slot : {0,1,2}) {
        DAT_011dd36c = slot;
        unsigned first = slot==1 ? 0x80000001u : 0;
        unsigned second = slot==0 ? 224 : 0;
        assert(FalloutAudioMedia_MediaGetDuration(0)==(first|second));
        assert(FalloutAudioMedia_MediaGetDuration(7)==first);
        assert(FalloutAudioMedia_MediaGetDuration(2)==second);
    }
    DAT_011dd310 = 0x32;
    DAT_011dd311 = 0x59;
    assert(!FalloutAudioMedia_MediaIsPlaying(7,true) && FalloutAudioMedia_MediaIsPlaying(7,false));
    assert(FalloutAudioMedia_MediaIsPlaying(2,true) && !FalloutAudioMedia_MediaIsPlaying(2,false));
    assert(FalloutAudioMedia_MediaIsPlaying(0,true) && !FalloutAudioMedia_MediaIsPlaying(8,true));
    DAT_011dd311 |= 2;
    FalloutAudioMedia::EndMediaUpdate();
    assert(DAT_011dd310==0x30 && DAT_011dd311==0x59);
    assert(FalloutAudioMedia_MediaIsPlaying(7,true) && available());
    using fnv_008300c0::PlayAudioMedia;
    FalloutAudioMedia_MediaClear();
    assert(!DAT_011dcfa5);
    PlayAudioMedia(7, nullptr, 1000, false, false, 0, 0);
    PlayAudioMedia(7, "", 1000, false, false, 0, 0);
    assert(!checks && !commands && !warnings && available());
    for (unsigned i=0; i<256; ++i) {
        FalloutAudio_SetMainMenuMusic(static_cast<unsigned char>(i));
        assert(DAT_011dcfa5==i);
    }
    PlayAudioMedia(7, "blocked", 500, false, true, 0, 0);
    assert(!checks && available());
    PlayAudioMedia(8, "absent", 1000, true, true, 0, 0);
    assert(checks==1 && warnings==1 && !commands && available());
    present = true;
    PlayAudioMedia(8, "menu", 2000, true, true, 0.5f, 0);
    assert(commands==1 && DAT_011dd36c==1 && !strcmp(DAT_011dd0f0,"menu"));
    assert(DAT_011dd308==8.5f && DAT_011dd310==0x30 && DAT_011dd32c==6000);
    FalloutAudio_SetMainMenuMusic(0);
    PlayAudioMedia(7, "song", 500, false, false, 0, 123);
    assert(warnings==2 && commands==1 && checks==2 && available());
    PlayAudioMedia(7, "song", 500, false, true, 0, 123);
    assert(commands==2 && DAT_011dd36c==0 && !strcmp(DAT_011dd1f8,"song"));
    assert(DAT_011dd340==7 && DAT_011dd311==0x10 && DAT_011dd34c==123 && DAT_011dd360==4500);
    PlayAudioMedia(9, nullptr, 0, false, false, 0, 0);
    assert(!strcmp(DAT_011dd0f0,"NONE") && !strcmp(DAT_011dd1f8,"NONE") && available());
}
'''

if __name__ == '__main__':
    run()
