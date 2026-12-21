// Win32 MediaOpen: keep production state, lock, clock, gain, copy and track allocation.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "BSAudio.h"
#include "BSAudioManager.h"
#include "FalloutAudioMedia.h"
#include "FalloutAudioMediaState.h"
#include "FalloutMediaLock.h"
#include "FalloutMediaVolume.h"
#include "FnvWarning.h"
#include "fnv_native_task_interface.h"
#include "fnv_native_media_threads.h"
#include "fnv_setting_globals.h"
#include "media_open_support.inl"

// A manager without a playback device. The actual getters read these fields.
Setting g_011dd084("fMainMenuMusicVolume:Audio", 0.75f);
bool Setting::IsPrefSetting() { std::abort(); }
AudioMessageStack::~AudioMessageStack() { assert(!pTop && !iCount); }
BSAudioManager::BSAudioManager() = default;
BSAudioManager::~BSAudioManager() = default;
BSAudioManager& BSAudioManager::GetRandomGenerator()
{
    static BSAudioManager manager;
    return manager;
}
void BSAudio::vfn_00() { std::abort(); }
void BSAudio::vfn_04(unsigned int) { std::abort(); }
void BSAudio::vfn_08() { std::abort(); }
void BSAudio::vfn_0c(AudioCallback) { std::abort(); }
BSAudioSettingsCallback BSAudio::GetPfnB() { std::abort(); }
BSGameSound* BSAudio::Create(const char*) { std::abort(); }
void BSAudio::vfn_18(char*) { std::abort(); }
void BSAudio::vf07() { std::abort(); }

enum Event { Enter, Probe, Exists, Close, Missing, Priority, Submit, Leave };
static std::vector<Event> events;
static const char* requested;
static bool fileExists;
static constexpr unsigned now = 0xfffffff0u;

static void Record(Event event)
{
    assert(g_011dd3d8.section.RecursionCount == (event == Close && !fileExists ? 0 : 1));
    events.push_back(event);
}

static void ObservedEnter()
{
    FalloutAudioMedia_MediaAccessEnter();
    Record(Enter);
}

static void CheckPublished();
static void ObservedLeave()
{
    if (events.back() == Submit)
        CheckPublished();
    Record(Leave);
    FalloutAudioMedia_MediaAccessLeave();
}

// Replace only the file probe, diagnostic sink and delivery to a live worker.
struct ProbeFile
{
    ProbeFile(const char* path, int mode, unsigned size, bool text)
    {
        Record(Probe);
        assert(path == requested && *path && mode == 0 && size == 0x4000 && !text);
    }
    bool Exist()
    {
        Record(Exists);
        return fileExists;
    }
    ~ProbeFile()
    {
        Record(Close);
        // A successful open takes its clock reading after this destructor.
        BSAudio::QInstance()->SynchTimer.m_uiValueAt00 = now;
    }
};

int __cdecl Warning(const char* format, ...)
{
    if (std::strcmp(format, "FalloutAudioMedia: Trying to open media out of priority") == 0)
        Record(Priority);
    else
    {
        assert(std::strcmp(format, "FalloutAudioMedia: File '%s' does not exist!") == 0);
        va_list args;
        va_start(args, format);
        assert(va_arg(args, const char*) == requested);
        va_end(args);
        Record(Missing);
    }
    return 0;
}

#define BSFile ProbeFile
#define FalloutAudioMedia_MediaAccessEnter ObservedEnter
#define FalloutAudioMedia_MediaAccessLeave ObservedLeave
#include "media_open.inl"
#undef FalloutAudioMedia_MediaAccessLeave
#undef FalloutAudioMedia_MediaAccessEnter
#undef BSFile

struct Slot
{
    char (&path)[260];
    float &volume, &base, &target, &attenuation;
    char& flags;
    unsigned long& type;
    unsigned &sync, &position, &duration, &length, &fade, &end, &tick;
    int& track;
};

static Slot slots[] = {
    {DAT_011dd0f0, DAT_011dd300, DAT_011dd304, DAT_011dd308, DAT_011dd30c, DAT_011dd310, DAT_011dd314,
     DAT_011dd318, DAT_011dd31c, DAT_011dd320, DAT_011dd324, DAT_011dd328, DAT_011dd32c, DAT_011dd330, DAT_011dd334},
    {DAT_011dd1f8, DAT_011dd338, DAT_011dd33c, DAT_011dd340, DAT_011dd344, DAT_011dd311, DAT_011dd348,
     DAT_011dd34c, DAT_011dd350, DAT_011dd354, DAT_011dd358, DAT_011dd35c, DAT_011dd360, DAT_011dd364, DAT_011dd368},
};

static void Seed(int next, unsigned activeType)
{
    DAT_011dd36c = next;
    for (auto& s : slots)
    {
        strcpy_s(s.path, "old.mp3");
        s.volume = 0.375f;
        s.base = 0.25f;
        s.target = 0.125f;
        s.attenuation = -5;
        s.flags = 0x24;
        s.type = 9;
        s.sync = 12;
        s.position = 13;
        s.duration = 14;
        s.length = 15;
        s.fade = 16;
        s.end = 17;
        s.tick = 18;
        s.track = 19;
    }
    slots[1 - next].type = activeType;
}

