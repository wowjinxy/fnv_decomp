"""Native Windows worker ownership and per-frame AI synchronization."""

import re
from x64_startup_tasks import replace_region


def port_threads(source, path):
    if path == 'include/BSThreadCriticalSectionPC.h':
        return '#include <stdint.h>\n' + source.replace('unsigned long SpinCount;', 'uintptr_t SpinCount;')
    if path == 'include/ThreadSemaphore.h':
        return source.replace('    ~ThreadSemaphore();', '''    ~ThreadSemaphore();
    ThreadSemaphore(const ThreadSemaphore&) = delete;
    ThreadSemaphore& operator=(const ThreadSemaphore&) = delete;
    void Signal();
    void Wait();''')
    if path == 'include/BSLinearTaskThread.h':
        # The PC base vtable has two empty lifecycle hooks (00483710)
        # and a pure RunLinearTasks slot. The AI class overrides all three.
        source = source.replace('void vfn_08();', 'void vfn_08() {}')
        source = source.replace('void vfn_0c();', 'void vfn_0c() {}')
        source = source.replace('void vfn_10();', 'void vfn_10() = 0;')
        return '#include <atomic>\n' + source.replace('    bool stopping;', '''    std::atomic<bool> stopping;
    bool acknowledgeStartup = false;''')
    if path == 'src/bscore/console/bsthread_console.cpp':
        return '#include "fnv_native_threads.inl"\n'
    if path == 'src/bscore/console/bsthread_console_ob1_variant.cpp':
        return '// BSThread destructor shares the SDK lock and handle in bsthread_console.cpp.\n'
    if path == 'src/bscore/bslineartaskthread_h_unit.cpp':
        source = source.replace('    vfn_08();', '''    try {
        vfn_08();
    } catch (...) {
        if (!acknowledgeStartup)
            throw;
        return 1;
    }
    if (acknowledgeStartup)
        completion.Signal();''')
        source = re.sub(r'reinterpret_cast<CountingSemaphore&>\((request|completion)\)', r'\1', source)
        return source + '''
BSLinearTaskThread::~BSLinearTaskThread() = default;
static_assert(offsetof(BSLinearTaskThread, request) == (sizeof(void*) == 4 ? 0x30 : 0x50), "work");
static_assert(offsetof(BSLinearTaskThread, completion) == (sizeof(void*) == 4 ? 0x3c : 0x68), "done");
static_assert(offsetof(BSLinearTaskThread, stopping) == (sizeof(void*) == 4 ? 0x48 : 0x80), "stop");
static_assert(sizeof(BSLinearTaskThread) == (sizeof(void*) == 4 ? 0x4c : 0x88), "linear worker");
#include "fnv_native_ai.inl"
'''
    if path == 'src/fallout/ai/ailineartaskthread.cpp':
        source = '#include "fnv_native_ai.h"\n' + source.replace(
            'g_dataHandler->CreateThreadSafeFiles();', 'FnvAI::PrepareWorkerFiles();')
        source = replace_region(source, 'struct FUN_008c7830', '// @fnv 0x008c7110',
                                'AILinearTaskThread::~AILinearTaskThread() = default;\n')
        return source + '''
// 008c7190 belongs to the AI thread's vtable, although the matcher
// emitted it from the rendering-system unit.
void AILinearTaskThread::ExecuteTask() {
    if (m_pTaskFunction)
        m_pTaskFunction();
}
'''
    if path == 'src/bsshader/mtrenderingsystem.cpp':
        return replace_region(source, '// @fnv 0x008c7190', '#pragma optimize')
    if path == 'src/bsshader/mtrenderingsystem_o2_variant.cpp':
        # PC 00ba2d30 executes the callback; the other two virtual slots
        # return immediately. Never copy the retail vtable onto a native object.
        return source.replace('        *(void**)this = &DAT_010b7f50;\n', '').replace(
            '    RenderTaskThread(void(__cdecl* f)())',
            '    void vfn_10() override { if (m_pTaskFunction) m_pTaskFunction(); }\n'
            '    RenderTaskThread(void(__cdecl* f)())')
    if path == 'src/staging/blk_00c40000_od_ob1_variant.cpp':
        # PC 00c448f0, 00c44940 and 00c44960. Keep the independent parallel
        # task manager's startup, shutdown and callback slots on its own type.
        source = replace_region(source, 'inline BSThread::BSThread()', 'namespace fnv_00c44980 {')
        start = source.index('struct WorkerThread : BSLinearTaskThread')
        end = source.index('}  // namespace fnv_00c44980', start)
        body = source[start:end].replace('    int unk50, unk54, unk58;', '''    struct Arena { void* first; void* second; unsigned threadId; } arena{};
    void vfn_08() override { arena.threadId = m_uiCreatedThreadId; ::EnsureArenaAllocated(&arena); }
    void vfn_0c() override { ::DoThreadShutdown(&arena); }
    void vfn_10() override;''')
        body = body.replace('    int unk04;\n    int unk08;', '    void (*unk04)(void*);\n    void* unk08;')
        body += 'void WorkerThread::vfn_10() { manager->unk04(manager->unk08); }\n'
        return source[:start] + body + source[end:]
    return source


