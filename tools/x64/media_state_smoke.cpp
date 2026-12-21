// Compiled with production storage, copy, reset, per-channel teardown and queries.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <thread>
#include "FalloutAudioMedia.h"
#include "FalloutAudioMediaState.h"
#include "FalloutMediaLock.h"
#include "fnv_native_task_interface.h"
#include "media_lock.inl"

// Forward queries, menu commands and worker calls to the unmodified production
// lock functions, checking that each operation takes the shared lock once.
enum class Access { Idle, ExpectEnter, Held, Released };
static thread_local Access access = Access::Idle;

static void ObserveEnter()
{
    assert(access == Access::ExpectEnter);
    FalloutAudioMedia_MediaAccessEnter();
    access = Access::Held;
}

static void ObserveLeave()
{
    assert(access == Access::Held);
    FalloutAudioMedia_MediaAccessLeave();
    access = Access::Released;
}

#define FalloutAudioMedia_MediaAccessEnter ObserveEnter
#define FalloutAudioMedia_MediaAccessLeave ObserveLeave
#include "media_state.inl"

// The production thread only clears its slot if the command is still current.
static void Finish(int channel, int id2)
{
    assert(access == Access::Idle);
    access = Access::ExpectEnter;
#include "worker_finish.inl"
    assert(access == Access::Released);
    access = Access::Idle;
}
#undef FalloutAudioMedia_MediaAccessLeave
#undef FalloutAudioMedia_MediaAccessEnter

// Only the channel/menu part of the worker's pause decision, before the timer.
static bool WorkerPauseRequested(char flags)
{
#include "worker_pause.inl"
}

template<class Function, class... Args>
static auto Query(Function fn, Args... args)
{
    assert(access == Access::Idle);
    access = Access::ExpectEnter;
    auto result = fn(args...);
    assert(access == Access::Released);
    access = Access::Idle;
    return result;
}

struct Channel
{
    char (*path)[260];
    float *volume, *base, *target, *attenuation;
    char* flags;
    unsigned long* type;
    unsigned *start, *position, *duration, *length, *fade, *end, *tick;
    int* track;

    void Seed(int n) const
    {
        char full[260];
        std::memset(full, '0' + n, 259);
        full[259] = 0;
        TaskQueueInterface::CopyStringToBuffer(*path, sizeof *path, full);
        *volume = *base = *target = *attenuation = static_cast<float>(n);
        *flags = static_cast<char>(n);
        *type = *start = *position = *duration = *length = *fade = *end = *tick = n;
        *track = n;
    }

    void Check(unsigned n, bool cold = false) const
    {
        assert(*volume == n && *base == n && *target == n && *attenuation == n);
        assert(*flags == n && *type == n && *start == n && *position == n);
        assert(*duration == n && *length == n && *fade == n && *end == n && *tick == n);
        assert(*track == static_cast<int>(n));
        if (n)
        {
            for (int i = 0; i < 259; ++i)
                assert((*path)[i] == '0' + n);
            assert((*path)[259] == 0);
        }
        else if (cold)
            for (char c : *path) assert(c == 0);
        else
            assert(std::memcmp(*path, "NONE", 5) == 0);
    }
};

static void CheckMenuCommand(void (__cdecl* command)(), unsigned char expected)
{
    assert(access == Access::Idle);
    access = Access::ExpectEnter;
    command();
    assert(access == Access::Released);
    access = Access::Idle;
    assert(DAT_011dd312 == expected && DAT_011dd313 == 0x31 && DAT_011dcfa5 == 0x80);
}

static void CheckMenuPause(const Channel& first, const Channel& second)
{
    first.Seed(1);
    second.Seed(4);
    DAT_011dd370 = 2;
    FalloutAudioMedia_MediaSetRadio(0x31);
    FalloutAudio_SetMainMenuMusic(0x80);
    assert(!WorkerPauseRequested(*first.flags) && WorkerPauseRequested(*second.flags));
    for (int i = 0; i < 2; ++i)
    {
        CheckMenuCommand(FalloutAudioMedia_MediaMenuPause, 1);
        assert(WorkerPauseRequested(*first.flags));
        first.Check(1);
        second.Check(4);
    }
    FalloutAudioMedia_MediaClear();
    first.Check(0);
    second.Check(0);
    assert(DAT_011dd312 == 1 && WorkerPauseRequested(0));
    assert(DAT_011dcfa5 == 0x80 && DAT_011dd370 == 2);
    for (int i = 0; i < 2; ++i)
    {
        CheckMenuCommand(FalloutAudioMedia_MediaMenuUnPause, 0);
        assert(!WorkerPauseRequested(0) && WorkerPauseRequested(4));
    }
    FalloutAudio_SetMainMenuMusic(0);
    assert(DAT_011dcfa5 == 0 && DAT_011dd313 == 0x31);
    FalloutAudioMedia_MediaSetRadio(0);
    DAT_011dd370 = 0;
}

