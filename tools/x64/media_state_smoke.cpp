// Compiled with production storage, copy, reset, per-channel teardown and queries.
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "FalloutAudioMedia.h"
#include "FalloutAudioMediaState.h"
#include "fnv_native_task_interface.h"

// In the media unit this name denotes PC 00830470 (enter), not the Windows API.
enum class Access { Idle, ExpectEnter, Held, Released };
static Access access = Access::Idle;

unsigned long GetCurrentThreadId()
{
    assert(access == Access::ExpectEnter);
    access = Access::Held;
    return 0;
}

void FalloutAudioMedia_MediaAccessLeave()
{
    assert(access == Access::Held);
    access = Access::Released;
}

#include "media_state.inl"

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

// The production thread only clears its slot if the command is still current.
static void Finish(int channel, int id2)
{
#include "worker_finish.inl"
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
    assert(DAT_011dd36c == 0);
    CheckPlayback(first, second);
    DAT_011dd36c = 1;
    first.Seed(5);
    second.Seed(7);
    Finish(0, 7);
    Finish(1, 5);
    first.Check(5);
    second.Check(7);
    Finish(1, 7);
    first.Check(5);
    second.Check(0);
    second.Seed(7);
    Finish(0, 5);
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
    std::puts("Win32 media: radio, fading, duration, lock order, full paths, stale commands and resets passed");
}