def port_manager(source):
    source = replace_region(source, 'class SettingT_GameSettingCollection_;', 'namespace fnv_008c7da0 {',
                            '#include "fnv_setting_globals.h"\n#include "fnv_startup_state.h"\n')
    source = replace_region(source, 'extern "C" SettingT_GameSettingCollection_ DAT_011c3ea4;', '#include <new>')
    source = source.replace('#include "ailineartaskthreadmanager_rendering.h"', '')
    source = replace_region(source, 'typedef void(__cdecl* AIThreadFunction)();', '__declspec(thread) int DAT_tls_0264;', '''
namespace FnvAI {
static BSLinearTaskThread* MakeAIWorker(Task callback) {
    return new AILinearTaskThread(callback);
}
void CreateThreads() {
    const bool split = *g_011c3ea4.Int() > 2;
    CreateWorkers(MakeAIWorker,
        split ? fnv_008c7da0::AILinearTaskThreadManager_AIThread1TaskFunc :
                fnv_008c7bd0::AILinearTaskThreadManager_AIThreadCombined,
        split ? fnv_008c7f50::AILinearTaskThreadManager_AIThread2TaskFunc : nullptr,
        *g_011dfb34.Int(), *g_011dfb18.Int());
}
}
bool __cdecl AILinearTaskThreadManager_ShouldQueue3DTask() {
    const auto* main = FnvStartup::MainInstance();
    return main && FnvAI::ShouldQueue3DTask(FnvStartup::MainThread(main), *g_011c3ea4.Int() > 1);
}

''')
    source = replace_region(source, 'namespace fnv_008c74b0 {', 'struct ArrHelper')
    source = replace_region(source, 'extern "C" __declspec(dllimport) int __stdcall CloseHandle',
                            'namespace fnv_008c7bd0 {', '')
    # Some units supplied the first argument as a spurious parameter on
    # GetSingleton. The PC member takes two arguments: worker and milestone.
    for address, old, new in (('79e0', 'AILinearTaskThreadManager_SignalThreadSema', 'SignalStage'),
                              ('7a70', 'WaitForEvent', 'WaitForStage'), ('7d80', 'SetCurrent', 'SetStage')):
        source = re.sub(r'reinterpret_cast<FUN_008c' + address + r'_shell\*>\('
                        r'AILinearTaskThreadManager_GetSingleton\(([01]?)\)\)->' + old + r'\(([\d, ]+)\)',
                        lambda m: 'FnvAI::' + new + '(' + (m[1] + ', ' if m[1] else '') + m[2] + ')', source)
    if 'AILinearTaskThreadManager_GetSingleton(' in re.sub(r'(?m)^void\* __\w+ .*?;\n', '', source):
        raise ValueError('Unported AI worker stage')
    source = source.replace('    AILinearTaskThreadManager_WaitMainRendering();', '    FnvAI::WaitMainRendering();')
    source = source.replace('extern SettingT_GameSettingCollection_ g_011d73e4;', '')
    source = source.replace('*reinterpret_cast<unsigned char*>(g_011d73e4.Bool())', '*::g_011d73e4.Bool()')
    return source


