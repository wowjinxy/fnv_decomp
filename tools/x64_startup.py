"""Use the native Windows ABI at the reconstructed game entry point."""

import re

from x64_startup_calls import native_startup_calls, port_companion
from x64_startup_renderer import port_renderer, port_renderer_entry
from x64_startup_settings import port_main_settings
from x64_startup_files import port_main_files
from x64_startup_scene import port_scene_entry

WIN32_HEADER = '''#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#include "BSWin32TaskletManager.h"
'''
MESSAGE_BOX_CALLBACK = 'using NativeMessageBox = int (*)(const char*, const char*, unsigned int);'
MESSAGE_PATHS = {
    'MessageHandler_SetAllWarningFileNames': 'UNK_01082a38',
    'MessageHandler_SetProgramFlowFileName': 'UNK_01082a28',
    'MessageHandler_SetProgrammerOutputFileName': 'UNK_01082a10',
    'MessageHandler_SetCrashTraceFileName': 'UNK_01082a00',
}
STARTUP_TEXT = {
    'str_01082ab8': 'FalloutNVGameMutex',
    'str_01082a7c': 'There is already an instance of Fallout: New Vegas running',
    'str_0104df38': 'Error',
    'str_01082a48': 'This application cannot be run from remote desktop.',
    'UNK_01082a38': 'Warnings.txt',
    'UNK_01082a28': 'ProgramFlow.txt',
    'UNK_01082a10': 'ProgrammerOutput.txt',
    'UNK_01082a00': 'StackTrace.txt',
    'UNK_01082978': 'FalloutNVLauncher.exe',
    'UNK_0105bb14': 'DATA',
}


def replace_definition(source, kind, name, replacement):
    return re.sub(r'\b' + kind + ' ' + name + r'\s*\{[^{}]+\};', lambda _: replacement, source, count=1)


def port_frame_update_scalar_leaves(source):
    # Native only: PC 0086e83b -> 0086ef30 and 0086e89c -> 0086efa0.
    # Both no-argument calls use the existing typed bodies above FrameUpdate.
    def require_once(text, anchor):
        if text.count(anchor) != 1:
            raise ValueError('Main FrameUpdate scalar binding source drift: ' + repr(anchor))

    scope = '\nnamespace FrameUpdate {\n'
    address = '\n// @fnv 0x0086e650\n'
    idle = '\nvoid MainLoop::Main_OnIdle()\n{\n'
    end_scope = '\n}\n}\n\nnamespace fnv_008707c0 {\n'
    for anchor in (scope, address, idle, end_scope):
        require_once(source, anchor)
    start, marker, begin, end = (source.index(anchor) for anchor in (scope, address, idle, end_scope))
    if not start < marker < begin < end or '\n// @fnv' in source[marker + len(address):begin]:
        raise ValueError('Main FrameUpdate scalar binding scope order drift')
    prefix, declarations, body, suffix = source[:start], source[start:marker], source[begin:end], source[end:]
    require_once(prefix, '\nvoid bhkWorld_ResetBatchProcessed()\n{\n    DAT_012677a2 = 0;\n}\n')
    require_once(prefix, '\nbool StartMenu_CreditsMenuIsActive()\n{\n'
                         '    return DAT_011daac0 && DAT_011daac0->IsFlagSet((StartMenu::Flag)0x10000);\n}\n')
    for name, result, call_site in (
        ('bhkWorld_ResetBatchProcessed', 'void',
         '    DAT_011de134->FUN_00851d90();\n    bhkWorld_ResetBatchProcessed();\n'
         '    bhkRagdollController_ResetFootCastTimer();\n'),
        ('StartMenu_CreditsMenuIsActive', 'bool',
         '    DAT_01202d98->UpdateQueue();\n    if (!StartMenu_CreditsMenuIsActive())\n'
         '    {\n        if (StartMenu_MainMenuIsActive())\n'),
    ):
        declaration = f'\n{result} __cdecl {name}();\n'
        require_once(declarations, name)
        require_once(body, name)
        require_once(declarations, declaration)
        require_once(body, call_site)
        declarations = declarations.replace(declaration, '\n', 1)
        body = body.replace(call_site, call_site.replace(name + '(', '::' + name + '(', 1), 1)
    return prefix + declarations + source[marker:begin] + body + suffix


