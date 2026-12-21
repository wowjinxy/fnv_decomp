#include <cassert>
#include <cstddef>
#include <cstdlib>
#include "BSAudio.h"
#include "FalloutAudioMediaState.h"
#include "audio_instance_bodies.inl"

static_assert(sizeof(BSAudio) == 0x38);
static_assert(offsetof(BSAudio, SynchTimer) == 0x14);
static_assert(offsetof(BSAudio, pfnSynchPausedCallback) == 0x30);
static_assert(offsetof(BSAudio, pfnSynchUnPausedCallback) == 0x34);
static_assert(offsetof(BSAudioSyncTimer, m_uiValueAt00) == 0);
static_assert(offsetof(BSAudioSyncTimer, iFlags) == 8);

// A read must not start or dispatch audio. Trap any unrelated virtual call.
void BSAudio::vfn_00() { std::abort(); }
void BSAudio::vfn_04(unsigned int) { std::abort(); }
void BSAudio::vfn_08() { std::abort(); }
void BSAudio::vfn_0c(AudioCallback) { std::abort(); }
BSAudioSettingsCallback BSAudio::GetPfnB() { std::abort(); }
BSGameSound* BSAudio::Create(const char*) { std::abort(); }
void BSAudio::vfn_18(char*) { std::abort(); }
void BSAudio::vf07() { std::abort(); }

static bool WorkerPauseRequested(char flags)
{
#include "audio_worker_pause.inl"
}

static BSAudio* owner;
static unsigned pauses, resumes, observed;

// The callback sees the old flags. Mutate both the pause bit and a separate
// bit to distinguish a post-callback read/modify/write from a cached value.
static void __cdecl OnPause()
{
    ++pauses;
    observed = owner->SynchTimer.iFlags;
    owner->SynchTimer.iFlags = (observed ^ 0x01000000u) & ~1u;
}

static void __cdecl OnResume()
{
    ++resumes;
    observed = owner->SynchTimer.iFlags;
    owner->SynchTimer.iFlags = (observed ^ 0x02000000u) | 1u;
}

static void CheckTimer(BSAudio& audio)
{
    auto& timer = audio.SynchTimer;
    constexpr unsigned other = 0x800000feu;
    timer.iFlags = other;
    assert(!timer.IsPaused() && !audio.IsSynchTimerPaused());
    assert(!audio.pfnSynchPausedCallback && !audio.pfnSynchUnPausedCallback);
    audio.PauseSynchTimer();
    assert(timer.iFlags == (other | 1u) && timer.IsPaused() && audio.IsSynchTimerPaused());
    audio.UnPauseSynchTimer();
    assert(timer.iFlags == other && !timer.IsPaused() && !audio.IsSynchTimerPaused());

    owner = &audio;
    audio.pfnSynchPausedCallback = reinterpret_cast<void*>(OnPause);
    audio.pfnSynchUnPausedCallback = reinterpret_cast<void*>(OnResume);
    audio.PauseSynchTimer();
    assert(pauses == 1 && resumes == 0 && observed == other);
    assert(timer.iFlags == (other | 0x01000001u));
    audio.PauseSynchTimer();
    assert(pauses == 2 && resumes == 0 && observed == (other | 0x01000001u));
    assert(timer.iFlags == (other | 1u));
    audio.UnPauseSynchTimer();
    assert(pauses == 2 && resumes == 1 && observed == (other | 1u));
    assert(timer.iFlags == (other | 0x02000000u));
    audio.UnPauseSynchTimer();
    assert(pauses == 2 && resumes == 2 && observed == (other | 0x02000000u));
    assert(timer.iFlags == other && !audio.IsSynchTimerPaused());
    assert(timer.m_uiValueAt00 == 0x80000007u && timer.m_uiValueAt04 == 93u);
    audio.pfnSynchPausedCallback = audio.pfnSynchUnPausedCallback = nullptr;
    owner = nullptr;
}

int main()
{
    assert(BSAudio::QInstance() == nullptr);
    BSAudio first{}, second{};
    first.SynchTimer = {0x80000007u, 93u, 11u};
    second.SynchTimer = {91u, 0xffffffffu, 0u};
    DAT_011f6d98 = &first;
    assert(BSAudio::QInstance() == &first);
    assert(BSAudio::QInstance()->GetSynchTime() == 0x80000007u);
    DAT_011f6d98 = &second;
    assert(BSAudio::QInstance() == &second);
    assert(BSAudio::QInstance()->GetSynchTime() == 91u);
    assert(first.GetSynchTime() == 0x80000007u);
    second.SynchTimer.m_uiValueAt00 = 0xffffffffu;
    assert(second.GetSynchTime() == 0xffffffffu);
    assert(first.SynchTimer.m_uiValueAt04 == 93u && first.SynchTimer.iFlags == 11u);
    CheckTimer(first); // The current singleton is deliberately not the receiver.
    assert(second.SynchTimer.iFlags == 0);
    assert(DAT_011dd312 == 0 && !WorkerPauseRequested(0));
    second.PauseSynchTimer();
    assert(WorkerPauseRequested(0));
    DAT_011f6d98 = &first;
    assert(!WorkerPauseRequested(0) && !WorkerPauseRequested(8));

    // The channel and menu clauses each short-circuit before reading the timer.
    DAT_011f6d98 = nullptr;
    assert(BSAudio::QInstance() == nullptr);
    assert(WorkerPauseRequested(4));
    DAT_011dd312 = 0x80;
    assert(WorkerPauseRequested(0));
    DAT_011dd312 = 0;
}