def port_media_threads(source, path):
    if path == 'src/fallout/audio/falloutaudiomedia_decls.h':
        return replace_region(source, 'namespace fnv_anon_falloutaudiomedia {}', '#endif',
                              '#include "fnv_native_media_threads.h"\n')
    if path == 'src/fallout/audio/falloutaudiomedia.cpp':
        for start, end in (
            ('namespace fnv_anon_falloutaudiomedia {}', '// Checks whether either radio state'),
            ('namespace fnv_anon_falloutaudiomedia {}', '#include "../../../include/SettingT_GameSettingCollection_.h"'),
            ('struct FUN_0082f950_shell', 'extern "C" __declspec(dllimport) int __stdcall SetEvent'),
            ('struct FAMThread : BSThread', 'namespace fnv_008300c0 {'),
            ('struct EmptyType\n{', 'struct TaskQueueInterface\n{'),
            ('struct GlobalObject_0096a2d0\n{', 'void _FNV_Warning'),
        ):
            source = replace_region(source, start, end)
        source = re.sub(r'(?m)^extern (?:int|unsigned long|S2f760\*|GlobalObject_0096a2d0) '
                        r'(?:DAT_011dd36c|DAT_011a163c|DAT_011dd3c8|DAT_011dd1f4|g_011dd3c4);\n', '', source)
        source = source.replace('    EmptyType* pTask;', '')
        source = replace_region(source, '    pTask = reinterpret_cast<EmptyType*>(', '    if (DAT_011dd36c == 0)',
                                '''    const auto now = reinterpret_cast<FORenderedMenu*>(
        TESLandTexture::GetSoundSystem())->GetCurrentTimeMilliseconds();

''')
        source = source.replace('reinterpret_cast<unsigned int>(pTask)', 'now')
        for name in ('DAT_011dd334', 'DAT_011dd368'):
            source = replace_region(source, f'        {name} = DAT_011a163c;', '        DAT_011dd36c = ',
                                    f'        {name} = FnvMedia::NextTrack();\n'
                                    f'        FnvMedia::Signal({name}, DAT_011dd36c);\n')
        return source
    if path == 'src/staging/blk_00820000_od.cpp':
        return replace_region(source, '// FUN_0082f6c0 @', '// FUN_00831f70:',
                              '#include "fnv_native_media_threads.h"\n')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return replace_region(source, '// Initializes the FAMThread:', '// Clears default-object globals')
    if path == 'src/fallout_shared/tesdatahandler_files.h':
        return replace_region(source, 'class FAMThread : public BSThread', '#endif')
    if path == 'src/fallout_shared/pathfinding/navmeshpovsearch.cpp':
        return replace_region(source, 'struct S2f760\n{', 'struct FUN_0069e1d0_shell')
    if path == 'src/generated/global_object_initializers.cpp':
        return source.replace('GlobalObject_0096a2d0 g_011dd3c4;', '')
    return source


def port_actor_tasks(source):
    # Per-address translation views split a single queue, worker and manager
    # into incompatible types. The native owners live in the shared headers.
    for begin, end in (
        ('struct FUN_008c8190_shell', 'struct FUN_008c8370_shell'),
        ('struct FUN_008c9a50_shell', 'struct List_009e03e0'),
        ('struct BaseT\n', 'struct FUN_008c8430_base'),
        ('struct FUN_008c9a20_shell', '// If apMob is an actor with a flag at offset 0xbc'),
        ('namespace fnv_008c9c70 {', '// If apMob is a valid mobile object with v100 set'),
        ('struct ResourceHandle\n', "// Stand-in for the game's PlayerCharacter."),
        ('struct CountTask\n', 'namespace fnv_008c84c0 {'),
    ):
        source = replace_region(source, begin, end)
    start = source.index('namespace fnv_008ca070 {')
    end = source.index('    return result;\n}', source.index('int Obj_008c9cf0::AITaskQueue_Dequeue()', start))
    source = source[:start] + source[end + len('    return result;\n}'):]
    source = source.replace('((PathingTaskData*)this)->SetTaskYielded();', 'bYielding = true;')
    source = re.sub(r'    // Raw storage preserves[^\n]*\n    struct [^\n]+\n    reinterpret_cast<MobileObjectTaskletContext[^\n]+\n',
                    '    MobileObjectTaskletContext msg;\n', source)
    source = source.replace('*reinterpret_cast<MobileObjectTaskletContext*>(&msg)', 'msg')
    return source + '''
MobileObjectTaskletData::~MobileObjectTaskletData() = default;
#include "fnv_native_actor_messages.inl"
#include "fnv_native_actor_dispatch.inl"
'''


