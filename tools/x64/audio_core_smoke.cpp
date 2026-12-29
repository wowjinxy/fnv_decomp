// Isolated Win32 test of the game sources, with an empty manager lifetime.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "audio_sound_map.h"
#include "bsrandom.h"
#include "BSThread.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include "bsrandom_decls.h"
#include "fnv_native_pointer_pool.inl"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
// This test never inserts a scene reference.
class NiRefObject {
public:
    void IncRefCount() { std::abort(); }
    void DecRefCount() { std::abort(); }
    void DecRef() { std::abort(); }
    void AcquireReference() { std::abort(); }
};
class NiAVObject : public NiRefObject {};
#include "fnv_win32_audio_map.inl"

using CritSecA = CRITICAL_SECTION;
const NiPoint3 NiPoint3::ZERO{};
#include "audio_core_bodies.inl"

static_assert(sizeof(void*) == 4, "Win32 manager layout");
static_assert(sizeof(BSAudioManager::StateCritSection) == sizeof(CRITICAL_SECTION));
static_assert(sizeof(MersenneTwister) == 0x9cc, "PC random state");

static CRITICAL_SECTION* stateLock(BSAudioManager& owner)
{
    return reinterpret_cast<CRITICAL_SECTION*>(owner.StateCritSection);
}

BSAudioManager::BSAudioManager() { InitializeCriticalSection(stateLock(*this)); }
BSAudioManager::~BSAudioManager() { DeleteCriticalSection(stateLock(*this)); }

// The fixture owns no live messages or scene objects.
AudioMessageStack::~AudioMessageStack() { assert(!pTop && !iCount); }

static void checkQueries()
{
    BSAudioManager manager;
    auto& map = manager.SoundStateMap;
    assert(!manager.IsValid(1) && !map.GetFirstPos());
    AudioSoundInfo first, second;
    first.m_uiSoundID = 1;
    first.m_fFadeDuration = 0.25f;
    first.m_uiValueAt0C = 7;
    first.m_uiPlaybackFlags = 320;
    second.m_uiSoundID = 5;
    second.m_fFadeDuration = 0.75f;
    second.m_uiValueAt0C = 11;
    second.m_uiPlaybackFlags = 740;
    second.m_bValueAt14 = true;
    using Entry = BSUIntPointerMap::Entry;
    Entry tail{nullptr, 5, &second}, head{&tail, 1, &first}, last{nullptr, 3, nullptr};
    Entry* buckets[] = {nullptr, &head, nullptr, &last};
    auto* owned = map.buckets;
    const auto capacity = map.bucketCount;
    map.bucketCount = 4;
    map.buckets = buckets;
    map.count = 3;
    assert(manager.IsValid(1) && manager.IsValid(5));
    assert(!manager.IsPlaying(1) && manager.IsPlaying(5));
    assert(manager.BSAudioManager_GetVolume(5) == 0.75f);
    assert(manager.BSAudioManager_GetSoundType(5) == 11);
    assert(manager.BSAudioManager_GetDuration(5) == 740);
    second.m_uiSoundID = 1;
    assert(!manager.IsValid(5));
    for (unsigned id : {3u, 9u}) {
        assert(!manager.IsValid(id) && !manager.IsPlaying(id));
        assert(manager.BSAudioManager_GetVolume(id) == 0.0f);
        assert(manager.BSAudioManager_GetDuration(id) == 0);
        assert(manager.BSAudioManager_GetSoundType(id) == 0);
    }
    AudioSoundInfo* value = &second;
    assert(!map.GetAt(9, value) && value == &second);
    auto* pos = map.GetFirstPos();
    for (auto* expected : {&head, &tail, &last}) {
        assert(pos == expected);
        unsigned key;
        map.GetNext(pos, key, value);
        assert(key == expected->m_key && value == expected->m_val);
    }
    assert(!pos);
    map.bucketCount = capacity;
    map.buckets = owned;
    map.count = 0;
}

int main()
{
    checkQueries();
    auto* shared = MersenneTwister::GetRandomGenerator();
    assert(shared == MersenneTwister::GetRandomGenerator());
    MersenneTwister reference;
    shared->BSRandom_Seed(71);
    reference.BSRandom_Seed(71);
    assert(shared->GetRandomUInt(0) == 0);
    for (int i = 0; i < 700; ++i) {
        assert(shared->GetRandomUInt(320) == reference.GetRandomUInt() % 320);
        const float expected = static_cast<float>(reference.GetRandomUInt() * 5.0 / 4294967296.0);
        assert(AudioRandomRange_adf080(0, 5) == expected);
    }
    BSThread worker;
    worker.Initialize(BSThread::MEDIUM_STACK_SIZE, "AudioCoreTest", false);
    assert(WaitForSingleObject(worker.m_pThreadHandle, 5000) == WAIT_OBJECT_0);
    worker.SetSchedulingPriority(1);
    worker.StopAndCloseHandle();
    assert(!worker.m_bThreadStarted && !worker.m_pThreadHandle);
    worker.StopAndCloseHandle();
    std::puts("Audio/Core: queries, collisions, iteration, random stream and thread close passed");
}
