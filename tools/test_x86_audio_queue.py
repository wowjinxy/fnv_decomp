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
    'src/bsaudio/bsaudiomanager.cpp': ('SoundMessageRecord* BSAudioManager::AudioMessageStack_Pop(',
                                     'BSAudioManager& BSAudioManager::GetRandomGenerator(',
                                     'void BSAudioManager::Update(',
                                     'void BSAudioManager::BSAudioManager_Process(',
                                     'void BSAudioManager::ProcessAudioQueue(',
                                     'BSAudioManagerThread::BSAudioManagerThread()',
                                     'BSAudioManagerThread::~BSAudioManagerThread()',
                                     'void BSAudioManagerThread::Suspended()',
                                     'void BSAudioManager::StartAudioThread('),
    MANAGER: ('template <class T> inline NiPointer<T>::NiPointer()',
              'template <class T> inline NiPointer<T>::NiPointer(T* pkNew)',
              'template <class T> inline NiPointer<T>::NiPointer(const NiPointer& rhs)',
              'template <> inline NiPointer<NiAVObject>::~NiPointer()',
              'template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew)',
              'BSAudioManager::BSAudioManager()', 'BSAudioManager::~BSAudioManager()',
              'inline void BSSemaphore_adf080::Signal()', 'inline void BSSemaphore_adf080::Wait()',
              'void BSAudioManagerThread::Wakeup()', 'void BSAudioManager::SuspendAudioThread()',
              'void BSAudioManager::StopAudioThread()',
              'void BSAudioManager::BSAudioManager_SynchVoiceStates(',
              'void BSAudioManager::BSAudioManager_FreeMessage(',
              'bool BSAudioManager::IsPlaying(', 'void BSAudioManager::BSAudioManager_ComposeMessage(',
              'bool BSAudioManager::BSAudioManager_Play(', 'bool BSAudioManager::BSAudioManager_Stop(',
              'bool BSAudioManager::BSAudioManager_Release('),
    HANDLES: ('bool BSSoundHandle::Stop(',),
    'src/bsaudio/bsaudio.cpp': ('bool BSSoundHandle::Release(', 'inline bool BSAudio::IsAudioEnabled()',
                              'void BSAudio::SetUseMultipleThreads('),
    'src/bscore/bsmap_h_unit.cpp': ('bool BSUIntPointerMap::GetAt(',
                                   'BSUIntPointerMap::Entry* BSUIntPointerMap::GetFirstPos(',
                                   'void BSUIntPointerMap::GetNext('),
}

PREFIX = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "fnv_x64.h"
#include "BSAudioManagerThread.h"
#include <cassert>
#include <initializer_list>
#include "audio_sound_map.h"
#include "bs_pooled_pointer_list.h"
#include "AutoMemContext.h"
#include "fnv_native_allocator.h"
#include "fnv_native_pointer_pool.inl"

using CritSecA = CRITICAL_SECTION;
struct AudioHelperB { void BSAudioManager_ProcessSoundUpdates(); };
struct TestTimer { void BSAudioSynchTimer_Update(); };
struct BSAudio {
    unsigned pad;
    bool bAudioEnabled, bInitialized, bMultiThread;
    TestTimer SynchTimer;
    void Precache(char*, unsigned);
    bool IsAudioEnabled() const;
    void SetUseMultipleThreads(bool);
};
using MemContextScope = AutoMemContext;
struct TestSetting { union { bool b; int i; } uValue; };
static TestSetting g_011f6dfc{}, g_011f6ee0{};
void __cdecl SetDebuggerThreadName(unsigned long, const char*);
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
static SoundMessageRecord* recycling;
static NiAVObject* expectedGarbage;
void NiObjectGarbage_Add(NiRefObject* object) {
    assert(object == expectedGarbage && object->refs == 2);
    assert(recycling && !recycling->sceneObject && recycling->type == 42);
    expectedGarbage = nullptr;
}
#include "fnv_audio_message.inl"
#include "fnv_audio_message_stack.inl"