def port_main(source):
    source = port_frame_update_scalar_leaves(source)
    # The old declarations only worked because the x86 comparison resolved
    # them by address. Use the SDK declarations and stop truncating handles.
    source = re.sub(r'(?m)^namespace main_win32 \{\n[^{}]+?\n\}  // namespace main_win32\n', '', source)
    source = re.sub(r'(?m)^extern "C" __declspec\(dllimport\) [^\n]+'
                    r'\b(?:GetForegroundWindow|DebugBreak|GetAsyncKeyState|CreateDirectoryA|GetWindowLongA|'
                    r'AdjustWindowRectEx|SetWindowPos)\([^\n;]*\);\n', '', source)
    source = re.sub(r'\b(?:main_win32|fnv_00872570)::'
                    r'(?=(?:MessageBoxA|ExitProcess|GetWindowLongA|AdjustWindowRectEx|SetWindowPos)\()', '::', source)
    source = source.replace('main_win32::', '::')
    source = replace_definition(source, 'struct', 'WindowRect_ML', 'using WindowRect_ML = RECT;')

    for name, sdk_type in (('Rect86', 'RECT'), ('SystemInfo86', 'SYSTEM_INFO'),
                           ('WindowClass86', 'WNDCLASSA'), ('Message86', 'MSG')):
        source = replace_definition(source, 'struct', name, f'using {name} = {sdk_type};')

    entry = source.index('int __stdcall WinMain_0086a850(')
    end = source.index('\n// @fnv', entry)
    prefix, body, suffix = source[:entry], source[entry:end], source[end:]
    # These are the implementations bound to the same addresses in units.json.
    prefix = prefix.replace('int __cdecl NiStaticDataManager_Init(...);', 'void NiStaticDataManager_Init(void*);')
    for name in ('BSMain_InitSDM', 'Menu_InitSDM', 'TES_InitSDM'):
        prefix = prefix.replace(f'int __cdecl {name}(...);', f'void {name}();')
    prefix = prefix.replace('int __cdecl FixedStrings_InitSDM(...);',
                            'class BipedNodeNames { public: static void FixedStrings_InitSDM(); };')
    prefix = prefix.replace('int __cdecl MessageBoxA_0(...);', 'int MessageBoxA_0(const char*, const char*, unsigned int);')
    prefix = prefix.replace('int __cdecl MessageHandler_Init(...);', MESSAGE_BOX_CALLBACK + '\n'
                            'void MessageHandler_Init(unsigned char, unsigned char, unsigned char, unsigned char, NativeMessageBox);')
    for name, path in MESSAGE_PATHS.items():
        prefix = prefix.replace(f'int __cdecl {name}(...);', f'void {name}(const char*);')
        prefix = prefix.replace(f'extern unsigned char {path};', f'extern const char {path}[];')
        body = body.replace(f'{name}(&{path})', f'{name}({path})')
    # These literals are read-only values in the matching recipe, not storage
    # to import from a running copy of the retail binary.
    for name, value in STARTUP_TEXT.items():
        prefix = re.sub(r'(?m)^extern (?:const char|char|unsigned char) ' + name + r'(?:\[\])?;$',
                        f'static constexpr char {name}[] = "{value}";', prefix)
    for old, new in (('_DAT_011a2ff0', 'MainIniName'), ('_DAT_011a2ff8', 'PrefsIniName')):
        prefix = prefix.replace(f'extern char* {old};', '')
        body = body.replace(old, 'FnvStartup::' + new)
    prefix = prefix.replace('extern unsigned char UNK_01082990;', '')
    body = body.replace('&UNK_01082990', 'FnvStartup::LegacyRegistryPath')
    body = body.replace('&UNK_01082978', 'UNK_01082978')
    body = body.replace('&UNK_0105bb14', 'UNK_0105bb14')
    body = body.replace('FUN_00406d50(', 'strcat_s(')
    prefix = prefix.replace('int __cdecl FUN_00406d50(...);', '')
    prefix = prefix.replace('int __cdecl FillUserNameGlobal(...);', 'void FillUserNameGlobal(const char*);')
    prefix = prefix.replace('int __cdecl BSStream_InitLoaders(...);', 'void BSStream_InitLoaders();')
    prefix = prefix.replace('extern unsigned char UNK_0086a0a0;',
                            'namespace fnv_0086a0a0 { LRESULT CALLBACK WinProc(HWND, UINT, WPARAM, LPARAM); }')
    prefix = prefix.replace('    Receiver86* FUN_0086c160(unsigned int, unsigned int);',
                            '    static Receiver86* CreateMain(HWND, HINSTANCE);')
    prefix = prefix.replace('    void SetComponents(float, float, float);',
                            '    void SetComponents(float a, float b, float c) { x = a; y = b; z = c; }')
    for name in ('011dea3c', '01202d98', '011dea10'):
        prefix = prefix.replace(f'extern unsigned int _DAT_{name};', f'extern Receiver86* _DAT_{name};')
    prefix = prefix.replace('extern unsigned int _DAT_011d8804;', '')
    prefix = prefix.replace('    Receiver86* FUN_007005d0();', '').replace('    void* FUN_0086bf10(unsigned int);', '')
    prefix = prefix.replace('extern char* _DAT_011a2fe8;', '')
    prefix = prefix.replace('    void TESMain_InitRenderer();', '')
    prefix = prefix.replace('    Device86* NiXenonRenderer_GetD3DDevice();', '')
    # The PC .rdata contains 2048.0f at 0x01018bfc and 128.0f at
    # 0x0101e704. These are values, not a dependency on x86 storage.
    prefix = prefix.replace('extern float _DAT_01018bfc;', 'static constexpr float PlayerStartXY = 2048.0f;')
    prefix = prefix.replace('extern float _DAT_0101e704;', 'static constexpr float PlayerStartZ = 128.0f;')
    body = body.replace('position25.SetComponents(_DAT_01018bfc, _DAT_01018bfc, _DAT_0101e704);',
                        'position25.SetComponents(PlayerStartXY, PlayerStartXY, PlayerStartZ);')
    # The other owner-facing declaration (in the persistent renderer data
    # unit) already uses C linkage. Keep one flag, cleared until WinMain sets it.
    prefix = prefix.replace('extern unsigned char DAT_011f4509;', 'extern "C" { unsigned char DAT_011f4509 = 0; }')
    body = body.replace('_DAT_011a2fe8', 'FnvStartup::WindowClass')
    body = body.replace('NiXenonRenderer_GetRenderer()->NiXenonRenderer_GetD3DDevice()->TestCooperativeLevel()',
                        'FnvStartup::TestRendererDevice()')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->TESMain_InitRenderer();', 'TESMain_InitRenderer(_DAT_011dea0c);')

    # Use WinMain as the standard CRT entry target. The retail helper still
    # takes the same semantic arguments, including the native HINSTANCE.
    body = body.replace('unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4',
                        'HINSTANCE instance, HINSTANCE, LPSTR, int')
    for old, new in (
        ('int shellResult10;', 'HINSTANCE shellResult10;'),
        ('unsigned short* option6;', 'wchar_t* option6;'),
        ('unsigned short** arguments5;', 'LPWSTR* arguments5;'),
        ('int gameWindow3;', 'HWND gameWindow3;'),
        ('unsigned int window1;', 'HWND window1;'),
        ('unsigned int mutex17;', 'HANDLE mutex17;'),
        ('int existingWindow30;', 'HWND existingWindow30;'),
        ('::CreateMutexA(0, 0, &str_01082ab8)', '::CreateMutexA(nullptr, FALSE, str_01082ab8)'),
        ('&str_01082a7c, &str_0104df38', 'str_01082a7c, str_0104df38'),
        ('&str_01082a48, &str_0104df38', 'str_01082a48, str_0104df38'),
        ('systemInfo7.processors', 'systemInfo7.dwNumberOfProcessors'),
        ('(unsigned short**)::CommandLineToArgvW', '::CommandLineToArgvW'),
        ('::ShellExecuteA(0, 0, launchPath0, 0, 0, 1)', '::ShellExecuteA(nullptr, nullptr, launchPath0, nullptr, nullptr, SW_SHOWNORMAL)'),
        ('if (shellResult10 != 0)', 'if (reinterpret_cast<INT_PTR>(shellResult10) > 32)'),
        ('FixedStrings_InitSDM();', 'BipedNodeNames::FixedStrings_InitSDM();'),
        ('windowClass10.procedure = &UNK_0086a0a0;', 'windowClass10.lpfnWndProc = fnv_0086a0a0::WinProc;'),
        ('windowClass10.classExtra', 'windowClass10.cbClsExtra'),
        ('windowClass10.windowExtra', 'windowClass10.cbWndExtra'),
        ('windowClass10.instance = param_1', 'windowClass10.hInstance = instance'),
        ('windowClass10.icon = ::LoadIconA(param_1, 0x65)',
         'windowClass10.hIcon = ::LoadIconA(instance, MAKEINTRESOURCEA(0x65))'),
        ('windowClass10.cursor', 'windowClass10.hCursor'),
        ('windowClass10.background = ::GetStockObject(4)', 'windowClass10.hbrBackground = static_cast<HBRUSH>(::GetStockObject(BLACK_BRUSH))'),
        ('windowClass10.className', 'windowClass10.lpszClassName'),
        ('windowClass10.menu', 'windowClass10.lpszMenuName'),
        ('0, param_1, 0);', 'nullptr, instance, nullptr);'),
        ('                globalsAllocation7 = (Receiver86*)operator new(0xa4);\n'
         '                newGlobals20 = globalsAllocation7 ? globalsAllocation7->FUN_0086c160(window1, param_1) : 0;',
         '                if (!window1)\n                    return 1;\n'
         '                newGlobals20 = Receiver86::CreateMain(window1, instance);'),
        ('                Receiver86* globalsAllocation7;\n', ''),
        ('                interfaceAllocation2 = (Receiver86*)operator new(8);\n'
         '                newInterface17 = interfaceAllocation2 ? interfaceAllocation2->FUN_007005d0() : 0;\n'
         '                _DAT_011d8804 = (unsigned int)newInterface17;', '                FnvStartup::CreateFaderManager();'),
        ('                interfaceToDelete85 = (Receiver86*)_DAT_011d8804;\n'
         '                interfaceDeleteTarget24 = interfaceToDelete85;\n'
         '                interfaceDeleteTarget24 ? interfaceDeleteTarget24->FUN_0086bf10(1) : 0;',
         '                FnvStartup::DestroyFaderManager();'),
        ('ourMemset(&message0, 0, 0x1c);', 'message0 = {};'),
        ('gameWindow3 = ((Receiver86*)_DAT_011dea0c)->FUN_0044ddc0();', 'gameWindow3 = window1;'),
        ('(int)GetForegroundWindow() == gameWindow3', '::GetForegroundWindow() == gameWindow3'),
    ):
        body = body.replace(old, new)
    body = re.sub(r'(?m)^ +Receiver86\* (?:interfaceAllocation2|newInterface17|interfaceToDelete85|interfaceDeleteTarget24);\n', '', body)
    body = body.replace('*_DAT_011dea0c != \'\\0\'', 'FnvStartup::MainIsPaused(_DAT_011dea0c)')
    body = body.replace("*_DAT_011dea0c = '\\0';", 'FnvStartup::SetMainPaused(_DAT_011dea0c, false);')
    body = body.replace("*_DAT_011dea0c = '\\x01';", 'FnvStartup::SetMainPaused(_DAT_011dea0c, true);')
    for previous, enabled in (('1', 'true'), ('0', 'false')):
        body = body.replace(f'((Receiver86*)_DAT_011dea0c)->FUN_004f15a0({previous});',
                            f'FnvStartup::SetMainActivationFlag(_DAT_011dea0c, {enabled});')
    prefix, body, suffix = native_startup_calls(prefix, body, suffix)
    prefix, body = port_main_settings(prefix, body)
    prefix, body = port_main_files(prefix, body)
    prefix, body = port_scene_entry(prefix, body)
    prefix, body = port_renderer_entry(prefix, body)
    # WinProc and WinMain already share the typed constructor's owner. A
    # second x86-address global would split their view of Main's lifetime.
    prefix = prefix.replace('extern unsigned char* _DAT_011dea0c;\n', '')
    body = body.replace('                _DAT_011dea0c = (unsigned char*)newGlobals20;\n', '')
    # 0086b8f7 is the only call to the deleting destructor, with flags == 1.
    begin = body.index('                globalsToDelete3 = ')
    end = body.index('                _DAT_011dea0c = (unsigned char*)0x0;', begin)
    body = (body[:begin] + '                FnvStartup::DestroyMain();\n                newGlobals20 = nullptr;'
            + body[body.index('\n', end):])
    body = re.sub(r'(?m)^ +Receiver86\* (?:globalsToDelete3|globalsDeleteTarget3);\n', '', body)
    prefix = prefix.replace('    void* FUN_0086bf40(unsigned int);\n', '').replace('int __cdecl FUN_0086bf40(...);\n', '')
    prefix = prefix[:prefix.index('struct FUN_0086bf40\n{')] + prefix[prefix.index('extern int DAT_011dea18;'):]
    prefix = prefix.replace('extern int DAT_011dea18;', '').replace(
        'int __cdecl TESMain_GetObjectLODRoot()\n{\n    return DAT_011dea18;',
        'NiNode* __cdecl TESMain_GetObjectLODRoot()\n{\n    return FnvStartup::ObjectLodRoot();')
    body = body.replace('_DAT_011dea0c', 'newGlobals20')
    # The immediate call after RefreshInterfaceState at PC 0x0086b267 is
    # to the original 0x00483710 empty hook, not a virtual ClearData call.
    prefix = prefix.replace('    void FUN_00483710();\n', '')
    prefix = prefix.replace('int __cdecl FUN_00483710(...);\n', '')
    body = body.replace('((Receiver86*)_DAT_011dea3c)->FUN_00483710();',
                        '// The original post-refresh hook has an empty PC body.')
    body = body.replace('BGSSaveLoadManager::GetSaveDirectory(path2);',
                        'if (!FnvStartup::InitializeProfilePaths(path2))\n'
                        '            {\n'
                        '                ::MessageBoxA(nullptr, "Could not locate or create Fallout.ini.", str_0104df38, MB_OK | MB_ICONERROR);\n'
                        '                return 1;\n'
                        '            }')
    prefix = (
        '#include "../../../include/BGSSaveLoadManager.h"\n'
        '#include "../../../include/LoadingMenu.h"\n'
        '#include "../../../include/INISettingCollection.h"\n'
        '#include "../../../include/INIPrefSettingCollection.h"\n'
        '#include "../../../include/TESDataHandler.h"\n'
        '#include "fnv_startup_state.h"\n'
        '#include "fnv_profile_paths.h"\n'
        '#include "fnv_file_finder.h"\n'
        'class TESDataHandler;\nclass TESWorldSpace;\nclass MemoryManager;\n'
        'namespace FnvStartup {\n'
        'void InitCustomSplatter();\nvoid InitSplatter();\nvoid CopyStringToBuffer(char*, unsigned int, const char*);\n'
        'TESWorldSpace* FirstWorldSpace(TESDataHandler*);\nvoid SetWorldSpace(void*, TESWorldSpace*);\n'
        'void ApplyMainActive(void*, bool);\nvoid InitWorld(void*, void*);\nvoid OnIdle(void*);\nvoid ResetGame(void*, bool);\n'
        'void LoadAllQueuedPriorities(void*);\n'
        '}\n' + prefix
    )
    suffix = '''
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show)
{
    return WinMain_0086a850(instance, previous, command_line, show);
}
''' + suffix
    # One owner of this header-defined function is enough for the native link.
    return WIN32_HEADER + '#define FNV_NATIVE_MAIN_DEFINITION\n' + prefix + body + suffix


