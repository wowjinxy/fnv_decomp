"""Typed call sites recovered from the startup address map."""

import re


# These callees have ordinary signatures and use no wrapper receiver. Keep the
# original bodies and expose their actual names to the native linker.
VOID_CALLS = {
    'ArchiveManager_SetStartupFinished': '',
    'BGSLoadedReferenceCollection_Destroy': '',
    'BGSMoviePlayer_Create': '',
    'BGSMoviePlayer_Destroy': '',
    'BSFaceGenManager_DestroySystem': '',
    'BSFaceGenManager_InitializeSystem': '',
    'BSTexturePalette_Init': 'fnv_00a61ad0',
    'BSTexturePalette_Kill': 'fnv_00a62090',
    'BSTreeManager_Destroy': '',
    'CombatManager_FreeAll': '',
    'DecalCaster_ClearInstance': '',
    'DecalManager_Destroy_': '',
    'EffectSettingCollection_Destroy': '',
    'FORenderedTerminal_ReleaseStaticGeometry': '',
    'FalloutAudioMedia_MediaMenuPause': '',
    'FalloutAudioMedia_MediaMenuUnPause': '',
    'FalloutAudioMedia_Shutdown': '',
    'FalloutRadio_Shutdown': '',
    'FreeNiNodeBlocks': '',
    'Interface3DSceneGraph_Destroy': 'fnv_004dc590',
    'InterfaceSceneGraph_Destroy': '',
    'Interface_CreateMainMenu': 'fnv_007053f0',
    'Interface_Free': 'fnv_00702330',
    'Interface_HideMenus': 'fnv_00703610',
    'NavMeshRender_Destroy': '',
    'NavMeshRender_InitSingleton': '',
    'NiParallelUpdateTaskManager_Shutdown': '',
    'NiStaticDataManager_Shutdown': 'fnv_00aa2170',
    'Object_ClearGlobalObjectPointer_006ff620': '',
    'Object_ProcessEntries_004def20': '',
    'Object_UpdateFields_0086bd00': '',
    'Object_UpdateFields_00bc2960': '',
    'Object_UpdateFields_00c5d520': '',
    'Runtime_ReleaseStorage_00626f10': '',
    'Runtime_ReleaseStorage_00a1c790': '',
    'ScreenSplatter_Shutdown': '',
    'SetupArchiveSettings_AndLoadBSAs': 'fnv_00876d20',
    'TESMain_ImagespaceInit': '',
    'TES_KillSDM': '',
}

# These signatures are local to their original game source files. Namespace
# qualifications here distinguish pre-existing implementations from the
# incompatible address-only declarations.
TYPED_CALLS = {
    'BSFadeNode_GetLinkedActorAlpha': ('class BSFadeNode;\nfloat BSFadeNode_GetLinkedActorAlpha(BSFadeNode*);', ''),
    'BSFadeNode_GetLinkedActorAlpha_Set': ('void BSFadeNode_GetLinkedActorAlpha_Set(float (*)(class BSFadeNode*));', ''),
    'BSSoundHandle_SetAddMovingSoundCallback': ('void BSSoundHandle_SetAddMovingSoundCallback(void (*)(class NiAVObject*));', ''),
    'FOCollisionListener_GetSingleton': (
        'class FOCollisionListener;\nFOCollisionListener* FOCollisionListener_GetSingleton();', ''),
    'FUN_006ff610': ('unsigned char GetDebugFlags();', 'GetDebugFlags'),
    'FUN_00702250': ('class InterfaceInterfaceView { public: static void Init(bool); static void RefreshInterfaceState(); };',
                     'InterfaceInterfaceView::Init'),
    'FUN_007022c0': ('', 'InterfaceInterfaceView::RefreshInterfaceState'),
    'FUN_0078cfc0': ('', 'LoadingMenu::UpdateLoadingScreenThread'),
    'FUN_0078d020': ('', 'BSSystemUtility::GetRandomGenerator'),
    'FUN_008304a0': ('', 'FalloutAudioMedia::BeginMediaUpdate'),
    'FUN_00832ad0': ('', 'FalloutRadio::Update'),
    'FUN_00bc2940': ('class BSShaderInitializer { public: static void InitializeMultiBounds(); };',
                     'BSShaderInitializer::InitializeMultiBounds'),
    'FUN_00876ad0': ('', 'BGSSaveLoadManager::GetSaveDirectory'),
    'FUN_004deb30': ('', 'FnvStartup::InitCustomSplatter'),
    'FUN_004e0540': ('', 'FnvStartup::InitSplatter'),
    'FUN_00406d30': ('', 'FnvStartup::CopyStringToBuffer'),
    'GetInstalledPathRegistryKey': ('void GetInstalledPathRegistryKey(char*, unsigned long);', ''),
    'NiSourceTexture_SetDestroyAppDataFlag': ('void NiSourceTexture_SetDestroyAppDataFlag(unsigned char);', ''),
    'Pathing_Init': ('bool Pathing_Init();', ''),
    'NiParallelUpdateTaskManager_Get': ('unsigned char* NiParallelUpdateTaskManager_Get();', ''),
    'SystemUtilityDialogIdleCallback': ('int SystemUtilityDialogIdleCallback();', ''),
    'Renderer_Kill': ('void Renderer_Kill(bool);', ''),
    'SetMemContext_00404f30': ('namespace fnv_00404f30 { void SetMemContext_00404f30(int); }',
                              'fnv_00404f30::SetMemContext_00404f30'),
}


def replace_variadic(prefix, name, declaration):
    spelling = f'int __cdecl {name}(...);'
    if spelling not in prefix:
        raise ValueError(f'missing startup declaration: {name}')
    return prefix.replace(spelling, declaration, 1)