static CritSecA* activeLock;
BSSoundHandle::BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(true), eState(ASSUMED_STATE_PLAYING) {}
BSSoundHandle::~BSSoundHandle() = default;
static SoundMessageRecord* watched;
static NiAVObject *oldObject, *incoming;
static BSAudioManager* destroying;
static NiAVObject* owned;
void NiRefObject::DecRef()
{
    if (this == owned) {
        const auto& map = destroying->MovingRefrList;
        assert(map.count == 1 && !map.buckets[8]);
        assert(!destroying->CacheLoadTaskList.m_pkHead && !destroying->CachedSoundList.m_pkHead);
        assert(destroying->SoundStateMap.count == 1 && destroying->FreeMessages.iCount == 1);
    }
    if (this == oldObject) {
        assert(watched->sceneObject == oldObject && incoming->refs == 4);
        assert(watched->type == 26 && watched->vector[0] == 0);
        assert(FnvMemory::Context() == 11 && activeLock->RecursionCount == 1);
    }
    ++released;
    --refs;
    assert(refs > 0);
}

'''

TEST = r'''
#include "fnv_win32_audio_map.inl"

// Only replace the playback loop. Exercise the actual start, producer,
// suspend/acknowledge, resume and shutdown operations with a Windows worker.
static HANDLE ready;
static void checkCommand(SoundMessageRecord* msg, unsigned expected)
{
    assert(msg && msg->type == expected && !msg->id && !msg->argument1 && !msg->argument2);
    assert(!msg->sceneObject && !msg->vector[0] && !msg->vector[1] && !msg->vector[2]);
    delete msg;
}

unsigned BSAudioManagerThread::ThreadProc()
{
    doneSemaphore30.Wait();
    waiting48 = false;
    auto& queue = BSAudioManager::GetRandomGenerator().Messages[0];
    for (unsigned code : {0x35u, 0x34u}) {
        assert(SetEvent(ready));
        SoundMessageRecord* msg = nullptr;
        while (!msg) {
            EnterCriticalSection(activeLock);
            if (!queue.Empty())
                msg = queue.PopFront();
            LeaveCriticalSection(activeLock);
            if (!msg)
                Sleep(1);
        }
        checkCommand(msg, code);
        if (code == 0x35)
            Suspended();
    }
    waiting48 = true;
    workSemaphore3c.Signal();
    return 0;
}

static void checkWorker(BSAudioManager& manager)
{
    BSAudioManagerThread worker;
    manager.pUpdateThread = &worker;
    audio.bAudioEnabled = false;
    audio.SetUseMultipleThreads(true);
    audio.bAudioEnabled = true;
    audio.SetUseMultipleThreads(true); // setting disabled
    assert(!worker.m_pThreadHandle && !audio.bMultiThread);
    g_011f6dfc.uValue.b = audio.bInitialized = true;
    ready = CreateEventW(nullptr, false, false, nullptr);
    assert(ready);
    audio.SetUseMultipleThreads(true);
    assert(WaitForSingleObject(ready, 2000) == WAIT_OBJECT_0);
    auto handle = worker.m_pThreadHandle;
    HANDLE join;
    auto process = GetCurrentProcess();
    assert(DuplicateHandle(process, handle, process, &join, SYNCHRONIZE, false, 0));
    assert(audio.bMultiThread && manager.dwAudioThreadID == worker.m_uiCreatedThreadId);
    assert(handle && worker.m_bThreadStarted && !worker.waiting48);
    audio.SetUseMultipleThreads(true);
    worker.Wakeup();
    assert(!worker.doneSemaphore30.count);
    g_011f6dfc.uValue.b = false; // may still disable
    audio.SetUseMultipleThreads(false);
    assert(!audio.bMultiThread && worker.waiting48);
    // The PC signals before incrementing the count. Only inspect the
    // counter after joining; the semaphore itself must be consumed now.
    assert(WaitForSingleObject(worker.workSemaphore3c.semaphore, 0) == WAIT_TIMEOUT);
    audio.SetUseMultipleThreads(false);
    assert(worker.m_pThreadHandle == handle && worker.m_bThreadStarted);
    g_011f6dfc.uValue.b = true;
    audio.SetUseMultipleThreads(true);
    assert(WaitForSingleObject(ready, 2000) == WAIT_OBJECT_0);
    assert(!worker.waiting48 && worker.m_pThreadHandle == handle);
    manager.StopAudioThread();
    assert(WaitForSingleObject(join, 2000) == WAIT_OBJECT_0);
    assert(!worker.m_pThreadHandle && !worker.m_bThreadStarted && worker.waiting48);
    assert(!worker.doneSemaphore30.count && !worker.workSemaphore3c.count);
    assert(!worker.m_pThreadHandle && worker.m_uiCreatedThreadId == manager.dwAudioThreadID);
    CloseHandle(join);
    CloseHandle(ready);
    manager.pUpdateThread = nullptr;
    manager.StartAudioThread();
    manager.SuspendAudioThread();
    manager.StopAudioThread();
    auto& queue = manager.Messages[0];
    checkCommand(queue.PopFront(), 0x35);
    checkCommand(queue.PopFront(), 0x34);
    assert(queue.Empty());
    audio.bMultiThread = audio.bInitialized = false;
}