static void CheckPlayback(const Channel& first, const Channel& second)
{
    const auto radio = FalloutAudioMedia::IsRadioPlaying;
    const auto playing = FalloutAudioMedia_MediaIsPlaying;
    const auto duration = FalloutAudioMedia_MediaGetDuration;
    assert(DAT_011dd313 == 0 && Query(radio) == 0);
    assert(!Query(playing, 0, true) && !Query(playing, 7, false));
    assert(Query(duration, 0) == 0);

    // The override is a raw byte, not a track. Clearing the channels must preserve it.
    FalloutAudioMedia_MediaSetRadio(0x80);
    assert(DAT_011dd313 == 0x80 && Query(radio) == 1);
    assert(!Query(playing, 7, true) && Query(duration, 7) == 0);
    first.Seed(3);
    second.Seed(5);
    FalloutAudioMedia_MediaClear();
    assert(DAT_011dd313 == 0x80 && Query(radio) == 1);
    FalloutAudioMedia_MediaSetRadio(0);
    assert(DAT_011dd313 == 0 && Query(radio) == 0);

    // Each channel needs both a radio type and a nonzero track. The radio
    // query ignores fading, unlike the type-specific and wildcard queries.
    for (const auto& channel : {first, second})
    {
        *channel.type = MEDIATYPE_MEDIA_RADIO;
        assert(Query(radio) == 0 && !Query(playing, 7, true));
        *channel.track = 23;
        *channel.flags = 2;
        assert(Query(radio) == 1);
        assert(!Query(playing, 7, true) && Query(playing, 7, false));
        assert(!Query(playing, 0, true) && Query(playing, 0, false));
        *channel.flags = 8;
        assert(Query(playing, 7, true) && !Query(playing, 7, false));
        assert(Query(playing, 0, true) && !Query(playing, 0, false));
        *channel.flags = static_cast<char>(0x80);
        assert(Query(playing, 7, true) && Query(playing, 7, false));
        assert(!Query(playing, 6, false));
        FalloutAudioMedia_MediaClear();
    }

    // Duration reads the active channel only, even if the other type matches.
    first.Seed(2);
    second.Seed(8);
    *first.duration = 0x80000001u;
    *second.duration = 32000;
    assert(Query(radio) == 0);
    assert(Query(playing, 0, true) && Query(playing, 0, false));
    assert(Query(duration, 0) == 32000 && Query(duration, 8) == 32000);
    assert(Query(duration, 2) == 0);
    DAT_011dd36c = 1;
    assert(Query(duration, 0) == 0x80000001u && Query(duration, 2) == 0x80000001u);
    assert(Query(duration, 8) == 0);
    *first.track = 0;
    assert(Query(duration, 0) == 0 && Query(duration, 2) == 0);
    DAT_011dd36c = 2;
    assert(Query(duration, 0) == 0 && Query(duration, 8) == 0);
    FalloutAudioMedia_MediaClear();
}

static void CheckTrackTimes(const Channel& first, const Channel& second)
{
    // These three queries read different words of the selected channel.
    // A zero type is a wildcard, not a request to search the other channel.
    const auto check = [](MEDIATYPE type, unsigned duration, unsigned subDuration, unsigned position) {
        assert(Query(FalloutAudioMedia_MediaGetDuration, type) == duration);
        assert(Query(FalloutAudioMedia_MediaGetSubDuration, type) == subDuration);
        assert(Query(FalloutAudioMedia_MediaGetPosition, type) == position);
    };
    for (int selector : {0, 1})
    {
        first.Seed(MEDIATYPE_MEDIA_LOCATION);
        second.Seed(MEDIATYPE_MEDIA_DUNGEON);
        DAT_011dd36c = selector;
        const Channel& active = selector ? first : second;
        const auto type = selector ? MEDIATYPE_MEDIA_LOCATION : MEDIATYPE_MEDIA_DUNGEON;
        const auto other = selector ? MEDIATYPE_MEDIA_DUNGEON : MEDIATYPE_MEDIA_LOCATION;
        *active.flags = 0x0a;
        *active.duration = 32000;
        *active.length = 0x80000007u;
        *active.position = 0xf1234567u;
        check(type, 32000, 0x80000007u, 0xf1234567u);
        check(MEDIATYPE_MEDIA_STANDBY, 32000, 0x80000007u, 0xf1234567u);
        check(other, 0, 0, 0);
        *active.track = 0;
        check(type, 0, 0, 0);
        check(MEDIATYPE_MEDIA_STANDBY, 0, 0, 0);
    }
    first.Seed(MEDIATYPE_MEDIA_LOCATION);
    second.Seed(MEDIATYPE_MEDIA_DUNGEON);
    DAT_011dd36c = 2;
    check(MEDIATYPE_MEDIA_STANDBY, 0, 0, 0);
    check(MEDIATYPE_MEDIA_DUNGEON, 0, 0, 0);
    FalloutAudioMedia_MediaClear();
}