def port_frame_world(source, path):
    # Both loading paths call 00453550, including the zero-delta refresh.
    if path == 'src/staging/blk_00840000_od.cpp':
        source = replace_region(source, 'struct Zt5TES\n', 'struct FUN_00c6a870_class')
        source = source.replace('extern Zt5TES* g_TES;\n', '')
        return '#include "fnv_native_ai.h"\n' + source.replace(
            'g_TES->TES_UpdateCellAnimations(0.0f);', 'FnvAI::UpdateCellAnimations(0.0f);')
    if path == 'src/fallout/ai/playercharacter.cpp':
        return '#include "fnv_native_ai.h"\n' + source.replace(
            'DAT_011dea10->TES_UpdateCellAnimations(DAT_011f6394.FUN_0084d030());',
            'FnvAI::UpdateCellAnimations(DAT_011f6394.FUN_0084d030());')
    if path == 'src/fallout_shared/tes.cpp':
        # The three imported local views use narrow integer addresses and
        # shadow the world pointer published by Main.
        source = source.replace('extern int g_TES;\n', '').replace('extern TES* g_TES;\n', '')
        source = source.replace('reinterpret_cast<TESObjectCELL*>(reinterpret_cast<CP_008c48d0*>(g_TES)->GetPrevPath())',
                                '::g_TES->pInteriorCell')
        source = replace_region(source, 'struct FUN_004baba0_shell', 'struct FUN_00553820_shell')
        source = replace_region(source, 'struct FUN_00455640_shell', 'class BGSLoadGameBuffer;', '''
extern TES* g_TES;
void TES::RunAnimations() {
    ClearAnimationCloneCount();
    if (pInteriorCell)
        reinterpret_cast<FUN_00553820_shell*>(pInteriorCell)->TESObjectCELL_RunAnimations();
    else
        pGridCellA->RunAnimations_004baba0();
}
void FnvAI::RunAnimations() { ::g_TES->RunAnimations(); }
''')
        source = source.replace('extern GlobalObject_0045cfe0 g_011c3ea4;', 'extern Setting g_011c3ea4;')
        source = replace_region(source, 'struct Zt5Grid\n', 'struct Zt5Listener\n')
        source = replace_region(source, 'struct Zt5TES\n', '// Advances the global time, updates wind',
                                'FnvAI::WorldUpdateGuard::WorldUpdateGuard() : WorldUpdateGuard(*g_011c3ea4.Int() != 1) {}\n')
        source = source.replace('void Zt5TES::TES_UpdateCellAnimations(float afTime)',
                                'void FnvAI::UpdateCellAnimations(float afTime)')
        source = source.replace('    Zt5Cell* pcell = (Zt5Cell*)((CP_008c48d0*)this)->GetPrevPath();', '''
    auto* pcell = reinterpret_cast<Zt5Cell*>(::g_TES->pInteriorCell);
    auto* pWeatherSky = ::g_TES->pSky;''')
        source = replace_region(source, '    TES_LockHavokUpdateMT(true);', '    if (*g_011c3ea4.Int() > 1)', '''    {
        WorldUpdateGuard guard;
        if (pcell)
            pcell->TESObjectCELL_UpdateManagedNodes(DAT_011c3c08, false);
        else
            ::g_TES->pGridCellA->UpdateManagedNodes(DAT_011c3c08);
    }
''')
        source = source.replace('        TES_UpdateCellMainThread();', '        UpdateCellMainThread();')
        source = source.replace('struct TESBuffer45130 : Zt5TES', 'struct TESBuffer45130 : TES')
        source = source.replace('((TESObjectCELL**)m_ppCellBufferB)[', 'pExteriorBuffer[')
        source = replace_region(source, 'struct S_004537c0_Tes : Zt5TES', 'struct S_004537c0_Fade')
        source = source.replace('void Zt5TES::TES_UpdateCellMainThread()\n{',
                                'void FnvAI::UpdateCellMainThread()\n{\n    auto* pWeatherSky = ::g_TES->pSky;')
        source = source.replace('((S_004537c0_Tes*)this)->NiAVObject_GetParent()->NiAVObject_Update(&fadeData);',
                                'reinterpret_cast<S_004537c0_Mgr*>(::g_TES->pTempNodeManager)->NiAVObject_Update(&fadeData);')
        return '#include "fnv_native_ai.h"\n' + source
    if path == 'src/fallout_shared/extradatalist.cpp':
        return replace_region(source, 'struct ATM\n', 'namespace fnv_0047f940 {')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        source = replace_region(source, 'extern int g_TES_576680;', 'using ::NP;')
        source = source.replace('((TES_helper*)g_TES_576680)->TES_LockHavokUpdateMT(1);',
                                'FnvAI::WorldUpdateGuard worldGuard;')
        return '#include "fnv_native_ai.h"\n' + source.replace('    ((TES_helper*)g_TES_576680)->TES_LockHavokUpdateMT(0);\n', '')
    if path == 'src/generated/global_object_initializers.cpp':
        return source.replace('GlobalObject_0044fae0 g_011c3d84;', '')
    if path == 'src/fallout/misc/main.cpp':
        source = source.replace('DAT_011dea10->TES_RunAnimations();', 'FnvAI::RunAnimations();')
        source = source.replace('UpdateTES_00453550(g_TES, DAT_011dea30);', 'FnvAI::UpdateCellAnimations(DAT_011dea30);')
        source = source.replace('RefreshTES_004537c0(g_TES);', 'FnvAI::UpdateCellMainThread();')
        return source.replace('        TESMain_OnIdle_DoInterfaceIdle();',
                              '        ::TESMain_OnIdle_DoInterfaceIdle(FnvStartup::MainInstance());')
    if path == 'src/fallout/ai/ailineartaskthreadmanager.cpp':
        source = source.replace('extern int g_TES;\n', '').replace('extern FUN_00455640_shell* g_TES;\n', '')
        source = source.replace('extern BSAudio* g_osGlobals;\n', '')
        source = source.replace('TESMain_OnIdle_DoInterfaceIdle(g_osGlobals);',
                                '::TESMain_OnIdle_DoInterfaceIdle(FnvStartup::MainInstance());')
        source = source.replace('reinterpret_cast<FUN_00455640_shell*>(g_TES)->TES_RunAnimations();',
                                'FnvAI::RunAnimations();')
        source = source.replace('g_TES->TES_RunAnimations();', 'FnvAI::RunAnimations();')
        source = source.replace('reinterpret_cast<Zt5TES*>(g_TES)->TES_UpdateCellAnimations(Main_QFrameAnimTime());',
                                'FnvAI::UpdateCellAnimations(::Main_QFrameAnimTime());')
        return 'void __fastcall TESMain_OnIdle_DoInterfaceIdle(void*);\nfloat __cdecl Main_QFrameAnimTime();\n' + source
    return source