static void checkMaps()
{
    NiAVObject x, y;
    AudioSoundInfo info{};
    void* tables[4];
    {
        BSAudioManager local;
        BSUIntPointerMap* maps[] = {&local.SoundList, &local.SoundStateMap,
                                    &local.StateUpdateMap, &local.MovingRefrList};
        for (unsigned i = 0; i < 4; ++i) {
            auto* map = maps[i];
            assert(map->bucketCount == 37 && !map->count && !map->GetFirstPos());
            tables[i] = map->buckets;
            assert(FnvMemory::Size(tables[i]) >= 37 * sizeof(void*));
            for (unsigned j = 0; j < i; ++j)
                assert(tables[i] != tables[j]);
        }
        local.SoundStateMap.SetAt(4, &info);
        auto& refs = local.MovingRefrList;
        refs.SetAt(8, &x);
        refs.SetAt(45, &y);
        assert(x.refs == 2 && y.refs == 2 && refs.count == 2);
        refs.SetAt(8, &y);
        assert(x.refs == 1 && y.refs == 3);
        {
            auto* pos = refs.GetFirst();
            NiPointer<NiAVObject> value;
            unsigned key;
            refs.GetNext(pos, key, value);
            assert(key == 45 && value.m_pObject == &y && pos);
            assert(refs.RemoveAt(45) && !refs.RemoveAt(45));
            refs.GetNext(pos, key, value);
            assert(key == 8 && !pos && value.m_pObject == &y);
            assert(!refs.GetAt(45, value) && value.m_pObject == &y);
        }
        assert(y.refs == 2);
        local.CacheLoadTaskList.Push(nullptr);
        local.CachedSoundList.Push(nullptr);
        local.FreeMessages.Push(SoundMessageRecord::Allocate());
        destroying = &local;
        owned = &y;
    }
    destroying = nullptr;
    owned = nullptr;
    assert(x.refs == 1 && y.refs == 1);
    for (auto* table : tables)
        assert(!FnvMemory::Size(table));
}

static unsigned precached, timerTicks, updates, dispatched;
void BSAudio::Precache(char* name, unsigned flags)
{
    static const char* names[] = {"UIMenuMode", "UIMenuFocus", "UIMenuCancel", "UIMenuTab",
        "UIMenuOK", "UIMenuPrevNext", "WPNRifleAssaultFire3D", "FXBulletImpactConc",
        "UILoadScreenMicroFiche01", "UILoadScreenInitial"};
    static const unsigned values[] = {0, 0x20000, 0x20001, 0x20000, 0x20001, 1, 0x102, 0x102, 0x101, 0x101};
    assert(this == &audio && precached < 10 && !strcmp(name, names[precached]));
    assert(flags == values[precached++]);
}
void TestTimer::BSAudioSynchTimer_Update() { ++timerTicks; }
void AudioHelperB::BSAudioManager_ProcessSoundUpdates()
{
    auto& mgr = BSAudioManager::GetRandomGenerator();
    assert(reinterpret_cast<void*>(this) == &mgr);
    assert(reinterpret_cast<CritSecA*>(mgr.ProcessingCritSection)->RecursionCount == 1);
    assert(timerTicks == updates + 1);
    ++updates;
}
bool BSAudioManager::ProcessMessage_00adf080(SoundMessageRecord* msg)
{
    assert(msg->type == 42 + dispatched++);
    assert(!activeLock->RecursionCount);
    return msg->type == 43;
}