def port_main_constructor(source):
    # Keep the owner, its factory and destruction together; the x86 matcher
    # emitted a different shell for each method over the same Main object.
    begin = source.index('struct FUN_00aa53f0\n{')
    end = source.index('}  // namespace fnv_0086c880', begin) + len('}  // namespace fnv_0086c880')
    source = source[:begin] + '#include "fnv_native_main.inl"\n' + source[end:]
    begin = source.index('void __cdecl ShutdownInput();\nstruct FUN_0086c850_shell')
    end = source.index('struct RegionPointList;', begin)
    source = source[:begin] + source[end:]
    begin = source.index('struct FUN_0086c850_cls')
    end = source.index('extern bool DAT_011a9604;', begin)
    source = source[:begin] + source[end:]
    source = source.replace('!((unsigned char*)MessageHandler::pHandler)[4]', '!MessageHandler::pHandler->bStatic')
    source = source.replace('and its byte at offset 4 is zero.', 'and it is not static.')
    begin = source.index('struct FUN_0086ce40_class')
    end = source.index('struct NiVisibleArray;', begin)
    source = source[:begin] + '''// 0086ce40: assign the six callbacks without converting their addresses to integers.
static void InitializeMainAudio(void* window)
{
    BSWin32Audio_Create();
    auto* audio = BSAudio::GetSingleton();
    audio->pfnIDCallback = reinterpret_cast<void*>(&GetSoundPathAndFlags);
    audio->pfnNameCallback = reinterpret_cast<void*>(&SoundPlaybackManager::ResolveSoundName);
    audio->pfnRandomFilenameCallback = reinterpret_cast<void*>(&FindDialogueFile);
    audio->pfnSettingsCallback = reinterpret_cast<void*>(&ApplySoundFormToGameSound);
    audio->pfnSynchPausedCallback = reinterpret_cast<void*>(&FalloutRadio_RadioSynchPaused);
    audio->pfnSynchUnPausedCallback = reinterpret_cast<void*>(&FalloutRadio::RadioSynchUnPaused);
    audio->vfn_0c(reinterpret_cast<AudioCallback>(&GetSoundLoopPoints));
    audio->vfn_04(window);
    FalloutAudioMedia_Startup();
}

''' + source[end:]
    source = '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiPointer.h"\n' + source
    source = source.replace('namespace fnv_0086a0a0 {\n#pragma pack(push, 8)\n#include <windows.h>\n#pragma pack(pop)',
                            'namespace fnv_0086a0a0 {')
    source = source.replace('    if (NiXenonRenderer_GetRenderer())\n    {\n        NiRenderer* renderer = NiXenonRenderer_GetRenderer();\n'
                            '        renderer->Unk_23();\n    }',
                            '    if (auto* renderer = NiRenderer::ms_pRenderer)\n        renderer->Unk_23();', 1)
    source = WIN32_HEADER + '#include "fnv_startup_state.h"\n' + source
    return port_window_calls(source)


