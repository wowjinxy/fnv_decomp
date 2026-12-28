"""Win32 shutdown callback (00869F30) and startup audio getter (0086CE40)."""
from x86_doors import block, edit

UNIT = 'src/staging/blk_00860000_od.cpp'
CACHE = 'src/bssystem/bsfilecache.cpp'


def cache_pause(text):
    # 00B01130 is distinct from the non-blocking pause used during startup.
    text = block(text, 'class B01130Task\n', '// @fnv 0x00b01130', '')
    return block(text, 'void B01130Task::BSFileCache_ForcePauseAndWaitForIdle()',
                 'struct S : public BSFileCache', '''void BSFileCache::ForcePauseAndWaitForIdle()
{
    static_assert(sizeof(BSFileCache) == 0x64);
    static_assert(offsetof(BSFileCache, hFileCachingThreadHandle) == 0x60);
    static_assert(offsetof(BSFileCache, eFileCacheState) == 0x5c);
    static_assert(offsetof(BSFileCache, bInPauseLoop) == 0x47);
    if (!hFileCachingThreadHandle)
        return;
    if (eFileCacheState == FILE_CACHING_IN_PROGRESS || eFileCacheState == FILE_CACHING_PAUSED)
        eFileCacheState = FILE_CACHING_FORCE_PAUSED;
    if (eFileCacheState == FILE_CACHING_PAUSED || eFileCacheState == FILE_CACHING_FORCE_PAUSED)
    {
        while (!static_cast<const volatile bool&>(bInPauseLoop))
            Sleep(10);
    }
}

''')


def system_callback(text, path):
    if path == 'include/BSFileCache.h':
        return edit(text, '    void ForcePauseForStartup();',
                    '    void ForcePauseForStartup();\n    void ForcePauseAndWaitForIdle();')
    if path == CACHE:
        return '#include <cstddef>\n' + cache_pause(text)
    if path == 'src/fallout_shared/modelloader.cpp':
        # Both PC exits now belong to the native worker owner (see below).
        text = block(text, 'struct FUN_00442630Class\n{\n    char m_auiShapeKeys',
                     '// @fnv 0x00446a40', '')
        return block(text, 'namespace fnv_00449030 {', 'namespace fnv_004490e0 {', '')
    if path != UNIT:
        return text
    # 00483710 saves and restores ECX without inspecting the renderer.
    text = edit(text, 'void __fastcall RendererNoOp(NiRenderer* renderer);\n', '')
    text = edit(text, 'RendererNoOp(NiXenonRenderer_GetRenderer());',
                '(void)NiXenonRenderer_GetRenderer(); // 00483710 is empty.')
    text = block(text, 'struct FUN_00877d30_Class\n', 'namespace fnv_00877d80 {', '')
    text = block(text, 'struct FNV_869F30_Manager\n', 'void __cdecl FalloutAudioMedia_Shutdown();', '')
    text = edit(text, '''        if (DAT_01202d98)
        {
            DAT_01202d98->IOManager_Pause();
        }''', '        FnvStartup::PauseWorldLoading();', 2)
    text = edit(text, '''        DAT_011c3b3c->CallMemberFunction();
        DAT_01202d98->BSTaskManager_int64_SetThreadExiting();
        DAT_01202d98->IOManager_Resume();''', '''        FnvStartup::RequestWorldLoadingExit();
        FnvStartup::ResumeWorldLoading();''')
    text = edit(text, 'BSAudio_QInstance()->method2();', 'BSAudio_QInstance()->vfn_08();')
    # PC tasklet vtable 010A4880[2] is 00B01F50, not the native slot 2.
    text = edit(text, 'FUN_00b00a00()->method2();', 'GetTaskletManager().ShutdownThreads();')
    # 00AFF100 returns the same Win32 cache used for the initial file list.
    text = '#include "fnv_world_loading.h"\n#include "BSFileCache.h"\n' + text
    text = edit(text, 'FUN_00aff100()->BSFileCache_ForcePauseAndWaitForIdle();',
                'BSFileCache::GetRandomGenerator().ForcePauseAndWaitForIdle();')
    text = edit(text, 'FUN_00aff100()->method2();', 'BSFileCache::GetRandomGenerator().vf02();')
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