static void checkUpdate(BSAudioManager& mgr)
{
    alignas(BSSoundInfo) unsigned char bytes[sizeof(BSSoundInfo)];
    memset(bytes, 0x51, sizeof(bytes));
    auto* record = ::new (bytes) BSSoundInfo;
    assert(!record->m_uiSoundID && !record->m_fSoundVolume && !record->m_uiValueAt0C);
    assert(!record->m_uiPlaybackFlags && !record->m_bValueAt14);
    auto& data = record->m_kAudioDefinition;
    assert(data.pName == data.Name && data.pFileName == data.FileName);
    assert(!data.Name[0] && !data.FileName[0]);
    record->m_uiSoundID = 7;
    record->m_fFadeDuration = 0.5f;
    record->m_bValueAt14 = true;
    memcpy(data.Name, "hit", 4);
    memcpy(data.FileName, "hit.wav", 8);
    auto* live = new BSSoundInfo(record);
    record->~BSSoundInfo();
    assert(live->m_kAudioDefinition.pName == live->m_kAudioDefinition.Name);
    assert(live->m_kAudioDefinition.pFileName == live->m_kAudioDefinition.FileName);
    assert(!strcmp(live->m_kAudioDefinition.Name, "hit"));
    assert(!strcmp(live->m_kAudioDefinition.FileName, "hit.wav"));

    mgr.SoundStateMap.SetAt(7, new BSSoundInfo);
    mgr.SoundStateMap.SetAt(44, new BSSoundInfo);
    mgr.StateUpdateMap.SetAt(44, new BSSoundInfo);
    mgr.StateUpdateMap.SetAt(7, live);
    audio.bMultiThread = true;
    mgr.Update(false);
    BSSoundInfo* current = nullptr;
    assert(!timerTicks && !updates && precached == 10 && mgr.bPrecacheCompleted);
    assert(!mgr.StateUpdateMap.count && mgr.SoundStateMap.count == 1);
    assert(mgr.SoundStateMap.GetAt(7, current) && current == live && mgr.IsPlaying(7));
    assert(!mgr.SoundStateMap.GetAt(44, current));
    mgr.StateUpdateMap.SetAt(7, new BSSoundInfo);
    audio.bMultiThread = false;

    NiAVObject actor;
    expectedGarbage = &actor;
    recycling = new SoundMessageRecord;
    recycling->type = 42;
    recycling->id = 7;
    recycling->argument1 = 9;
    recycling->vector[0] = 1;
    recycling->SetObject(&actor);
    mgr.Messages[1].Push(recycling);
    auto* stop = new SoundMessageRecord;
    stop->type = 43;
    mgr.Messages[1].Push(stop);
    mgr.Update(true);
    assert(!mgr.SoundStateMap.count && !mgr.StateUpdateMap.count);
    assert(dispatched == 2 && timerTicks == 1 && updates == 1);
    assert(mgr.GarbageMessages.iCount == 1 && mgr.iMessageProcessingListIndex == 1);
    assert(!mgr.FreeMessages.iCount && actor.refs == 2);
    delete stop;
    mgr.Update(false);
    assert(!mgr.GarbageMessages.iCount && !expectedGarbage && actor.refs == 1);
    assert(actor.acquired == 2 && actor.released == 2 && mgr.FreeMessages.iCount == 1);
    assert(mgr.iMessageListIndex == 1 && mgr.iMessageProcessingListIndex == 0);
    assert(mgr.FreeMessages.Pop() == recycling);
    checkCommand(recycling, 0);
    recycling = nullptr;
    mgr.Update(false);
    assert(mgr.iMessageListIndex == 0 && mgr.iMessageProcessingListIndex == 1);
    assert(precached == 10 && timerTicks == 3 && updates == 3);
}