def port_window_calls(source):
    region = 'namespace fnv_0086a0a0 {'
    begin = source.index(region)
    end = source.index('}  // namespace fnv_0086a0a0', begin)
    prefix, proc, tail = source[:begin], source[begin:end], source[end:]
    callers = '''#include "fnv_native_controls.h"
bool Interface_IsMenuQueuedToOpen();
int Tile_GetMenuByClass(int);
void Interface_QueueMenuCreate(int, int, int, int, int);
void TESRenderer_Reposition(int, int);
unsigned char TESRenderer_GetFullScreen();
void* TESRenderer_GetHWND();
bool InterfaceManager_Has360Controller();
namespace fnv_004b7210 { struct UIRoot; UIRoot* InterfaceManager_GetSingleton(); }
namespace FnvStartup { void ApplyMainActive(void*, bool); bool HandleMainMouseMove(void*, int, int); }
'''
    for old in (
        'bool Interface_IsMenuQueuedToOpen();',
        'int __cdecl Tile_GetMenuByClass(int);',
        'void __cdecl Interface_QueueMenuCreate(int, int, int, int, int, int);',
        'void __cdecl TESRenderer_Reposition(int, int);',
        'bool TESRenderer_GetFullScreen();',
        'int TESRenderer_GetHWND();',
        'int Renderer_GetNIRenderer();',
        'void InterfaceManager_GetSingleton();',
        'bool InterfaceManager_Has360Controller();',
        'extern Obj* DAT_011dea0c;',
        'extern Obj2 DAT_011deb30;',
    ):
        proc = proc.replace(old, '')
    proc = proc.replace('    switch (msg)\n', '    void* main = FnvStartup::MainInstance();\n    switch (msg)\n', 1)
    proc = re.sub(r'struct (?:Obj2?|Inner)\s*\{[^{}]*\};\n', '', proc)
    # These bytes' only PC references are in WinProc. The initialized cursor
    # state is one in the executable; the NC activation latch starts at zero.
    proc = proc.replace('extern char DAT_011deef4;', 'static char DAT_011deef4 = 0;')
    proc = proc.replace('extern unsigned char DAT_011a3014;', 'static unsigned char DAT_011a3014 = 1;')
    proc = proc.replace('DAT_011deb30.X()', 'FnvStartup::MainHasBackgroundSceneReference()')
    proc = proc.replace('if (DAT_011dea0c)', 'if (main)')
    proc = proc.replace('DAT_011dea0c->A(1);', 'FnvStartup::ApplyMainActive(main, true);')
    proc = proc.replace('DAT_011dea0c->A(0);', 'FnvStartup::ApplyMainActive(main, false);')
    proc = proc.replace('DAT_011dea0c->F();', 'FnvStartup::RequestQuit(main);')
    proc = proc.replace('DAT_011dea0c->D()', 'FnvStartup::MainIsActive(main)')
    # The x86 getter folded with PatrolPackage::TESRegionData_GetOverride:
    # it reads Main's byte-only activation prefix, not a PatrolPackage.
    proc = proc.replace('DAT_011dea0c->E()', 'FnvStartup::MainActivationFlag(main)')
    # 00877720 returns the controls singleton; the pushed zero belongs to
    # 00a23c00 (foreground exclusive), not to the getter.
    proc = proc.replace('DAT_011dea0c->B(0)->C();', 'FnvInput::RecreateMouse(hWnd, false);')
    proc = proc.replace('DAT_011dea0c->B0()', 'FnvInput::Instance()')
    proc = proc.replace('if (DAT_011dea0c->H((WORD)(lParam & 0xffff), (WORD)(((unsigned)lParam >> 16) & 0xffff)))',
                        'if (main && FnvStartup::HandleMainMouseMove(main, static_cast<short>(LOWORD(lParam)),'
                        ' static_cast<short>(HIWORD(lParam))))')
    proc = proc.replace('Interface_QueueMenuCreate(6, 0, 0, 0, 1, 0);', '::Interface_QueueMenuCreate(6, 0, 0, 0, 1);')
    for name in ('Interface_IsMenuQueuedToOpen', 'Tile_GetMenuByClass', 'TESRenderer_Reposition',
                 'TESRenderer_GetFullScreen', 'InterfaceManager_Has360Controller'):
        proc = proc.replace(name + '(', '::' + name + '(')
    proc = proc.replace('Renderer_GetNIRenderer()', 'FnvStartup::HasRenderer()')
    proc = proc.replace('InterfaceManager_GetSingleton();', 'fnv_004b7210::InterfaceManager_GetSingleton();')
    proc = proc.replace('int* p = (int*)lParam;\n            ::TESRenderer_Reposition(p[2], p[3]);',
                        'auto* position = reinterpret_cast<const WINDOWPOS*>(lParam);\n'
                        '            ::TESRenderer_Reposition(position->x, position->y);')
    proc = proc.replace('if (TESRenderer_GetHWND() == (int)hWnd)',
                        'if (::TESRenderer_GetHWND() == hWnd)')
    return prefix + callers + proc + tail