static void CheckOld(const Slot& s, unsigned type, bool fading = false)
{
    assert(!std::strcmp(s.path, "old.mp3") && s.volume == 0.375f && s.attenuation == -5);
    assert(s.type == type && s.sync == 12 && s.position == 13 && s.duration == 14 && s.length == 15);
    assert(s.tick == 18 && s.track == 19);
    assert(s.base == (fading ? s.volume : 0.25f) && s.target == (fading ? 0.f : 0.125f));
    assert(s.flags == (fading ? 0x3c : 0x24));
    assert(s.fade == (fading ? 50u : 16u) && s.end == (fading ? now + 50u : 17u));
}

static int expectedSlot, expectedTrack;
static unsigned expectedActive;
static MEDIATYPE expectedType;
static bool expectedLoop;

static void CheckNew(const Slot& s)
{
    assert(!std::strcmp(s.path, requested));
    assert(s.type == expectedType && s.track == expectedTrack && s.sync == 0x80000017u);
    assert(s.flags == (expectedLoop ? 0x30 : 0x10) && s.tick == 0);
    assert(s.position == 13 && s.duration == 14 && s.length == 15);
    assert(s.fade == 50 && s.end == now + 50u);
    assert(s.volume == 0.f && s.base == 0.f && s.attenuation == -20.f);
    const float source = expectedType == MEDIATYPE_MEDIA_MAINMENU ? 0.75f :
                         expectedType == MEDIATYPE_MEDIA_RADIO ? 0.25f : 0.5f;
    assert(std::fabs(s.target - source * 0.05f) < 1e-6f);
}

void FnvMedia::Signal(int track, int channel)
{
    Record(Submit);
    assert(channel == expectedSlot && DAT_011dd36c == channel);
    assert(track == expectedTrack && nextTrack.load() == track + 1);
    CheckNew(slots[channel]);
    CheckOld(slots[1 - channel], expectedActive);
}

static void CheckPublished()
{
    assert(DAT_011dd36c == 1 - expectedSlot && nextTrack.load() == expectedTrack + 1);
    CheckNew(slots[expectedSlot]);
    CheckOld(slots[1 - expectedSlot], expectedActive, true);
}

static void Open(int next, unsigned active, MEDIATYPE type, const char* path, bool force, bool loop,
                 std::initializer_list<Event> expected)
{
    Seed(next, active);
    requested = path;
    expectedType = type;
    expectedActive = active;
    expectedSlot = next;
    expectedLoop = loop;
    expectedTrack = nextTrack.load();
    events.clear();
    BSAudio::QInstance()->SynchTimer.m_uiValueAt00 = 123;
    FalloutAudioMedia::PlayMedia(type, path, 50, loop, force, -20.f, 0x80000017u);
    assert(events == std::vector<Event>(expected));
    assert(!g_011dd3d8.section.RecursionCount);
    if (type == MEDIATYPE_MEDIA_NONE)
    {
        assert(nextTrack.load() == expectedTrack && DAT_011dd36c == 0);
        for (const auto& s : slots)
            assert(!std::strcmp(s.path, "NONE") && !s.type && !s.flags && !s.track && !s.duration);
    }
    else if (nextTrack.load() == expectedTrack)
    {
        assert(DAT_011dd36c == next);
        CheckOld(slots[next], 9);
        CheckOld(slots[1 - next], active);
    }
    else
        CheckPublished();
}

int main()
{
    BSAudio audio{};
    DAT_011f6d98 = &audio;
    auto& manager = BSAudioManager::GetRandomGenerator();
    manager.fMusicVolume = 0.5f;
    manager.fRadioVolume = 0.25f;
    manager.fMasterVolume = 0.5f;
    assert(nextTrack.load() == 1);
    const auto success = {Enter, Probe, Exists, Close, Submit, Leave};
    const char* song = "music\\track.mp3";
    fileExists = true;
    DAT_011dcfa5 = 0x80;
    Open(1, 8, MEDIATYPE_MEDIA_NONE, nullptr, false, false, {Enter, Leave});
    assert(DAT_011dcfa5 == 0x80);
    Open(0, 8, MEDIATYPE_MEDIA_RADIO, song, true, true, {Enter, Leave});
    Open(1, 8, MEDIATYPE_MEDIA_MAINMENU, song, false, false, success);
    DAT_011dcfa5 = 0;
    Open(0, 7, MEDIATYPE_MEDIA_LOCATION, nullptr, false, false, {Enter, Leave});
    Open(1, 7, MEDIATYPE_MEDIA_LOCATION, "", false, false, {Enter, Leave});
    for (int next : {0, 1})
        Open(next, 7, MEDIATYPE_MEDIA_LOCATION, song, false, false, {Enter, Priority, Leave});

    fileExists = false;
    Open(1, 7, MEDIATYPE_MEDIA_LOCATION, "missing.mp3", true, false,
         {Enter, Probe, Exists, Missing, Leave, Close});
    fileExists = true;
    const std::string longest(259, 'x');
    Open(0, 7, MEDIATYPE_MEDIA_LOCATION, longest.c_str(), true, true, success);
    Open(1, 7, MEDIATYPE_MEDIA_RADIO, song, false, false, success);
    Open(0, 1, MEDIATYPE_MEDIA_LOCATION, song, false, false, success);
    // 00830145 and 0083015F use signed comparisons against 32-bit stored types.
    Open(1, 0xffffffffu, MEDIATYPE_MEDIA_LOCATION, longest.c_str(), false, true, success);
    assert(nextTrack.load() == 6);
    DAT_011f6d98 = nullptr;
}