def native_startup_calls(prefix, body, suffix):
    for name, scope in VOID_CALLS.items():
        declaration = f'void {name}();'
        if scope:
            declaration = f'namespace {scope} {{ {declaration} }}'
            body = re.sub(r'(?<![:\w])' + name + r'\(', f'{scope}::{name}(', body)
        prefix = replace_variadic(prefix, name, declaration)
    for name, (declaration, callee) in TYPED_CALLS.items():
        prefix = replace_variadic(prefix, name, declaration)
        if callee:
            body = body.replace(name + '(', callee + '(')

    prefix = prefix.replace('extern unsigned char UNK_00b4dfb0;', 'void SetMovingSoundFadeFlag(class NiAVObject*);')
    body = body.replace('BSSoundHandle_SetAddMovingSoundCallback(&UNK_00b4dfb0);',
                        'BSSoundHandle_SetAddMovingSoundCallback(SetMovingSoundFadeFlag);')

    prefix = prefix.replace('    static void __cdecl Update();\n};\n\nclass SoundPlaybackManager',
                            '    static void __cdecl Update();\n    static void BeginMediaUpdate();\n};\n\nclass SoundPlaybackManager')
    prefix = prefix.replace('int __cdecl ProgramFlow(...);', 'void ProgramFlow();')
    # The original executable's ProgramFlow is a retail no-op. Call the
    # actual implementation instead of forwarding discarded varargs.
    body = re.sub(r'\bProgramFlow\(&UNK_010[0-9a-f]+\);', 'ProgramFlow();', body)
    prefix = prefix.replace('unsigned char __cdecl ProcessCustomINI();',
                            'namespace fnv_004da570 { bool ProcessCustomINI(); }')
    body = body.replace('if (ProcessCustomINI())', 'if (fnv_004da570::ProcessCustomINI())')

    # The original virtual slot is BSTaskletManager::ShutdownThreads. Its
    # singleton already exists in the game source; keep one native owner.
    prefix = prefix.replace('Manager86* __cdecl FUN_00b00a00();', 'BSWin32TaskletManager& GetTaskletManager();')
    body = body.replace('((Manager86*)FUN_00b00a00())->Stop();', 'GetTaskletManager().ShutdownThreads();')
    body = body.replace('FUN_00b00a00()->Stop();', 'GetTaskletManager().ShutdownThreads();')

    prefix = prefix.replace('int __cdecl BSUtilities_GetPersonalPath(...);',
                            'char* BSUtilities_GetPersonalPath();')

    # Preserve each original Enter/Leave pair and use the real memory-context
    # type with a scope that only exists after the original constructor point.
    prefix = prefix.replace('    int previous;\n    void FUN_00404eb0(int, bool, void*, int);\n'
                            '    void FUN_00404f00(int, bool, void*, int);\n    void FUN_00404f70();\n'
                            '    void FUN_00404ee0();\n};', '};')
    prefix = prefix.replace('struct Context86\n{\n};\n', '')
    prefix = prefix.replace('extern unsigned char UNK_010829c4;',
                            r'static char UNK_010829c4[] = R"(D:\_Fallout3\Platforms\Common\Code\Fallout\Misc\Main.cpp)";')
    body = body.replace('    Context86 memoryContext11;\n', '')
    body = body.replace('memoryContext11.FUN_00404eb0(0x10, 1, &UNK_010829c4, 0x8e0);',
                        'AutoMemContext memoryContext11(0x10, true, UNK_010829c4, 0x8e0);')
    body = body.replace('memoryContext11.FUN_00404f00(', 'memoryContext11.Enter(')
    body = body.replace(', &UNK_010829c4,', ', UNK_010829c4,')
    body = body.replace('memoryContext11.FUN_00404f70()', 'memoryContext11.Leave()')
    body = re.sub(r'(?m)^\s*memoryContext11\.FUN_00404ee0\(\);\n', '\n', body)
    for name in ('FUN_00404eb0', 'FUN_00404f70', 'FUN_00404ee0'):
        prefix = replace_variadic(prefix, name, '')

    prefix = prefix.replace('Receiver86* __cdecl BSAudio_QInstance();', 'BSAudio* BSAudio_QInstance();')
    body = body.replace('BSAudio_QInstance()->FUN_00ad7740(1);', 'BSAudio_QInstance()->Update(true);')
    body = body.replace('BSAudio_QInstance()->BSWin32Audio_Pause();', 'BSAudio_QInstance()->PauseSynchTimer();')

    prefix = prefix.replace('void MessageHandler_SetProgramFlowFileName(const char*);',
                            'namespace fnv_00c3bbe0 { void MessageHandler_SetProgramFlowFileName(const char*); }')
    prefix = prefix.replace('void MessageHandler_SetCrashTraceFileName(const char*);',
                            'namespace fnv_00c3bc80 { void MessageHandler_SetCrashTraceFileName(const char*); }')
    body = body.replace('MessageHandler_SetProgramFlowFileName(', 'fnv_00c3bbe0::MessageHandler_SetProgramFlowFileName(')
    body = body.replace('MessageHandler_SetCrashTraceFileName(', 'fnv_00c3bc80::MessageHandler_SetCrashTraceFileName(')

    # Address-only callback pseudo-data is a function, not a byte in storage.
    prefix = prefix.replace('extern unsigned char UNK_00869f30;', 'void RunModeSwitch(int);')
    prefix = prefix.replace('    void FUN_004fb090(void*);', '    void FUN_004fb090(void (*)(int));')
    prefix = prefix.replace('    void FUN_006ecd40(int(__cdecl*)(...));', '')
    prefix = prefix.replace('    Receiver86* BSSystemUtility_GetMsgDialogUtility();', '')
    prefix = replace_variadic(prefix, 'BSSystemUtility_GetMsgDialogUtility', '')
    body = body.replace('->FUN_004fb090(&UNK_00869f30);', '->FUN_004fb090(&RunModeSwitch);')
    # 0x008526c0 ignores its BSSystemUtility receiver. WinMain already
    # obtains that singleton for the run-mode callback just above this.
    body = body.replace('FUN_00af2640()->BSSystemUtility_GetMsgDialogUtility()->FUN_006ecd40(SystemUtilityDialogIdleCallback);',
                        'BSMsgDialogSystemUtility_QInstance()->SetIdleCallback(&SystemUtilityDialogIdleCallback);')
    prefix = '#include "fnv_msg_dialog.h"\n' + prefix
    # 0x00ecc071 is the wide CRT comparison (0x010829b4 is a UTF-16 string).
    prefix = replace_variadic(prefix, 'FUN_00ecc071', '')
    prefix = prefix.replace('extern unsigned char UNK_010829b4;', 'static constexpr wchar_t UNK_010829b4[] = L"nocloud";')
    body = body.replace('FUN_00ecc071(option6, &UNK_010829b4)', '_wcsicmp(option6, UNK_010829b4)')

    # Keep the filename private to the original initializer, but use the
    # shared NiPoint3 value ABI at the player-start boundary.
    prefix = prefix.replace('int __cdecl Main_InitPlayerStart(...);',
                            'namespace fnv_00877260 { void Main_InitPlayerStart(NiPoint3); }')
    body = body.replace('Main_InitPlayerStart(position25);',
                        'fnv_00877260::Main_InitPlayerStart(NiPoint3(position25.x, position25.y, position25.z));')
    return port_shared_calls(prefix, body, suffix)