def port_message_handler(source):
    # The returned value is a button ID, not an address. Keep the original
    # hook and hook removal logic, but pass and invoke a real function pointer.
    source = source.replace('typedef void*(__cdecl* PFN_00c3c100)(void*, void*, unsigned int);',
                            MESSAGE_BOX_CALLBACK)
    source = source.replace('extern PFN_00c3c100 DAT_01202d5c;', 'extern NativeMessageBox DAT_01202d5c;')
    source = source.replace('unsigned int apMessageBoxCallback)', 'NativeMessageBox apMessageBoxCallback)')
    source = source.replace('reinterpret_cast<PFN_00c3c100>(apMessageBoxCallback)', 'apMessageBoxCallback')
    source = re.sub(r'void\* __cdecl (MessageHandler_DoMessageBox\()void\*([^,]*), void\*',
                    r'int __cdecl \1const char*\2, const char*', source)
    source = re.sub(r'(int __cdecl MessageHandler_DoMessageBox\([^{};]+\)\n\{\n)    void\* r = 0;',
                    r'\1    int r = 0;', source)
    source = source.replace('void* __cdecl MessageHandler_MenuMessageBoxYesNo(void* apMessageText)',
                            'int __cdecl MessageHandler_MenuMessageBoxYesNo(const char* apMessageText)')
    source = source.replace('void* __cdecl MessageHandler_MenuMessageBoxYesNoAll(void* apMessageText)',
                            'int __cdecl MessageHandler_MenuMessageBoxYesNoAll(const char* apMessageText)')
    source = source.replace('    void* result;\n    DAT_01202d55 = 1;', '    int result;\n    DAT_01202d55 = 1;')
    return source.replace('void* result = MessageHandler_DoMessageBox(', 'int result = MessageHandler_DoMessageBox(')