def port_actor_cache(source):
    # 00977660 rebuilds this list, whereas 0096e3c0 and 0096e570 act on
    # the shared process-list owner. Avoid casting it to local subclasses.
    source = replace_region(source, 'struct FUN_0096e570_shell : public ProcessLists',
                            'struct FUN_0096e6f0_shell : public ProcessLists', '''
extern Setting g_011cde2c;
int __cdecl ProcessLists_DistanceListCompareFn(Actor*, Actor*);
namespace fnv_0096e3c0 { void InsertNearby(ProcessLists&, Actor*); }
static void SortNearby(ProcessLists& lists)
{
    lists.m_kActorListLock.Lock(nullptr);
    FnvAI::SortCloseActors(lists, *g_011cde2c.Int(), ProcessLists_DistanceListCompareFn);
    lists.m_kActorListLock.Unlock();
}

''')
    source = replace_region(source, 'void FUN_0096e6f0_shell::RemoveActor(Actor* pactor)',
                            'extern double DAT_0102c188;', '''
void FUN_0096e6f0_shell::RemoveActor(Actor* pactor)
{
    m_kActorListLock.Lock(nullptr);
    FnvAI::RemoveCloseActor(*this, pactor);
    m_kActorListLock.Unlock();
}

''')
    source = replace_region(source, 'struct FUN_0096e570_shell\n{', '// @fnv 0x00977660',
                            'extern Setting originalRuntimeFloatSetting248;\n')
    # The reconstructed 00977660 now uses the canonical typed fields. The
    # original 200-byte clear is still x86-only, so keep the native width-safe
    # full-array clear (50 pointers) under the existing lock on both targets.
    rebuild = ('void FUN_00977660_shell::ProcessLists_RebuildActorsCloseToPlayer()\n{\n'
               '    m_kActorListLock.Lock(0);\n'
               '    m_iActorCount = 0;\n'
               '    MemsetWrapper(m_apActorCache, 0, 200);\n'
               '    m_kActorListLock.BSSpinLock_Unlock();\n')
    native_rebuild = ('void FUN_00977660_shell::ProcessLists_RebuildActorsCloseToPlayer()\n{\n'
                      '    m_kActorListLock.Lock(nullptr);\n'
                      '    FnvAI::ClearCloseActors(*this);\n'
                      '    m_kActorListLock.Unlock();\n')
    if source.count(rebuild) != 1:
        raise ValueError('Actor cache rebuild (00977660) typed clear/lock drift')
    source = source.replace(rebuild, native_rebuild, 1)
    source = source.replace('((ProcessListsInsertHelper*)&g_processLists)->ProcessLists_InsertActorCloseToPlayer(pactor);',
                            'fnv_0096e3c0::InsertNearby(g_processLists, pactor);')
    source = source.replace('((FUN_0096e570_shell*)&g_processLists)->ProcessLists_SortActorsCloseToPlayer();',
                            'SortNearby(g_processLists);')
    source = source.replace('((RecursiveSpinLock*)((char*)this + 0x10300))->Lock(0);', 'm_kActorListLock.Lock(nullptr);')
    source = source.replace('((RecursiveSpinLock*)((char*)this + 0x10300))->BSSpinLock_Unlock();', 'm_kActorListLock.Unlock();')
    # Once sort, remove and rebuild are reconciled, the only remaining
    # typed alias is the dialogue scan (00977cb0). Retain the previously
    # selected native Unlock member, not the old unresolved spelling.
    dialogue_unlock = '            m_kActorListLock.BSSpinLock_Unlock();'
    if source.count('m_kActorListLock.BSSpinLock_Unlock();') != 1 or source.count(dialogue_unlock) != 1:
        raise ValueError('Actor cache dialogue unlock (00977cb0) drift')
    dialogue_lock = ('            m_kActorListLock.Lock(0);\n'
                     '            int icurActor = 0;')
    if source.count(dialogue_lock) != 1:
        raise ValueError('Actor cache dialogue lock (00977cb0) drift')
    source = source.replace(dialogue_lock,
                            dialogue_lock.replace('Lock(0)', 'Lock(nullptr)'), 1)
    source = source.replace(dialogue_unlock, '            m_kActorListLock.Unlock();', 1)
    source = source.replace('*(int*)((char*)this + 0x150)', 'm_iActorCount')
    source = source.replace('((Actor**)((char*)this + 0x88))', 'm_apActorCache')
    source = source.replace('*(float*)((char*)this + 0x103bc)', 'SemaphoreTimingState')
    source = replace_region(source, 'struct FUN_0096e3c0_shell : public ProcessLists',
                            '}  // namespace fnv_0096e3c0', '''
struct bhkCharacterController_shell {
    float bhkCharacterController_QLODDistance() const;
};
void InsertNearby(ProcessLists& lists, Actor* actor)
{
    auto lod = [](Actor* a) {
        return reinterpret_cast<bhkCharacterController_shell*>(a->GetPhysicsCharacterController());
    };
    auto* controller = actor ? lod(actor) : nullptr;
    if (!controller)
        return;
    const float distance = controller->bhkCharacterController_QLODDistance();
    lists.m_kActorListLock.Lock(nullptr);
    FnvAI::InsertCloseActor(lists, actor, *::g_011cde2c.Int(), [&](Actor* other) {
        auto* second = lod(other);
        return second && distance < second->bhkCharacterController_QLODDistance();
    });
    lists.m_kActorListLock.Unlock();
}
''')
    return '#include "fnv_native_actor_cache.h"\n' + source