def port_shared_calls(prefix, body, suffix):
    for previous, native in (
        ('FUN_0044f560', 'SettingT<INISettingCollection>::GetCollection'),
        ('FUN_004de490', 'SettingT<INIPrefSettingCollection>::GetCollection'),
    ):
        if previous != 'FUN_004de490':
            prefix = prefix.replace(f'Receiver86* __cdecl {previous}(...);', '')
        body = body.replace(previous + '()->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z',
                            native + '()->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z')
    prefix = replace_variadic(prefix, 'Main_InitStartCell',
                              'struct SLPoint3;\nvoid Main_InitStartCell(const char*, SLPoint3*);\n'
                              'namespace FnvStartup { void InitStartCell(const char*, Point86&); }')
    body = body.replace('Main_InitStartCell(startupFlags3, &position25);', 'FnvStartup::InitStartCell(nullptr, position25);')
    prefix = prefix.replace('Receiver86* __cdecl MemoryManager_Instance();', 'MemoryManager* MemoryManager_Instance();')
    prefix = '#include "MemoryManager.h"\n#include "MemoryManagerFile.h"\n' + prefix
    prefix = re.sub(r'struct Text86\n\{[^{}]*\};\n', '', prefix)
    for name in ('FUN_008783c0', 'FUN_008784d0', 'MemoryManager_OutputDebugInfo'):
        prefix = replace_variadic(prefix, name, '')
    prefix = prefix.replace('    int MemoryManager_OutputDebugInfo(void*, int);', '')
    prefix = prefix.replace('extern unsigned char UNK_010828ec;', 'static constexpr char ExitDataPath[] = "ExitData.mhd";')
    body = body.replace('    Text86 shutdownText46;\n', '')
    body = body.replace('shutdownText46.FUN_008783c0(&UNK_010828ec);', 'MemoryManagerFile shutdownReport(ExitDataPath);')
    body = body.replace('MemoryManager_Instance()->MemoryManager_OutputDebugInfo(&shutdownText46, 0);',
                        'MemoryManager_Instance()->OutputDebugInfo(&shutdownReport, false);')
    body = body.replace('                shutdownText46.FUN_008784d0();\n', '')

    prefix = prefix.replace('extern Receiver86* g_dataHandler;', 'extern TESDataHandler* g_dataHandler;')
    prefix = prefix.replace('extern Receiver86* g_TESSaveLoadGame;', '')
    prefix = prefix.replace('extern Receiver86* g_BGSSaveLoadGame;', '')
    body = body.replace('g_TESSaveLoadGame->ExtraDismemberedLimbs_SetEaten(1);',
                        'FnvStartup::SetLocalAllowChanges(true);')
    body = body.replace('g_BGSSaveLoadGame->BGSSaveLoadGame_SetGlobalAllowChanges(1);',
                        'FnvStartup::SetGlobalAllowChanges(true);')
    body = body.replace('g_dataHandler->FUN_004650a0(-1);', 'g_dataHandler->SetSaveLoadGameState(-1);')
    body = body.replace('g_dataHandler->TESDataHandler_GetWorldSpaceList()->FUN_006815c0()',
                        'FnvStartup::FirstWorldSpace(g_dataHandler)')
    body = body.replace('((Receiver86*)_DAT_011dea10)->TES_SetWorldSpace(*FnvStartup::FirstWorldSpace(g_dataHandler));',
                        'FnvStartup::SetWorldSpace(_DAT_011dea10, FnvStartup::FirstWorldSpace(g_dataHandler));')

    prefix = prefix.replace('    unsigned char TES_CellTestRunning();', '')
    prefix = prefix.replace('    int FUN_008d6f30();', '')
    # The PC target at 0x008d6f30 folded with LowProcess::GetTarget;
    # the receiver here is PlayerCharacter, so use TESObjectREFR's field.
    body = body.replace('((Receiver86*)_DAT_011dea3c)->FUN_008d6f30()',
                        'reinterpret_cast<const PlayerCharacter*>(_DAT_011dea3c)->pParentCell')
    body = body.replace('((Receiver86*)_DAT_011dea10)->TES_CellTestRunning()',
                        'FnvStartup::CellTestRunning(_DAT_011dea10)')

    prefix = prefix.replace('    unsigned int TESMain_GetThread();', '')
    prefix = prefix.replace('    bool FUN_005dc960();', '').replace('    unsigned char Main_GameReset();', '')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->TESMain_GetThread()',
                        'FnvStartup::MainThread(_DAT_011dea0c)')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->FUN_005dc960()', 'FnvStartup::MainWillQuit(_DAT_011dea0c)')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->Main_GameReset()', 'FnvStartup::MainWillReset(_DAT_011dea0c)')
    prefix = prefix.replace('    void TESMain_SetActive(int);', '')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->TESMain_SetActive(1);',
                        'FnvStartup::ApplyMainActive(_DAT_011dea0c, true);')
    prefix = prefix.replace('    void Main_InitTES(Receiver86*);', '')
    prefix = prefix.replace('    void Main_OnIdle();', '', 1)
    prefix = prefix.replace('    void Main_PerformGameReset(int);', '')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->Main_InitTES((Receiver86*)Main_GetWorldSceneGraph());',
                        'FnvStartup::InitWorld(_DAT_011dea0c, Main_GetWorldSceneGraph());')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->Main_OnIdle();', 'FnvStartup::OnIdle(_DAT_011dea0c);')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->Main_PerformGameReset(1);',
                        'FnvStartup::ResetGame(_DAT_011dea0c, true);')
    body = body.replace('((Receiver86*)_DAT_01202d98)->IOManager_LoadAllQueuedPriorities();',
                        'FnvStartup::LoadAllQueuedPriorities(_DAT_01202d98);')

    # The three-byte offset is in the byte-only prefix of Main; assert this
    # layout against the constructor's type separately, not against Calendar.
    prefix = prefix.replace('    f = abEnabled;\n}\n}  // namespace fnv_00871c90',
                            '    FnvStartup::SetMainActive(this, abEnabled);\n}\n}  // namespace fnv_00871c90')
    prefix = prefix.replace('if (GetForegroundWindow() != *(HWND__**)((char*)this + 8))',
                            'if (GetForegroundWindow() != FnvStartup::MainWindow(this))')
    suffix += '''
namespace FnvStartup {
bool CellTestRunning(const void* world)
{
    const auto* tes = static_cast<const TES*>(world);
    return tes->bRunningCellTests || tes->bRunningCellTests2;
}
void ApplyMainActive(void* main, bool active)
{
    static_cast<fnv_00871c90::FUN_00871c90_shell*>(main)->TESMain_SetActive(active);
}
bool HandleMainMouseMove(void* main, int x, int y)
{
    return static_cast<FUN_00871d10_t*>(main)->TESMain_HandleMouseMove(x, y);
}
void InitStartCell(const char* name, Point86& point)
{
    SLPoint3 position = {point.x, point.y, point.z};
    Main_InitStartCell(name, &position);
    point = {position.x, position.y, position.z};
}
void InitWorld(void* main, void* scene)
{
    static_cast<BootInit*>(main)->Main_InitTES(static_cast<ScenePart*>(scene));
}
void OnIdle(void* main)
{
    static_cast<FrameUpdate::MainLoop*>(main)->Main_OnIdle();
}
void ResetGame(void* main, bool createMenu)
{
    static_cast<fnv_008774a0::FUN_008774a0_shell*>(main)->Main_PerformGameReset(createMenu);
}
}
'''
    # Other Main variants use a private view of the same audio singleton.
    suffix = suffix.replace('FUN_00ad8780_audio* BSAudio_QInstance();', '')
    suffix = suffix.replace('BSAudio_QInstance()->FUN_00ad8780(-1);', 'BSAudio_QInstance()->SetAudioState(static_cast<unsigned int>(-1));')
    return prefix, body, suffix