int main()
{
    checkMaps();
    auto& manager = BSAudioManager::GetRandomGenerator();
    assert(&manager == &BSAudioManager::GetRandomGenerator());
    assert(!manager.pUpdateThread && !manager.pPauseEntries && !manager.iPauseListSize);
    assert(manager.iNextID == 1 && !manager.iMessageListIndex && manager.iMessageProcessingListIndex == 1);
    assert(!manager.bIgnoreGlobalTimeMultiplier && !manager.fMasterVolume && !manager.fRadioSecondaryVolume);
    activeLock = reinterpret_cast<CritSecA*>(manager.MessageCritSection);
    checkUpdate(manager);
    for (auto* bytes : {manager.MessageCritSection, manager.StateCritSection, manager.CacheCritSection,
                        manager.ProcessingCritSection, manager.CacheLoadTaskCritSection}) {
        auto* lock = reinterpret_cast<CritSecA*>(bytes);
        assert(TryEnterCriticalSection(lock));
        LeaveCriticalSection(lock);
    }
    auto& free = manager.FreeMessages;
    auto& a = manager.Messages[0];
    auto& b = manager.Messages[1];
    int saved = FnvMemory::SetContext(53);
    free.bBottomless = true;
    checkWorker(manager);
    assert(FnvMemory::Context() == 53);
    audio.bAudioEnabled = true;
    assert(manager.BSAudioManager_Play(7, true));
    assert(a.Empty() && b.Empty() && !free.iCount);
    audio.bAudioEnabled = false;
    audio.bInitialized = true;
    free.bBottomless = false;
    assert(manager.BSAudioManager_Play(7, true));
    assert(a.Empty() && b.Empty() && FnvMemory::Context() == 53 && !activeLock->RecursionCount);

    // IsPlaying short-circuits; a collision in the same bucket must not.
    AudioSoundInfo info;
    info.m_uiSoundID = 7;
    info.m_bValueAt14 = true;
    manager.SoundStateMap.SetAt(7, &info);
    free.bBottomless = true;
    assert(manager.BSAudioManager_Play(7, true) && a.Empty());
    assert(manager.BSAudioManager_Play(44, true));
    assert(a.m_kItemCount.m_uiCount == 2 && b.Empty());
    assert(a.m_pkHead->m_pkNext == a.m_pkTail && a.m_pkTail->m_pkPrev == a.m_pkHead);
    auto* loop = a.PopFront();
    auto* play = a.PopFront();
    assert(loop->type == 0x2d && play->type == 1);
    assert(loop->id == 44 && play->id == 44 && !loop->argument1 && !loop->argument2);
    assert(!play->sceneObject && !play->vector[0] && !play->vector[1] && !play->vector[2]);
    free.Push(play);
    free.Push(loop);
    info.m_bValueAt14 = false;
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
    assert(manager.SoundStateMap.RemoveAt(7));
    BSSoundHandle handle;
    assert(!handle.Stop() && !handle.Release() && b.Empty());
    assert(handle.eState == BSSoundHandle::ASSUMED_STATE_PLAYING);
    const unsigned id = 0x80000042;
    handle.iSoundID = id;
    assert(!handle.Stop() && handle.iSoundID == id);
    assert(handle.eState == BSSoundHandle::ASSUMED_STATE_STOPPED);
    assert(handle.Release() && handle.iSoundID == ~0u);
    assert(!handle.Release() && a.Empty());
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
    assert(!activeLock->RecursionCount && !reinterpret_cast<CritSecA*>(manager.StateCritSection)->RecursionCount);
    assert(a.Empty() && !free.iCount);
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
            prepare_selected_tree(ROOT, sources, [*PARTS, 'src/bscore/console/bsthread_console.cpp'], 'x86')
        (out / 'test.cpp').write_text(PREFIX + selected_bodies(sources, PARTS) + TEST, encoding='ascii')
        allocator = compile_allocator(cl, env, out, sources)
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', '/' + opt,
                            '/I' + str(sources / 'include'), '/I' + str(sources / 'src/bsaudio'),
                            '/I' + str(sources / 'src/bscore'), '/I' + str(ROOT / 'tools/x64'),
                            'test.cpp', allocator, str(sources / 'src/bscore/console/bsthread_console.cpp'),
                            str(ROOT / 'src/gamebryo2.2/corelibs/nisystem/console/nithread_console.cpp'),
                            '/Fe:' + str(image)], cwd=out, env=env, check=True)
            subprocess.run([image], cwd=out, env=env, timeout=10, check=True)
            release_image(image)
            print('Win32', opt, 'audio queue passed')


if __name__ == '__main__':
    run()