def port_process_lists(source):
    source = replace_region(source, '// PathfindQueueStorage_processlists: local type', '#include "../../../include/PerkEntryConditionSet.h"')
    source = replace_region(source, 'struct ProcessListsPathfindAccess :', '__forceinline Actor* ActorValueOwner::GetActorOwner()')
    source = replace_region(source, '// @fnv 0x0096aaf0', 'struct BGSLoadFormBuffer;')
    source = source.replace('((PathfindQueueStorage_processlists*)&((ProcessLists*)this)->m_kMobileObjectProcessList)\n'
                            '            ->ProcessArray_RemoveActor_0096aaf0(', '((ProcessLists*)this)->m_kMobileObjectProcessList.RemoveActor(')
    source = source.replace('((::PathfindQueueStorage_processlists*)&m_kMobileObjectProcessList)->ProcessArray_RemoveActor_0096aaf0(',
                            'm_kMobileObjectProcessList.RemoveActor(')
    source = replace_region(source, 'struct LowListArray\n{', 'struct LowListObject :')
    source = source.replace('((LowListArray*)&m_kMobileObjectProcessList)->', 'm_kMobileObjectProcessList.')
    source = source.replace('m_kMobileObjectProcessList.ProcessArray_RemoveActor_0096aaf0(', 'm_kMobileObjectProcessList.RemoveActor(')
    source = source.replace('g_kProcessLists', 'g_processLists')
    for shell in ('00971ba0', '009784c0', '00974fc0'):
        name = 'struct FUN_' + shell + '_shell'
        source = source.replace(name + '\n{', name + ' : public ProcessLists\n{')
    source = source.replace('((MobileObjectProcessArray*)((char*)this + 4))->', 'm_kMobileObjectProcessList.')
    source = source.replace('((MobileObjectProcessArray*)((char*)pProcessLists + 4))->',
                            'pProcessLists->m_kMobileObjectProcessList.')
    source = replace_region(source, 'struct Lists970d50 : ProcessLists', '// @fnv 0x00970d50')
    source = source.replace('void Lists970d50::ProcessLists_InitPackageLocations()\n{',
                            'void FnvAI::InitPackageLocations()\n{\n'
                            '    auto& m_kMobileObjectProcessList = g_processLists.m_kMobileObjectProcessList;')
    return '#include "fnv_native_ai.h"\n' + source + '''
MobileObjectProcessArray* ProcessLists::GetProcessArray() { return &m_kMobileObjectProcessList; }
const MobileObjectProcessArray* ProcessLists::GetProcessArray() const { return &m_kMobileObjectProcessList; }
'''


def port_ai(source, path):
    source = port_move_modes(source, path)
    return port_ai_units(source, path)