# Only these calls have both a verified PC edge to 0x00406d30 and a
# destination whose native capacity is visible at the call site. Keep the
# original matching symbols and all other private class spellings intact.
COPY_STRING_CALLS = {
    'src/fallout_shared/tesscriptcompiler.cpp': (
        ('005afeb0', ('checkword.pText, 512, apVarName',)),),
    'src/fallout_shared/facegen/bsfacegenmanager.cpp': (
        ('00653520', ('porigFilename, 260, apModel',)),),
    'src/fallout/interface/interface.cpp': (
        ('007073d0', ('xstr, 0x104, apString + istartIndex',)),),
    'src/fallout_shared/tesobjectrefr.cpp': (
        ('005636e0', ('plastFinishedSequence, 260, "Close"',
                      'plastFinishedSequence, 260, "Open"')),),
    'src/fallout_shared/tesscriptfunctions.cpp': (
        ('005b6b50', ('input, 0x200, "ArchiveProfile.txt"',) * 2),
        ('005b72f0', ('buf, 260, BSUtilities_GetPersonalPath()',) * 3),
        ('005ba7c0', ('\n            customIni, 0x104, BSUtilities_GetPersonalPath()',)),
    ),
}


def port_copy_string_call(source, path, address, arguments):
    namespace = 'fnv_' + address
    start = f'\nnamespace {namespace} {{\n'
    stop = f'\n}}  // namespace {namespace}\n'
    if source.count(start) != 1 or source.count(stop) != 1:
        raise ValueError(f'{path}: expected exactly one scoped copy site at 0x{address}')
    begin = source.index(start) + len(start)
    end = source.index(stop, begin)
    scope = source[begin:end]
    marker = f'// @fnv 0x{address}\n'
    copies = r'(?m)^([ \t]+)TaskQueueInterface::CopyStringToBuffer\('
    matches = tuple(re.finditer(copies + r'([\s\S]*?)\);\n', scope))
    if (scope.count(marker) != 1 or
            tuple(m[2] for m in matches) != arguments or
            scope.count('TaskQueueInterface::CopyStringToBuffer(') != len(arguments) or
            any(m.start() < scope.index(marker) for m in matches)):
        raise ValueError(f'{path}: unexpected copy call at 0x{address}')
    scope = re.sub(copies, r'\1::FnvStartup::CopyStringToBuffer(', scope)
    return source[:begin] + scope + source[end:]


def port_script_personal_paths(source):
    # PC 0x004dc110 returns the address of the same static storage that
    # the native getter exposes. These calls use it only as a copy source.
    getter = 'BSUtilities_GetPersonalPath()'
    sites = (
        ('005b72f0', 'buf, 260, ' + getter, 3),
        ('005ba7c0', '\n            customIni, 0x104, ' + getter, 1),
    )
    for address, arguments, count in sites:
        namespace = 'fnv_' + address
        start = f'\nnamespace {namespace} {{\n'
        stop = f'\n}}  // namespace {namespace}\n'
        if source.count(start) != 1 or source.count(stop) != 1:
            raise ValueError(f'tesscriptfunctions: missing unique path scope 0x{address}')
        begin = source.index(start) + len(start)
        end = source.index(stop, begin)
        scope = source[begin:end]
        marker = f'// @fnv 0x{address}\n'
        call = f'::FnvStartup::CopyStringToBuffer({arguments});\n'
        if scope.count(marker) != 1 or scope.count(call) != count:
            raise ValueError(f'tesscriptfunctions: unexpected path use at 0x{address}')
        entry = scope.index(marker)
        if call in scope[:entry]:
            raise ValueError(f'tesscriptfunctions: path call outside recovered body 0x{address}')
        body = scope[entry:].replace(call, call.replace(getter, '::' + getter))
        source = source[:begin] + scope[:entry] + body + source[end:]
    return 'char* __cdecl BSUtilities_GetPersonalPath();\n' + source


