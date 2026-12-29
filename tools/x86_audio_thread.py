"""Win32 audio: resume, suspend and final shutdown are three different paths."""

from x86_audio_manager import BASE, MANAGER
from x86_doors import block, edit


SUSPEND = '''static_assert(offsetof(BSAudioManager, dwAudioThreadID) == 0x138);
static_assert(offsetof(BSAudioManager, pUpdateThread) == 0x13c);
static_assert(offsetof(BSAudioManagerThread, doneSemaphore30) == 0x30);
static_assert(offsetof(BSAudioManagerThread, workSemaphore3c) == 0x3c);
static_assert(offsetof(BSAudioManagerThread, waiting48) == 0x48);

// 00ae78e0: the worker, not the sender, clears waiting48 after its wait.
void BSAudioManagerThread::Wakeup()
{
    if (waiting48)
        doneSemaphore30.Signal();
}

// @fnv 0x00ada020
void BSAudioManager::SuspendAudioThread()
{
    if (pUpdateThread)
        pUpdateThread->Wakeup();
    BSAudioManager_ComposeMessage(0x35, 0, 0, 0, nullptr, NiPoint3::ZERO);
    if (pUpdateThread)
        pUpdateThread->workSemaphore3c.Wait();
}

'''

STOP = '''// @fnv 0x00ada0f0
void BSAudioManager::StopAudioThread()
{
    if (pUpdateThread)
        pUpdateThread->Wakeup();
    BSAudioManager_ComposeMessage(0x34, 0, 0, 0, nullptr, NiPoint3::ZERO);
    if (pUpdateThread)
    {
        pUpdateThread->workSemaphore3c.Wait();
        pUpdateThread->StopAndCloseHandle();
    }
}

'''


def audio_thread(text, path):
    if path == 'include/BSAudioManager.h':
        text = edit(text, '    void StartAudioThreads();\n    void StopAudioThreads();\n', '')
        text = edit(text, 'void BSAudioManager_SuspendAudioThread();', 'void SuspendAudioThread();')
        return edit(text, 'void BSAudioManager_StopAudioThread();', 'void StopAudioThread();')
    if path == 'include/BSAudioManagerThread.h':
        return edit(text, '    void Suspended();', '    void Wakeup();\n    void Suspended();')
    if path == 'src/bsaudio/bsaudio.cpp':
        text = edit(text, '.StartAudioThreads();', '.StartAudioThread();')
        text = edit(text, '.StopAudioThreads();', '.SuspendAudioThread();')
        return edit(text, '.BSAudioManager_StopAudioThread();', '.StopAudioThread();')
    if path == BASE:
        text = edit(text, 'void __cdecl SetAudioThreadName(int hThread, const char* nPriority);',
                    'void __cdecl SetDebuggerThreadName(unsigned long threadId, const char* name);')
        return edit(text, 'SetAudioThreadName(iThreadIdentifier,', 'SetDebuggerThreadName(iThreadIdentifier,')
    if path == MANAGER:
        text = block(text, 'struct AudioObjectPtr\n', 'namespace fnv_00adb4e0 {', SUSPEND)
        return block(text, 'namespace fnv_00ada0f0 {', 'namespace fnv_00ada330 {', STOP)
    return text