static void CheckContendedFinish(const Channel& first, const Channel& second)
{
    HANDLE blocked = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HANDLE retry = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    assert(blocked && retry);
    constexpr DWORD timeout = 2500;
    FalloutAudioMedia_MediaAccessEnter();
    FalloutAudioMedia_MediaAccessEnter();
    first.Seed(5);
    second.Seed(7);
    DAT_011dd370 = 1;
    assert(Query(FalloutAudioMedia::IsRadioPlaying) == 1);

    std::thread worker([&] {
        // Probe each level explicitly; a slow thread is not evidence of blocking.
        assert(!TryEnterCriticalSection(&g_011dd3d8.section));
        assert(SetEvent(blocked));
        assert(WaitForSingleObject(retry, timeout) == WAIT_OBJECT_0);
        assert(!TryEnterCriticalSection(&g_011dd3d8.section));
        assert(SetEvent(blocked));
        Finish(1, 7);
    });
    assert(WaitForSingleObject(blocked, timeout) == WAIT_OBJECT_0);
    FalloutAudioMedia_MediaAccessLeave();
    assert(SetEvent(retry));
    assert(WaitForSingleObject(blocked, timeout) == WAIT_OBJECT_0);
    second.Check(7);
    assert(DAT_011dd370 == 1);
    FalloutAudioMedia_MediaAccessLeave();
    assert(WaitForSingleObject(worker.native_handle(), timeout) == WAIT_OBJECT_0);
    worker.join();
    CloseHandle(blocked);
    CloseHandle(retry);
    assert(DAT_011dd370 == 0);
    first.Check(5);
    second.Check(0);
    assert(Query(FalloutAudioMedia::IsRadioPlaying) == 0);
    FalloutAudioMedia_MediaClear();
}

int main()
{
    const Channel first{&DAT_011dd0f0, &DAT_011dd300, &DAT_011dd304, &DAT_011dd308, &DAT_011dd30c,
                        &DAT_011dd310, &DAT_011dd314, &DAT_011dd318, &DAT_011dd31c, &DAT_011dd320,
                        &DAT_011dd324, &DAT_011dd328, &DAT_011dd32c, &DAT_011dd330, &DAT_011dd334};
    const Channel second{&DAT_011dd1f8, &DAT_011dd338, &DAT_011dd33c, &DAT_011dd340, &DAT_011dd344,
                         &DAT_011dd311, &DAT_011dd348, &DAT_011dd34c, &DAT_011dd350, &DAT_011dd354,
                         &DAT_011dd358, &DAT_011dd35c, &DAT_011dd360, &DAT_011dd364, &DAT_011dd368};
    first.Check(0, true);
    second.Check(0, true);
    assert(DAT_011dd36c == 0 && DAT_011dd370 == 0);
    assert(DAT_011dcfa5 == 0 && DAT_011dd312 == 0 && !WorkerPauseRequested(0));
    CheckPlayback(first, second);
    CheckTrackTimes(first, second);
    CheckMenuPause(first, second);
    CheckContendedFinish(first, second);
    DAT_011dd36c = 1;
    DAT_011dd370 = 4;
    first.Seed(5);
    second.Seed(7);
    Finish(0, 7);
    Finish(1, 5);
    assert(DAT_011dd370 == 2);
    first.Check(5);
    second.Check(7);
    Finish(1, 7);
    first.Check(5);
    second.Check(0);
    second.Seed(7);
    Finish(0, 5);
    assert(DAT_011dd370 == 0);
    first.Check(0);
    second.Check(7);
    assert(DAT_011dd36c == 1);
    first.Seed(5);
    for (int i = 0; i < 2; ++i)
    {
        FalloutAudioMedia_MediaClear();
        first.Check(0);
        second.Check(0);
        assert(DAT_011dd36c == 0);
    }
    std::puts("Win32 media: menu pause, radio, fading, track times, recursive lock, contention, worker cleanup and resets passed");
}