def port_move_modes(source, path):
    if path == 'include/ActorMover.h':
        return source.replace('virtual unsigned int vf08();', 'virtual unsigned int GetMoveMode();').replace(
            '    unsigned int GetPreferredMoveModeType_009dd130();\n', '')
    if path == 'include/PlayerMover.h':
        # Keep the nonvirtual +94 getter. Other types also use that folded
        # read, and those receivers are not necessarily movers.
        return source.replace('    unsigned int GetActorStateFlags();',
                              '    unsigned int GetActorStateFlags();\n    unsigned int GetMoveMode() override;')
    if path == 'src/fallout/ai/movement/actormover.cpp':
        source = source.replace('ActorMover::GetPreferredMoveModeType_009dd130()',
                                'ActorMover::GetPreferredMoveModeType()')
        return source + '''
#ifndef _WIN64
static_assert(offsetof(ActorMover, uiPreferredMoveMode) == 0x34);
static_assert(offsetof(ActorMover, iCachedLastValidMoveMode) == 0x3C);
static_assert(offsetof(ActorMover, bPathingFailed) == 0x70);
#endif
unsigned int ActorMover::GetMoveMode() { return GetActorStateFlags(); }
'''
    if path == 'src/fallout/ai/movement/playermover.cpp':
        return source + '''
#ifndef _WIN64
static_assert(offsetof(PlayerMover, MoveMode) == 0x94);
#endif
unsigned int PlayerMover::GetMoveMode() { return GetActorStateFlags(); }
'''
    if path == 'src/fallout/ai/actor.cpp':
        return replace_region(source, 'struct FUN_008846e0_shell : public Actor',
                              'struct FUN_00884730_shell : public Actor',
                              '#include "fnv_native_actor_move_mode.inl"\n')
    return source