def port_companion(source, path):
    copy_sites = COPY_STRING_CALLS.get(path)
    if copy_sites:
        for address, arguments in copy_sites:
            source = port_copy_string_call(source, path, address, arguments)
        source = ('namespace FnvStartup { void CopyStringToBuffer(char*, unsigned int, const char*); }\n' +
                  source)
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        source = port_script_personal_paths(source)
    if path == 'src/fallout/interface/menus/specialbookmenu.cpp':
        # PC 0x007c6126 calls the existing C++ 0x007c6110 leaf directly.
        declaration = 'extern "C" int __cdecl SPECIALBookMenu_GetClassStatic();\n'
        marker = '// @fnv 0x007c6120\n'
        caller = 'void __cdecl SPECIALBookMenu_Close()\n{\n    int i;\n'
        use = '    Menu* menu5 = FindMenuById(SPECIALBookMenu_GetClassStatic());\n'
        if (source.count(declaration) != 1 or source.count(marker) != 1 or
                source.count(caller + use) != 1 or source.count(use) != 1 or
                not source.index(declaration) < source.index(marker) < source.index(caller)):
            raise ValueError('specialbookmenu: unexpected SPECIALBookMenu_Close getter use')
        return source.replace(declaration, 'int __cdecl SPECIALBookMenu_GetClassStatic();\n', 1)
    if path in ('include/BSTaskletManager.h', 'include/BSWin32TaskletManager.h'):
        return '#pragma once\n#include "fnv_native_tasklets.h"\n'
    if path == 'src/bssystemutilities/bsmsgdialogsystemutility.cpp':
        # This unit also owns the shared MemoryManager global; keep its storage.
        return source[:source.index('struct FUN_00af3440_shell')] + '''#include "fnv_msg_dialog.h"

BSMsgDialogSystemUtility* BSMsgDialogSystemUtility_QInstance() // PC 0x00af3020
{
    static BSMsgDialogSystemUtility dialog;
    return &dialog;
}

void BSMsgDialogSystemUtility::SetIdleCallback(IdleCallback callback) // PC 0x006ecd40 on this receiver
{
    m_idleCallback = callback;
}

// These two slots are literally return-zero / return at PC 0x00aaa650
// and 0x00b02710; the original PC build uses other paths to show dialogs.
int BSMsgDialogSystemUtility::Open(const char*, unsigned, unsigned) { return 0; }
void BSMsgDialogSystemUtility::ShowTimed(const char*, unsigned) {}
'''
    if path == 'src/staging/blk_00ae0000_od.cpp':
        start = source.index('struct FUN_00af33f0\n{')
        end = source.index('\nnamespace Worker114', start)
        return source[:start] + source[end:]
    if path == 'src/staging/blk_00840000_od.cpp':
        source = source.replace('extern "C" void __cdecl BSMsgDialogSystemUtility_QInstance();', '')
        start = source.index('void __fastcall BSSystemUtility_GetMsgDialogUtility(')
        end = source.index('\n}', start) + 2
        return '#include "fnv_msg_dialog.h"\n' + source[:start] + '''BSMsgDialogSystemUtility* BSSystemUtility_GetMsgDialogUtility(void*)
{
    return BSMsgDialogSystemUtility_QInstance();
}''' + source[end:]
    if path == 'src/unmapped/debugtextmedia.cpp':
        source = source.replace('    void* BSSystemUtility_GetMsgDialogUtility();', '')
        source = source.replace('((VCall8*)FUN_00af2640()->BSSystemUtility_GetMsgDialogUtility())->v8(buf313, 1000);',
                                'BSMsgDialogSystemUtility_QInstance()->ShowTimed(buf313, 1000);')
        return '#include "fnv_msg_dialog.h"\n' + source
    if path == 'src/fallout/misc/saveload/bgssaveloadgame.cpp':
        # Use the shared singleton declared here, defined in bgsloadgamebuffer.
        return source + '''
namespace FnvStartup {
void SetGlobalAllowChanges(bool enabled)
{
    g_BGSSaveLoadGame->SetGlobalAllowChanges(enabled);
}
}
'''
    if path == 'src/staging/blk_007c0000_od.cpp':
        start = source.index('bool FUN_007d6bd0_Class::BGSSaveLoadGame_SetGlobalAllowChanges(')
        end = source.index('\n}', start) + 2
        return '#include "BGSSaveLoadGame.h"\n' + source[:start] + '''bool BGSSaveLoadGame::SetGlobalAllowChanges(bool enabled)
{
    const bool previous = (iGlobalFlags & 1u) == 0;
    if (enabled)
        iGlobalFlags &= ~1u;
    else
        iGlobalFlags |= 1u;
    return previous;
}''' + source[end:]
    if path == 'src/fallout_shared/tessaveloadgame.cpp':
        return source + '''
extern TESSaveLoadGame* g_TESSaveLoadGame;
namespace FnvStartup {
void SetLocalAllowChanges(bool enabled)
{
    // The folded 0x008a8150 setter targets m_bAllowChanges of TESSaveLoadGame
    // here, not the byte at the same original offset in BGSLoadFormBuffer.
    g_TESSaveLoadGame->m_bAllowChanges = enabled;
}
}
'''
    if path == 'src/fallout/interface/fadermanager_object_decls.h':
        return source.replace('    bool HasFader(FADER_ENUM eFader);',
                              '    FaderManager();\n    ~FaderManager();\n    bool HasFader(FADER_ENUM eFader);')
    if path == 'src/fallout/interface/fadermanager.cpp':
        # Both retail lifecycle functions clear the four mutable fields that
        # start at s_faders + 8, not an independent performance timer array.
        return source + '''
namespace {
void ResetFaderEntries()
{
    for (auto& entry : s_faders)
    {
        entry.bUnk08 = false;
        entry.pFadeNode = nullptr;
        entry.fAlpha = 0.0f;
        entry.m_pParentNode = nullptr;
    }
}
}

// @fnv 0x007005d0
FaderManager::FaderManager() : m_pRootBelowMenus(nullptr), m_pRootAboveMenus(nullptr)
{
    ResetFaderEntries();
}

// @fnv 0x00700650
FaderManager::~FaderManager()
{
    ResetFaderEntries();
}

FaderManager* DAT_011d8804;
namespace FnvStartup {
void CreateFaderManager()
{
    DAT_011d8804 = new FaderManager;
}
void DestroyFaderManager()
{
    delete DAT_011d8804;
    DAT_011d8804 = nullptr;
}
}
'''
    if path == 'src/fallout/misc/main.cpp':
        source = source.replace('::TESForm* LookupForm(unsigned int);', '')
        source = source.replace('dynamic_cast<TESNPC*>(LookupForm(7))',
                                'dynamic_cast<TESNPC*>(::TESForm::GetFormByID(7))')
        start = source.index('struct TaskInit\n{')
        end = source.index('void BGSLoadedReferenceCollection_Create();', start)
        source = source[:start] + 'BSWin32TaskletManager& GetTaskletManager();\n' + source[end:]
        source = source.replace('GetTasks().BSTaskletManager_SignalInstanceAvailable();',
                                '::GetTaskletManager().SignalInstanceAvailable();')
        # The shared tasklet manager owns the startup gate (0x00b00df0).
        # 0x0086cf20 uses the same AutoMemContext as WinMain. Keep each
        # Enter/Leave (including the initial re-entry): Enter replaces the
        # saved context, and the destructor restores the last saved value.
        begin = source.index('struct MemScope\n{')
        end = source.index('struct UpdateInfo\n{', begin)
        source = source[:begin] + source[end:]
        source = source.replace('MemScope memory5(', 'AutoMemContext memory5(')
        source = re.sub(r'(memory5\.Enter\(\d+, true, )("[^"\n]+")',
                        r'\1memorySource', source)
        source = re.sub(r'    AutoMemContext memory5\(10, true, ("[^"\n]+"),',
                        r'    char memorySource[] = \1;\n    AutoMemContext memory5(10, true, memorySource,', source)
        # 0x0086d4c0 receives the shared timer, not a second timer object.
        begin = source.index('class C86D4C0Timer\n{')
        end = source.index('class B86F190Process\n{', begin)
        source = source[:begin] + '''// @fnv 0x0086d4c0
void GameTimerRecord::ClampAt(unsigned int frequency)
{
    fClamp = frequency ? static_cast<float>(1000.0 / frequency) : 0.0f;
}

''' + source[end:]
        begin = source.index('struct TimeInit\n{')
        end = source.index('struct BootInit\n{', begin)
        source = source[:begin] + source[end:]
        source = source.replace('timeInstance.Set(*g_011dee60.Int());',
                                '::g_timeGlobal.ClampAt(*g_011dee60.Int());')
        source = '#include "../../../include/GameTimerRecordGlobals.h"\n' + source
        start = source.index('struct HandlerInit\n{')
        end = source.index('extern int DAT_011a2ffc;', start)
        source = source[:start] + source[end:]
        source = (source.replace('FileInit* aFile = handlerInstance->GetListFile(', 'TESFile* aFile = ::g_dataHandler->GetListFile(')
                  .replace('aFile->Enable(true);', 'aFile->SetChecked(true);')
                  .replace('FileInit* _fallback = handlerInstance->GetListFile(', 'TESFile* _fallback = ::g_dataHandler->GetListFile(')
                  .replace('_fallback->Enable(true);', '_fallback->SetChecked(true);')
                  .replace('handlerInstance->CompileFiles(false);', '::g_dataHandler->CompileFiles(false);')
                  .replace('handlerInstance->Scripts();', '::g_dataHandler->FixAllScriptIDs();'))
        # The PC 0x00464f30 returns its input string unchanged. The
        # adapter's plugin name must stay a pointer on both architectures.
        source = source.replace('GetListFile(PrepareScriptMessage(plugins3[index2]->String(), false))',
                                'GetListFile(plugins3[index2]->String())')
        source = source.replace('reinterpret_cast<FileInit*>(base2->GetFile(0))->Filename()',
                                'base2->GetFile(0)->GetName()')
        # The original startup messages call the empty PC ProgramFlow
        # (0x0040fbe0). Keep its real native provider, not a vararg shell.
        begin = source.index('void BootInit::Main_InitTES(')
        finish = source.index('\nextern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState', begin)
        init_tes = source[begin:finish]
        init_tes = re.sub(r'\bLogInit\("[^"]*"\);', '::ProgramFlow();', init_tes)
        init_tes = init_tes.replace('LogInit("ERROR: Health value is 0 on the Player. Fix \'%s\' with the editor.",\n'
                                    '                    base2->GetFile(0)->GetName());', '::ProgramFlow();')
        source = source[:begin] + init_tes + source[finish:]
        source = source.replace('void LogInit(const char*, ...);', 'void __cdecl ProgramFlow();')
        return (source.replace('extern double(__cdecl* DAT_011f9134)(void*);',
                               'extern float(*DAT_011f9134)(class BSFadeNode*);')
                .replace('BSFadeNode_GetLinkedActorAlpha_Set(double(__cdecl* value)(void*))',
                         'BSFadeNode_GetLinkedActorAlpha_Set(float (*value)(BSFadeNode*))')
                .replace('void* DAT_011f6e08;', 'void (*DAT_011f6e08)(class NiAVObject*);')
                .replace('BSSoundHandle_SetAddMovingSoundCallback(void* obj)',
                         'BSSoundHandle_SetAddMovingSoundCallback(void (*obj)(NiAVObject*))')
                .replace('extern int DAT_01202e98;', 'extern char DAT_01202e98[260];')
                .replace('int* __cdecl BSUtilities_GetLocalAppDataPath()', 'char* BSUtilities_GetLocalAppDataPath()')
                .replace('int* BSUtilities_GetLocalAppDataPath();', 'char* BSUtilities_GetLocalAppDataPath();')
                .replace('extern int DAT_011a2ffc;', '')
                .replace('bool LoadPlugins(int*, int);', '')
                .replace('LoadPlugins(BSUtilities_GetLocalAppDataPath(), DAT_011a2ffc)',
                         'FnvStartup::LoadPluginList(::g_dataHandler, BSUtilities_GetLocalAppDataPath(), "Plugins.txt")')
                .replace('return &DAT_01202e98;', 'return DAT_01202e98;'))
    if path == 'src/fallout/misc/main_rtm_variant.cpp':
        # Transplant the 0x00872430 body to the actual receiver types. The
        # matching build can use different types at one address; native cannot.
        return '''#include "../../../include/TESDataHandler.h"
#include "../../../include/TESFile.h"
#include "fnv_startup_state.h"
#include <stdio.h>
#include <string.h>

// 0x00872430, Main::LoadPluginsFromFile.
bool FnvStartup::LoadPluginList(TESDataHandler* handler, const char* directory, const char* name)
{
    if (!handler || !directory || !name)
        return false;
    char path[260];
    if (strcpy_s(path, sizeof(path), directory) || strcat_s(path, sizeof(path), name))
        return false;
    FILE* file = nullptr;
    if (fopen_s(&file, path, "r") != 0)
        return false;
    bool selected = false;
    char line[512];
    while (fgets(line, sizeof(line), file))
    {
        size_t length = strcspn(line, "\\r\\n");
        if (length < 2 || line[0] == '#')
            continue;
        line[length] = 0;
        if (TESFile* plugin = handler->GetListFile(line))
        {
            plugin->SetChecked(true);
            selected = true;
        }
    }
    fclose(file);
    return selected;
}
'''
    if path == 'src/fallout_shared/tesfile.cpp':
        return source + '''
// 0x00471d00 and 0x00891170. These must use the native TESFile fields.
void TESFile::SetChecked(bool checked)
{
    if (checked)
        m_Flags |= 4;
    else
        m_Flags &= ~(4u | 8u);
}

const char* TESFile::GetName()
{
    return m_Filename;
}
'''
    if path == 'src/bsshader/bsfadenode.cpp':
        # NiObject slot 4 is IsFadeNode (after the destructor/DeleteThis, RTTI
        # and scene-node query). The flags at x86 +0x30 belong to NiAVObject.
        start = source.index('struct Dummy\n{\n    virtual void v0();')
        end = source.index('// Recursively frees the linked list', start)
        source = source[:start] + '''// @fnv 0x00b4dfb0
void SetMovingSoundFadeFlag(NiAVObject* object)
{
    if (object)
        if (BSFadeNode* node = object->IsFadeNode())
            node->m_uFlags |= 0x20000u;
}

''' + source[end:]
        return (source.replace('double(__cdecl* DAT_011f9134)(void*);', 'float(*DAT_011f9134)(BSFadeNode*);')
                .replace('float __fastcall BSFadeNode_GetMaxAlpha(void* param_1)',
                         'float __fastcall BSFadeNode_GetMaxAlpha(BSFadeNode* param_1)'))
    if path == 'src/staging/blk_00860000_od.cpp':
        return source.replace('(BSFadeNodeResult2*)node->QUserData()',
                              'static_cast<BSFadeNodeResult2*>(node->pUserData)')
    if path == 'src/fallout_shared/magic/effectitem.cpp':
        source = source.replace('void __cdecl SetMemContext_00404f30(int);',
                                'namespace fnv_00404f30 { void SetMemContext_00404f30(int); }')
        source = source.replace('    SetMemContext_00404f30(', '    fnv_00404f30::SetMemContext_00404f30(')
        # The old separate objects independently reconstructed the same
        # thread-local slot. Reads and writes must be to the same storage.
        source = source.replace('__declspec(thread) int tlsVar[0x2b4 / 4 + 1];\n', '')
        return source.replace('    tlsVar[0x2b4 / 4] = aiValue;', '    ::DAT_tls_field = aiValue;')
    if path == 'src/staging/blk_004c0000_od.cpp':
        source = source.replace('char* DAT_01202fa0;\n// @fnv 0x004dc110',
                                'extern char DAT_01202fa0[260];\n// @fnv 0x004dc110')
        return source.replace('char** BSUtilities_GetPersonalPath()\n{\n    return &DAT_01202fa0;',
                              'char* BSUtilities_GetPersonalPath()\n{\n    return DAT_01202fa0;')
    if path == 'src/staging/blk_00c20000_od.cpp':
        source = source.replace('extern char DAT_01202fa0;', 'extern char DAT_01202fa0[260];')
        source = source.replace('extern char DAT_01202fa0[256];', 'extern char DAT_01202fa0[260];')
        source = source.replace('extern char DAT_01202938[256];', 'extern char DAT_01202938[260];')
        for base in ('fnv_00c3bbe0', 'fnv_00c3bc80'):
            start = source.index('namespace ' + base + ' {')
            end = source.index('}  // namespace ' + base, start)
            scope = source[start:end]
            scope = re.sub(r'(?m)^extern char (DAT_01202fa0|DAT_01202b48|DAT_01202938)\[[^\n]+\];\n', '', scope)
            scope = re.sub(r'(?m)^(?:void|char\*) __cdecl _str(?:cpy|cat)_s\([^\n]+\);\n', '', scope)
            scope = re.sub(r'\b(DAT_01202fa0|DAT_01202b48|DAT_01202938)\b', r'::\1', scope)
            scope = scope.replace('&::DAT_01202fa0', '::DAT_01202fa0')
            scope = scope.replace('_strcpy_s(', 'strcpy_s(').replace('_strcat_s(', 'strcat_s(')
            source = source[:start] + scope + source[end:]
        return ('char DAT_01202b48[260];\nchar DAT_01202938[260];\n'
                'char DAT_01202a40[260];\nchar DAT_01202c50[260];\n'
                + source.replace('extern "C" unsigned char DAT_01202b48;', '')
                .replace('return &DAT_01202b48;', 'return DAT_01202b48;'))
    if path == 'src/fallout_shared/screencustomsplatter.cpp':
        return source + '\nnamespace FnvStartup { void InitCustomSplatter() { ScreenCustomSplatter::Init(); } }\n'
    if path == 'src/fallout_shared/screensplatter.cpp':
        return source + '\nnamespace FnvStartup { void InitSplatter() { ScreenSplatter::Init(); } }\n'
    if path == 'src/fallout/misc/taskqueueinterface.cpp':
        return source + '''
namespace FnvStartup {
void CopyStringToBuffer(char* output, unsigned int size, const char* text)
{
    TaskQueueInterface::CopyStringToBuffer(output, size, text);
}
}
'''
    if path == 'src/staging/blk_00ac0000_od.cpp':
        source = source.replace('#include "../../include/BSAudioManager.h"',
                                '#include "../../include/BSAudioManager.h"\n#include "../../include/BSAudio.h"')
        return re.sub(
            r'void S_ad8700::BSWin32Audio_Pause\(\)\n\{[^{}]+\}',
            'void BSAudio::PauseSynchTimer()\n{\n'
            '    if (pfnSynchPausedCallback)\n        reinterpret_cast<AudioCallback>(pfnSynchPausedCallback)();\n'
            '    SynchTimer.iFlags |= 1u;\n}', source, count=1)
    if path == 'include/BSAudio.h':
        source = source.replace('virtual void vfn_04(unsigned int);', 'virtual void vfn_04(void* window);')
        return source.replace('    void UnPauseSynchTimer();', '    void PauseSynchTimer();\n    void UnPauseSynchTimer();')
    if path == 'src/bsaudio/bsaudio.cpp':
        return re.sub(r'void BSAudio::UnPauseSynchTimer\(\)\n\{(?:[^{}]|\{[^{}]*\})+\n\}',
                      'void BSAudio::UnPauseSynchTimer()\n{\n'
                      '    if (pfnSynchUnPausedCallback)\n        reinterpret_cast<AudioCallback>(pfnSynchUnPausedCallback)();\n'
                      '    SynchTimer.iFlags &= ~1u;\n}', source, count=1)
    if path == 'include/IMemoryManagerFile.h':
        return '''#pragma once
class IMemoryManagerFile {
public:
    virtual ~IMemoryManagerFile() = default;
    virtual int Read(void*, unsigned) = 0;
    virtual int Write(const void*, unsigned) = 0;
    virtual int Size() = 0;
    virtual void Seek(int) = 0;
};
'''
    if path == 'include/MemoryManagerFile.h':
        return '''#pragma once
#include "IMemoryManagerFile.h"
class MemoryManagerFile final : public IMemoryManagerFile {
public:
    explicit MemoryManagerFile(const char* path);
    ~MemoryManagerFile() override;
    MemoryManagerFile(const MemoryManagerFile&) = delete;
    MemoryManagerFile& operator=(const MemoryManagerFile&) = delete;
    int Read(void*, unsigned) override;
    int Write(const void*, unsigned) override;
    int Size() override;
    void Seek(int) override;
private:
    void* handle;
};
'''
    if path == 'src/fallout/misc/memorymanagerfile.cpp':
        return '#include "fnv_native_memory_file.inl"\n'
    if path == 'src/fallout/misc/seendata.cpp':
        # The matching manifest put this routine with MemoryManagerFile, but it
        # acts on the SeenData bitset. It has no file dependency in the native build.
        return source + '''
struct FUN_008799c0_shell
{
    SeenData mSeenData;
    bool IsValueSeen(void*, unsigned int);
};

bool FUN_008799c0_shell::IsValueSeen(void* row, unsigned int column)
{
    // Matching-only caller shape; its x86 "pointer" is a numeric bit index.
    const auto bit = (column << 4) + static_cast<unsigned int>(reinterpret_cast<uintptr_t>(row));
    return mSeenData.IsBitSet(bit);
}
'''
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        source = re.sub(r'struct FUN_00aa47c0_Class\s*\{[^{}]*\};\n', '', source)
        # 0x00aa47c0 really returns zero without reading either argument in retail.
        source = source.replace('FUN_00aa47c0_Class::MemoryManager_OutputDebugInfo(int, int)',
                                'MemoryManager::OutputDebugInfo(IMemoryManagerFile*, bool)')
        start = source.index('struct FileSizeInfo\n{\n    FileSizeInfo(const char*, int, int, bool);')
        stop = source.index('namespace fnv_005b9540', start)
        source = source[:start] + source[stop:]
        source = re.sub(r'^struct FUN_008783c0 \{[^{}]*\};\n', '', source, flags=re.M)
        source = source.replace('            FUN_008783c0 helper(buf11);', '            MemoryManagerFile helper(buf11);')
        source = source.replace('((FUN_00aa47c0_Class*)MemoryManager_Instance())->MemoryManager_OutputDebugInfo((int)&helper, 0)',
                                '::MemoryManager_Instance()->OutputDebugInfo(&helper, false)')
        return '#include "MemoryManager.h"\n#include "MemoryManagerFile.h"\nMemoryManager* MemoryManager_Instance();\n' + source
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return source + '''
namespace FnvStartup {
TESWorldSpace* FirstWorldSpace(TESDataHandler* handler)
{
    return handler->listWorldSpaces[0].m_item;
}
}
'''
    if path == 'src/fallout_shared/tes.cpp':
        start = source.index('void WorldSpaceAssignment::TES_SetWorldSpace(')
        end = source.index('class Ref458', start)
        function = source[start:end].replace('    if (apWorldSpace && (*(WorldTextureSource**)((char*)this + 0x88)) != apWorldSpace)',
                                              '    if (apWorldSpace && pWorldSpace != apWorldSpace)')
        function = function.replace('(*(WorldTextureSource**)((char*)this + 0x88)) = apWorldSpace;',
                                    'pWorldSpace = apWorldSpace;')
        function = function.replace('(*(WorldTextureSource**)((char*)this + 0x88))->', 'apWorldSpace->')
        function = function.replace('(*(WorldTextureSource**)((char*)this + 0x88))',
                                    'static_cast<WorldTextureSource*>(pWorldSpace)')
        source = source[:start] + function + source[end:]
        return source + '''
namespace FnvStartup {
void SetWorldSpace(void* world, TESWorldSpace* space)
{
    static_cast<WorldSpaceAssignment*>(world)->TES_SetWorldSpace(static_cast<WorldTextureSource*>(space));
}
}
'''
    if path == 'src/staging/blk_00440000_od.cpp':
        return source.replace('((FUN_00c3dfa0_Class*)this)->LoadQueuedPriority(5);',
                              'FnvStartup::LoadAllQueuedPriorities(this);').replace(
            'struct FUN_00456520_Class\n{',
            'namespace FnvStartup { void LoadAllQueuedPriorities(void*); }\nstruct FUN_00456520_Class\n{')
    if path == 'src/staging/blk_00c20000_od_ob1_variant.cpp':
        return source + '''
namespace FnvStartup {
void LoadAllQueuedPriorities(void* manager)
{
    static_cast<IOManager*>(manager)->LoadQueuedPriority(5);
}
}
'''
    return source
