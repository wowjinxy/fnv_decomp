// Win32 media math without a playback device or a live sound manager.
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "BSAudio.h"
#include "BSAudioManager.h"
#include "FalloutMediaVolume.h"
#include "MEDIATYPE.h"
#include "fnv_setting_globals.h"
#include "media_volume_bodies.inl"

static_assert(offsetof(BSAudioManager, fMasterVolume) == 0x140);
static_assert(offsetof(BSAudioManager, fMusicVolume) == 0x150);
static_assert(offsetof(BSAudioManager, fRadioVolume) == 0x154);
static_assert(FalloutMediaVolume::Minimum == 0.0001f);
static_assert(offsetof(AudioAttenuation, first) == 0x20c && offsetof(AudioAttenuation, second) == 0x20e);
static_assert(offsetof(AudioAttenuation, third) == 0x210 && offsetof(AudioAttenuation, fourth) == 0x212);
static_assert(offsetof(AudioAttenuation, fifth) == 0x214 && sizeof(short) == 2);

// Supply only manager storage and the main-menu setting. Unrelated virtual
// dispatch would mean that a volume read attempted to start the audio system.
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

static int WorkerMillibels(float volumeA)
{
#include "worker_millibels.inl"
}

static void CheckMath()
{
    assert(std::fabs(log_0082ffd0(0.347f) + 0.45967053f) < 1e-7f);
    assert(std::fabs(pow_004dd130(3.125f, 1.75f) - 7.344928f) < 1e-6f);
    assert(powf_004dd150(2.0f, -3.0f) == 0.125f);
    const float cutoff = 0.0001f;
    assert(WorkerMillibels(0.0f) == -10000);
    assert(WorkerMillibels(std::nextafter(cutoff, 0.0f)) == -10000);
    assert(WorkerMillibels(cutoff) == -8000);
    assert(WorkerMillibels(std::nextafter(cutoff, 1.0f)) == -8000);
    assert(WorkerMillibels(0.347f) == -919); // Negative fractional result truncates toward zero.
    assert(WorkerMillibels(1.0f) == 0);
}

static void CheckAttenuationFields()
{
    constexpr struct
    {
        unsigned short input[5];
        short expected[5];
    } cases[] = {
        {{0, 1, 10, 100, 1000}, {5000, 4000, 2000, 0, -2000}},
        {{2, 37, 99, 101, 65535}, {3397, 863, 8, -8, -5632}},
        // 5188 and 9977 distinguish the PC's rounded float logarithm and
        // double-precision scale from all-double and all-float arithmetic.
        {{5188, 9977, 0, 32768, 50}, {-3430, -3997, 5000, -5030, 602}},
    };
    for (const auto& test : cases)
    {
        struct Guarded
        {
            AudioAttenuation value;
            unsigned char guard[4];
        } actual;
        std::memset(&actual, 0xa5, sizeof actual);
        unsigned char expected[sizeof actual];
        std::memset(expected, 0xa5, sizeof expected);
        std::memcpy(expected + 0x20c, test.expected, sizeof test.expected);
        const auto& x = test.input;
        actual.value.SetAttenuationValues(x[0], x[1], x[2], x[3], x[4]);
        assert(std::memcmp(&actual, expected, sizeof actual) == 0);
    }
}

int main()
{
    CheckMath();
    CheckAttenuationFields();
    BSAudio audio{};
    DAT_011f6d98 = &audio;
    assert(BSAudio::QInstance() == &audio);
    auto& manager = BSAudioManager::GetRandomGenerator();
    manager.fMasterVolume = 0.25f;
    manager.fMusicVolume = 0.5f;
    manager.fRadioVolume = 0.125f;

    // PC 00AD7AE0 reads the radio level despite its legacy GetMusicVolume name.
    assert(std::fabs(ComputeAttenuatedVolume(MEDIATYPE_MEDIA_RADIO, 0) - 0.03125f) < 1e-7f);
    assert(std::fabs(ComputeAttenuatedVolume(MEDIATYPE_MEDIA_MAINMENU, 0) - 0.1875f) < 1e-7f);
    *g_011dd084.Float() = 0.25f;
    assert(std::fabs(ComputeAttenuatedVolume(MEDIATYPE_MEDIA_MAINMENU, 0) - 0.0625f) < 1e-7f);
    for (int type : {-1, 0, 1, 2, 3, 4, 5, 6, 9})
        assert(std::fabs(ComputeAttenuatedVolume(type, 0) - 0.125f) < 1e-7f);

    // A 20 dB boost saturates before master gain. Fractional attenuation
    // follows 0.37 * 10^(-7.25 / 20) * 0.61, not a linear subtraction.
    assert(ComputeAttenuatedVolume(MEDIATYPE_MEDIA_RADIO, 20.0f) == 0.25f);
    manager.fRadioVolume = 0.37f;
    manager.fMasterVolume = 0.61f;
    assert(std::fabs(ComputeAttenuatedVolume(MEDIATYPE_MEDIA_RADIO, -7.25f) - 0.09795612f) < 1e-7f);

    // Amplify the -100 dB floor above the final minimum to test both clamps.
    manager.fMasterVolume = 30.0f;
    assert(std::fabs(ComputeAttenuatedVolume(2, -200.0f) - 0.0003f) < 1e-9f);
    manager.fMusicVolume = 0;
    assert(std::fabs(ComputeAttenuatedVolume(2, 0) - 0.0003f) < 1e-9f);
    manager.fMusicVolume = 1;
    manager.fMasterVolume = 0;
    assert(ComputeAttenuatedVolume(2, 0) == 0.0001f);
    manager.fMasterVolume = 123.0f;
    assert(ComputeAttenuatedVolume(2, 0) == 100.0f);
    DAT_011f6d98 = nullptr;
}
