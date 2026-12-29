#!/usr/bin/env python3
"""Run the Win32 audio queue producer with the native pool, state map and allocator."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator
from test_audio_core import selected_bodies
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree
from x86_audio_fade import HANDLES, MANAGER


PARTS = {
    'src/bsaudio/bsaudiomanager.cpp': ('SoundMessageRecord* BSAudioManager::AudioMessageStack_Pop(',),
    MANAGER: ('bool BSAudioManager::IsPlaying(', 'void BSAudioManager::BSAudioManager_ComposeMessage(',
              'bool BSAudioManager::BSAudioManager_Play(', 'bool BSAudioManager::BSAudioManager_Stop(',
              'bool BSAudioManager::BSAudioManager_Release('),
    HANDLES: ('bool BSSoundHandle::Stop(',),
    'src/bsaudio/bsaudio.cpp': ('bool BSSoundHandle::Release(',),
    'src/bscore/bsmap_h_unit.cpp': ('bool BSUIntPointerMap::GetAt(',),
}

PREFIX = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define FNV64_NIPOINTER_INLINE_BODIES
#include <windows.h>
#include <cassert>
#include <initializer_list>
#include "audio_sound_map.h"
#include "bs_pooled_pointer_list.h"
#include "AutoMemContext.h"
#include "fnv_native_allocator.h"
#include "fnv_native_pointer_pool.inl"

using CritSecA = CRITICAL_SECTION;
struct BSAudio { unsigned pad; bool bAudioEnabled, bInitialized; };
static BSAudio audio{};
static BSAudio* DAT_011f6d98 = &audio;
NiPoint3::NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
const NiPoint3 NiPoint3::ZERO(0, 0, 0);

class NiRefObject {
public:
    int refs = 1, acquired = 0, released = 0;
    void AcquireReference() { ++refs; ++acquired; }
    void DecRef();
    void IncRefCount() { AcquireReference(); }
    void DecRefCount() { DecRef(); }
};
class NiAVObject : public NiRefObject {};
#include "NiPointer.h"
#define FNV_AUDIO_MESSAGE_SMOKE
void NiObjectGarbage_Add(NiRefObject*) { assert(false); }
#include "fnv_audio_message.inl"
#include "fnv_audio_message_stack.inl"

static CritSecA* activeLock;
// Supply only the singleton lookup; exercise both actual handle methods.
static BSAudioManager* current;
static int lookups;
BSAudioManager& BSAudioManager::GetRandomGenerator() { ++lookups; return *current; }
BSSoundHandle::BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(true), eState(ASSUMED_STATE_PLAYING) {}
BSSoundHandle::~BSSoundHandle() = default;
static SoundMessageRecord* watched;
static NiAVObject *oldObject, *incoming;
void NiRefObject::DecRef()
{
    if (this == oldObject) {
        assert(watched->sceneObject == oldObject && incoming->refs == 4);
        assert(watched->type == 26 && watched->vector[0] == 0);
        assert(FnvMemory::Context() == 11 && activeLock->RecursionCount == 1);
    }
    ++released;
    --refs;
    assert(refs > 0);
}

BSAudioManager::BSAudioManager() : iMessageListIndex(0), iMessageProcessingListIndex(1)
{
    activeLock = reinterpret_cast<CritSecA*>(MessageCritSection);
    InitializeCriticalSection(activeLock);
    InitializeCriticalSection(reinterpret_cast<CritSecA*>(StateCritSection));
}
BSAudioManager::~BSAudioManager()
{
    auto* state = reinterpret_cast<CritSecA*>(StateCritSection);
    assert(Messages[0].Empty() && Messages[1].Empty() && !FreeMessages.iCount);
    assert(!state->RecursionCount && !activeLock->RecursionCount);
    DeleteCriticalSection(state);
    DeleteCriticalSection(activeLock);
}
'''

TEST = r'''
int main()
{
    BSAudioManager manager;
    auto& free = manager.FreeMessages;
    auto& a = manager.Messages[0];
    auto& b = manager.Messages[1];
    int saved = FnvMemory::SetContext(53);
    free.bBottomless = true;
    audio.bAudioEnabled = true;
    assert(manager.BSAudioManager_Play(7, true));
    assert(a.Empty() && b.Empty() && !free.iCount);
    audio.bAudioEnabled = false;
    audio.bInitialized = true;
    free.bBottomless = false;
    assert(manager.BSAudioManager_Play(7, true));
    assert(a.Empty() && b.Empty() && FnvMemory::Context() == 53 && !activeLock->RecursionCount);

    // IsPlaying short-circuits; a collision in the same bucket must not.
    AudioSoundInfo info{7, 0, 0, 0, 0, true};
    BSUIntPointerMap::Entry hit{nullptr, 7, &info};
    BSUIntPointerMap::Entry* buckets[] = {&hit};
    manager.SoundStateMap.bucketCount = manager.SoundStateMap.count = 1;
    manager.SoundStateMap.buckets = buckets;
    free.bBottomless = true;
    assert(manager.BSAudioManager_Play(7, true) && a.Empty());
    assert(manager.BSAudioManager_Play(8, true));
    assert(a.m_kItemCount.m_uiCount == 2 && b.Empty());
    assert(a.m_pkHead->m_pkNext == a.m_pkTail && a.m_pkTail->m_pkPrev == a.m_pkHead);
    auto* loop = a.PopFront();
    auto* play = a.PopFront();
    assert(loop->type == 0x2d && play->type == 1);
    assert(loop->id == 8 && play->id == 8 && !loop->argument1 && !loop->argument2);
    assert(!play->sceneObject && !play->vector[0] && !play->vector[1] && !play->vector[2]);
    free.Push(play);
    free.Push(loop);
    info.playing = false;
    assert(manager.BSAudioManager_Play(7, false));
    assert(a.PopFront() == loop && loop->id == 7 && loop->type == 1 && a.Empty());
    delete loop;

    manager.iMessageListIndex = 1;
    manager.iMessageProcessingListIndex = 0;
    NiAVObject old, next;
    oldObject = &old;
    incoming = &next;
    watched = play;
    play->SetObject(&old);
    {
        NiPointer<NiAVObject> arg(&next);
        manager.BSAudioManager_ComposeMessage(26, 17, -3, 3002, arg, NiPoint3(3, 4, 5));
        assert(old.refs == 1 && old.released == 1 && next.refs == 3);
        assert(b.PopFront() == play && a.Empty() && !free.iCount);
        assert(play->sceneObject == &next && play->id == 17);
        assert(play->argument1 == -3 && play->argument2 == 3002);
        assert(play->vector[0] == 3 && play->vector[1] == 4 && play->vector[2] == 5);
        int before = next.acquired;
        free.Push(play);
        manager.BSAudioManager_ComposeMessage(27, 18, 4, 5, arg, NiPoint3::ZERO);
        assert(b.PopFront() == play && next.refs == 3 && next.acquired == before + 2);
        play->SetObject(nullptr);
        delete play;
    }
    assert(next.refs == 1 && next.acquired == next.released);
    current = &manager;
    BSSoundHandle handle;
    assert(!handle.Stop() && !handle.Release() && !lookups);
    assert(handle.eState == BSSoundHandle::ASSUMED_STATE_PLAYING);
    const unsigned id = 0x80000042;
    handle.iSoundID = id;
    assert(!handle.Stop() && handle.iSoundID == id);
    assert(handle.eState == BSSoundHandle::ASSUMED_STATE_STOPPED);
    assert(handle.Release() && handle.iSoundID == ~0u && lookups == 2);
    assert(!handle.Release() && lookups == 2 && a.Empty());
    for (unsigned type : {4u, 0x26u}) {
        auto* msg = b.PopFront();
        assert(msg && msg->type == type && unsigned(msg->id) == id);
        assert(!msg->argument1 && !msg->argument2 && !msg->sceneObject);
        assert(!msg->vector[0] && !msg->vector[1] && !msg->vector[2]);
        delete msg;
    }
    audio.bInitialized = false;
    handle.iSoundID = id;
    assert(!handle.Stop() && handle.Release() && handle.iSoundID == ~0u && b.Empty());
    assert(FnvMemory::Context() == 53);
    FnvMemory::SetContext(saved);
}
'''


def run(sources=None):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-queue-') as folder:
        out = Path(folder)
        if sources is None:
            sources = out / 'sources'
            prepare_selected_tree(ROOT, sources, PARTS, 'x86')
        (out / 'test.cpp').write_text(PREFIX + selected_bodies(sources, PARTS) + TEST, encoding='ascii')
        allocator = compile_allocator(cl, env, out, sources)
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', '/' + opt,
                            '/I' + str(sources / 'include'), '/I' + str(sources / 'src/bsaudio'),
                            '/I' + str(sources / 'src/bscore'), '/I' + str(ROOT / 'tools/x64'),
                            'test.cpp', allocator, '/Fe:' + str(image)], cwd=out, env=env, check=True)
            subprocess.run([image], cwd=out, env=env, timeout=10, check=True)
            release_image(image)
            print('Win32', opt, 'audio queue passed')


if __name__ == '__main__':
    run()