def port_startup(source, path):
    source = port_renderer(source, path)
    source = port_companion(source, path)
    if path == 'src/fallout/misc/main.cpp':
        source = port_main(source)
        # A typed call into the constructor's translation unit, rather than a
        # cross-class alias to the x86 constructor address.
        return source + '''
void* FnvCreateNativeMain(void*, void*);
Receiver86* Receiver86::CreateMain(HWND window, HINSTANCE instance)
{
    return static_cast<Receiver86*>(FnvCreateNativeMain(window, instance));
}
'''
    if path == 'src/fallout/misc/main.h':
        return source.replace('// @fnv 0x004dc650', '#ifdef FNV_NATIVE_MAIN_DEFINITION\n// @fnv 0x004dc650').replace(
            '    spMenuSceneGraph = new SceneGraph("3DMenu", false, 0);\n}\n',
            '    spMenuSceneGraph = new SceneGraph("3DMenu", false, 0);\n}\n#endif\n')
    if path == 'src/staging/blk_00860000_od.cpp':
        return '#include "fnv_startup_scene.h"\n' + port_main_constructor(source)
    if path in {'src/staging/blk_00c20000_od.cpp', 'src/staging/blk_00c20000_od_ob1_variant.cpp'}:
        return port_message_handler(source)
    return source