def port_ai_units(source, path):
    # The matching build uses case-insensitive local Actor.h/MobileObject.h
    # includes. Only the two header units own the out-of-line methods.
    if path == 'src/fallout/ai/actor_h_unit.cpp':
        return '#define FNV_ACTOR_METHODS\n' + source
    if path == 'src/fallout/ai/mobileobject_h_unit.cpp':
        return '#define FNV_MOBILE_POSITION\n' + source
    if path.lower() == 'src/fallout/ai/actor.h':
        pos = source.index('// @fnv 0x0087d6f0')
        end = source.rindex('#endif')
        return source[:pos] + '#ifdef FNV_ACTOR_METHODS\n' + source[pos:end] + '#endif\n' + source[end:]
    if path.lower() == 'src/fallout/ai/mobileobject.h':
        # 00436AA0 also returns a dialogue list in actor.cpp, but here it
        # returns the address of the reference's position, not a list.
        pos = source.index('// @fnv 0x008ae4c0')
        body = source[pos:source.index('// The original linker folded')]
        body, count = re.subn(
            r'reinterpret_cast<NiPoint3\*>\(\s*reinterpret_cast<TESTopicInfo\*>\(const_cast<MobileObject\*>\(this\)\)->GetAddTopicList\(\)\)',
            '&const_cast<MobileObject*>(this)->data.Location', body)
        if count != 3:
            raise ValueError('Expected three raw position reads in MobileObject::GetPos')
        body = body.replace('*&const_cast<MobileObject*>(this)->data.Location', 'data.Location')
        return source[:pos] + '''#ifdef FNV_MOBILE_POSITION
#ifndef _WIN64
static_assert(offsetof(TESObjectREFR, data) + offsetof(PlacedObjectInfo, Location) == 0x30);
#endif
''' + body + '#endif\n#endif\n'
    source = port_media_threads(source, path)
    source = port_frame_world(source, path)
    if path == 'src/fallout/ai/character.cpp':
        # 0096a850 is the process-array constructor, not a separate pointer pool.
        source = replace_region(source, '// Pool of 1000 entry pointers', 'struct ActorAVVtbl')
        return ('#define FNV64_NITARRAY_INLINE_BODIES\n#include "fnv_native_process_array.inl"\n' + source)
    if path == 'src/staging/blk_00960000_od.cpp':
        source = replace_region(source, 'struct FUN_0096a850\n{', 'struct GlobalObject_004ee810\n{',
                                '#include "MobileObjectProcessArray.h"\n')
        source = source.replace('    FUN_0096a850 map;', '    MobileObjectProcessArray map;')
        source = source.replace('    unk103a1 = true;', '    map.Init();\n    unk103a1 = true;')
        source = source.replace('memset(entries, 0, 200);', 'memset(entries, 0, sizeof(entries));')
        source = source.replace('memset(lists, 0, 4);', 'memset(lists, 0, sizeof(lists));')
    if path == 'src/fallout/ai/processlists.cpp':
        source = port_actor_cache(port_process_lists(source))
    if path == 'src/fallout/misc/main.cpp':
        source = source.replace('((Receiver86*)&DAT_011e0e80)->ProcessLists_InitPackageLocations();',
                                'FnvAI::InitPackageLocations();')
    if path == 'src/fallout/ai/aitaskmanager.cpp':
        return port_actor_tasks(source)
    if path == 'src/fallout/magic/magictarget.cpp':
        source = replace_region(source, 'extern int DAT_011c3ea4;', 'void* __stdcall FUN_004537b0')
        return '#include "fnv_native_ai.h"\n' + source.replace(
            '*Setting_Int(&DAT_011c3ea4) > 1 && AILinearTaskThreadManager_QRunningThreads()', 'FnvAI::Running()')
    if path == 'src/fallout/misc/main.cpp':
        source = re.sub(r'(?m)^(?:extern (?:int|Service) DAT_011e0fe0;|void __fastcall AITaskManager_UpdateTasks\(void\* pThis\);)\n', '', source)
        source = source.replace('AITaskManager_UpdateTasks(&DAT_011e0fe0);', 'FnvAI::UpdateActors();')
        source = source.replace('DAT_011e0fe0.AITaskManager_StartTasksDuringRendering();', 'FnvAI::StartRenderActors();')
        source = source.replace('DAT_011e0fe0.AITaskManager_WaitForTasksDuringRendering();', 'FnvAI::WaitRenderActors();')
    if path == 'src/generated/global_object_initializers.cpp':
        source = source.replace('GlobalObject_008caab0 g_011dfb98;', '').replace('GlobalObject_008caae0 g_011dfc24;', '')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return '#include "fnv_native_ai.h"\n' + source + '''
void FnvAI::PrepareWorkerFiles() {
    ::g_dataHandler->CreateThreadSafeFiles();
}
'''
    if path == 'src/fallout/ai/ailineartaskthreadmanager.cpp':
        return '#include "fnv_native_ai.h"\n' + port_manager(source)
    if path == 'src/fallout/misc/main.cpp':
        for old, new in [('CreateThreads', 'CreateThreads'), ('AILinearTaskThreadManager_Kill', 'DestroyThreads'),
                         ('AILinearTaskThreadManager_StartThreads', 'StartThreads'),
                         ('AILinearTaskThreadManager_WaitForThreads', 'WaitForThreads')]:
            source = source.replace('AILinearTaskThreadManager_GetSingleton()->' + old + '();',
                                    'FnvAI::' + new + '();')
        source = source.replace('SetMainRendering(true);', 'FnvAI::SetMainRendering(true);')
        return '#include "fnv_native_ai.h"\n' + source.replace('SetMainRendering(0);', 'FnvAI::SetMainRendering(false);')
    if path == 'src/fallout/interface/interfacemanager.cpp':
        source = replace_region(source, '    if (*g_011c3ea4.Int() > 1)\n    {\n'
                                '        AILinearTaskThreadManager_GetSingleton();', '    ClearRenderedMenuDeleteList();',
                                '    if (FnvAI::Running())\n        FnvAI::WaitForStage(0, 1);\n')
        source = replace_region(source, 'struct GlobalObject_008c71d0;\nextern GlobalObject_008c71d0 g_011dfa50;',
                                'extern "C" unsigned char* DAT_011f5b04;')
        return '#include "fnv_native_ai.h"\n' + source
    if path == 'src/generated/global_object_initializers.cpp':
        return source.replace('GlobalObject_0078d3b0 g_011dfafc;', '').replace('GlobalObject_008c71d0 g_011dfa50;', '')
    if path == 'src/staging/blk_008c0000_od.cpp':
        # These stand-ins describe the same lifetime, tables and worker
        # destructors now owned by the native thread/manager units.
        for begin, end in (
            ('struct FUN_008c7790_Class', 'struct FUN_008ca7c0_shell'),
            ('struct FUN_0052d240_obj', 'struct Call741e0'),
            ('struct FUN_008c7270 :', '// pdb: class Date,'),
            ('struct SpawnedElemB\n{', 'void __cdecl ProgramFlow();'),
            ('struct FUN_008c7a30_class', 'struct CollisionFilterD6'),
        ):
            source = replace_region(source, begin, end)
        return source
    if 'AILinearTaskThreadManager_ShouldQueue3DTask(' in source:
        # Multiple matching units declare the same PC predicate inside their
        # own namespaces. Route only the exact no-argument bool signature.
        source = re.sub(r'(?m)^[ \t]*(?:extern )?bool (?:__cdecl )?AILinearTaskThreadManager_ShouldQueue3DTask\(\);\n',
                        '', source)
        source = source.replace('KillSupport::AILinearTaskThreadManager_ShouldQueue3DTask()',
                                'AILinearTaskThreadManager_ShouldQueue3DTask()')
        return '#include "fnv_native_ai.h"\n' + source
    return port_threads(source, path)
