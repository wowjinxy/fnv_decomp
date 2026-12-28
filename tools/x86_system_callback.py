"""Win32 shutdown callback (00869F30) and startup audio getter (0086CE40)."""
from x86_doors import edit

UNIT = 'src/staging/blk_00860000_od.cpp'


def system_callback(text, path):
    if path != UNIT:
        return text
    # 00483710 saves and restores ECX without inspecting the renderer.
    text = edit(text, 'void __fastcall RendererNoOp(NiRenderer* renderer);\n', '')
    text = edit(text, 'RendererNoOp(NiXenonRenderer_GetRenderer());',
                '(void)NiXenonRenderer_GetRenderer(); // 00483710 is empty.')
    text = edit(text, '    void __thiscall BSTaskManager_int64_SetThreadExiting();\n', '')
    text = edit(text, 'DAT_01202d98->BSTaskManager_int64_SetThreadExiting();',
                'reinterpret_cast<FUN_00877d30_Class*>(DAT_01202d98)->BSTaskManager_int64_SetThreadExiting();')
    text = edit(text, 'FNV_869F30_Service* __cdecl BSAudio_QInstance();\n', '')
    text = edit(text, 'FNV_869F30_Service* __cdecl FUN_00b00a00();\n', '')
    text = edit(text, 'BSAudio_QInstance()->method2();', 'BSAudio_QInstance()->vfn_08();')
    # PC tasklet vtable 010A4880[2] is 00B01F50, not the native slot 2.
    text = edit(text, 'FUN_00b00a00()->method2();', 'GetTaskletManager().ShutdownThreads();')
    text = edit(text, 'static void InitializeMainAudio(void* window)',
                'BSAudio* BSAudio_QInstance();\nstatic void InitializeMainAudio(void* window)')
    text = edit(text, '    auto* audio = BSAudio::GetSingleton();\n', '')
    start = text.index('static void InitializeMainAudio(void* window)')
    end = text.index('\n}', start)
    init = edit(text[start:end], 'audio->', 'BSAudio_QInstance()->', 8)
    text = text[:start] + init + text[end:]
    # The movie constructor uses the same getter, then 004F1540 reads byte 4.
    text = edit(text, 'SetEnabled(BSAudio::GetSingleton()->IsEnabled());',
                'static_assert(offsetof(BSAudio, bAudioEnabled) == 4);\n'
                '    SetEnabled(BSAudio_QInstance()->bAudioEnabled);')
    return edit(text, 'from BSAudio::GetSingleton()->IsEnabled().', 'from the audio-enabled byte.')
