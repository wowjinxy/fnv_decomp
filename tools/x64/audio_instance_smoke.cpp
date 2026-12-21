#include <cassert>
#include <cstddef>
#include <cstdlib>
#include "BSAudio.h"
#include "audio_instance_bodies.inl"

static_assert(sizeof(BSAudio) == 0x38);
static_assert(offsetof(BSAudio, SynchTimer) == 0x14);
static_assert(offsetof(BSAudioSyncTimer, m_uiValueAt00) == 0);

// A read must not start or dispatch audio. Trap any unrelated virtual call.
void BSAudio::vfn_00() { std::abort(); }
void BSAudio::vfn_04(unsigned int) { std::abort(); }
void BSAudio::vfn_08() { std::abort(); }
void BSAudio::vfn_0c(AudioCallback) { std::abort(); }
BSAudioSettingsCallback BSAudio::GetPfnB() { std::abort(); }
BSGameSound* BSAudio::Create(const char*) { std::abort(); }
void BSAudio::vfn_18(char*) { std::abort(); }
void BSAudio::vf07() { std::abort(); }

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
    DAT_011f6d98 = nullptr;
    assert(BSAudio::QInstance() == nullptr);
}
