"""Win32 OnIdle, AI pause-fade reads, and the active-frame fade cutoff."""
from x86_doors import edit


def frame_state(text, path):
    decl = 'bool __cdecl TESMain_GetIsInPauseFade();\n'
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'extern int DAT_011f9138;', '''bool FnvFrame::MenuMode = false;
bool FnvFrame::InDialog = false;
bool FnvFrame::InPauseFade = false;
bool FnvFrame::ConsoleVisible = false;
unsigned FnvFrame::FrameCount = 1;''')
        for digit, field, decls, uses in [('b', 'MenuMode', 7, 22), ('c', 'InDialog', 2, 3),
                                          ('e', 'ConsoleVisible', 2, 7)]:
            text = edit(text, f'extern bool DAT_011dea2{digit};\n', '', decls)
            text = edit(text, f'DAT_011dea2{digit}', 'FnvFrame::' + field, uses)
        text = edit(text, 'extern bool g_bB86F190Enabled;\n', '')
        text = edit(text, 'if (g_bB86F190Enabled)', 'if (FnvFrame::MenuMode)')
        text = edit(text, 'extern bool g_bB86F190Pending;', 'static bool g_bB86F190Pending = false;')
        text = edit(text, 'extern int DAT_011a2fe0, DAT_011df674;', 'extern int DAT_011df674;')
        text = edit(text, '++DAT_011a2fe0;', '++FnvFrame::FrameCount;')
        text = edit(text, 'extern bool DAT_011dea2d;\n', '', 4)
        text = edit(text, 'DAT_011dea2d', 'FnvFrame::InPauseFade', 10)
        text = edit(text, 'DAT_011f9138 = DAT_011f9138 + 1;', '++FnvFrame::ActiveFrame;')
        text = edit(text, 'void __cdecl BSFadeNode_IncFadeCounter();\n', '')
        text = edit(text, '        BSFadeNode_IncFadeCounter();', '        ::BSFadeNode_IncFadeCounter();')
    elif path == 'src/bsshader/bsfadenode.cpp':
        # 00B4E6C2 and 00B4EBBF subtract in 32 bits, then branch with
        # signed JGE. Do not compare an unsigned cutoff at frames 0..19.
        text = edit(text, 'extern int DAT_011f9138;\n', '', 2)
        text = edit(text, 'DAT_011f9138 - 20', 'static_cast<int>(FnvFrame::ActiveFrame - 20u)', 2)
        text = edit(text, '= DAT_011f9138;', '= static_cast<int>(FnvFrame::ActiveFrame);', 2)
        text += '\nunsigned FnvFrame::ActiveFrame = 0;\n'
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        text = edit(text, decl, '')
        text = edit(text, 'extern bool DAT_011dea2d;\n', '')
        text = edit(text, 'return DAT_011dea2d;', 'return FnvFrame::InPauseFade;')
    elif path == 'src/fallout/ai/ailineartaskthreadmanager.cpp':
        text = edit(text, decl, '', 2)
    elif path == 'src/fallout/ai/mobileobject.cpp':
        text = edit(text, 'extern int DAT_011a2fe0;\n', '')
        text = edit(text, 'return DAT_011a2fe0;', 'return static_cast<int>(FnvFrame::FrameCount);')
    elif path == 'src/staging/blk_00940000_od.cpp':
        text = edit(text, 'extern bool DAT_011dea2b;\n', '')
        text = edit(text, 'if (DAT_011dea2b || DAT_011dea29)', 'if (FnvFrame::MenuMode || DAT_011dea29)')
    elif path == 'src/gamebryo2.2/corelibs/nimain/niparallelupdatetaskmanager.cpp':
        text = edit(text, 'DAT_011dea2b', 'FnvFrame::MenuMode', 2)
    elif path == 'src/gamebryo2.2/corelibs/nimain/niparallelupdatetaskmanager_decls.h':
        return edit(text, 'extern bool DAT_011dea2b;\n', '')
    else:
        return text
    return '#include "fnv_win32_frame_state.h"\n' + text
