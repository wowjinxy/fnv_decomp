"""Use the complete PC sound-state record for voice sync, including its debug data."""

from x86_audio_manager import BASE, MANAGER
from x86_doors import block, edit


SYNC = '''// @fnv 0x00ada330
void BSAudioManager::BSAudioManager_SynchVoiceStates()
{
    auto* lock = reinterpret_cast<CritSecA*>(StateCritSection);
    EnterCriticalSection(lock);
    if (StateUpdateMap.count) {
        auto pos = StateUpdateMap.GetFirstPos();
        while (pos) {
            unsigned key;
            AudioSoundInfo* incoming;
            StateUpdateMap.GetNext(pos, key, incoming);
            AudioSoundInfo* old;
            while (SoundStateMap.GetAt(key, old)) {
                while (SoundStateMap.RemoveAt(key)) {}
                delete old;
            }
            if (incoming->m_uiSoundID)
                SoundStateMap.SetAt(key, incoming);
            else
                delete incoming;
        }
        // Nodes only: surviving records now belong to SoundStateMap.
        StateUpdateMap.RemoveAll();
    }
    LeaveCriticalSection(lock);
}

'''


PROCESS = '''extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(CritSecA*);

// Remaining playback implementation is separate from message processing.
struct AudioHelperB
{
    void BSAudioManager_ProcessSoundUpdates();
};

// @fnv 0x00addc00
void BSAudioManager::BSAudioManager_Process()
{
    DAT_011f6d98->SynchTimer.BSAudioSynchTimer_Update();
    auto* lock = reinterpret_cast<CritSecA*>(ProcessingCritSection);
    if (TryEnterCriticalSection(lock)) {
        BSAudioManager::GetRandomGenerator().ProcessAudioQueue();
        reinterpret_cast<AudioHelperB*>(&BSAudioManager::GetRandomGenerator())->BSAudioManager_ProcessSoundUpdates();
        LeaveCriticalSection(lock);
    }
}

'''

QUEUE = '''// @fnv 0x00addc70
void BSAudioManager::ProcessAudioQueue()
{
    auto& list = Messages[iMessageProcessingListIndex];
    while (!list.Empty() && list.m_pkHead && list.m_pkTail) {
        auto* msg = list.PopFront();
        if (ProcessMessage_00adf080(msg))
            return;
        GarbageMessages.Push(msg);
    }
    if (!list.Empty() && (!list.m_pkHead || !list.m_pkTail))
        list.ClearNodes();

    auto* lock = reinterpret_cast<CritSecA*>(MessageCritSection);
    EnterCriticalSection(lock);
    iMessageListIndex = (iMessageListIndex + 1) % 2;
    iMessageProcessingListIndex = (iMessageListIndex + 1) % 2;
    while (auto* msg = GarbageMessages.Pop())
        BSAudioManager_FreeMessage(msg);
    LeaveCriticalSection(lock);
}

'''

RECYCLE = '''// @fnv 0x00adad80
void BSAudioManager::BSAudioManager_FreeMessage(SoundMessageRecord* msg)
{
    if (auto* old = msg->GetObject()) {
        // Hold a temporary reference across clearing the message and notifying garbage collection.
        old->NiRefObject::AcquireReference();
        old->NiRefObject::DecRef();
        msg->sceneObject = nullptr;
        NiObjectGarbage_Add(old);
        old->NiRefObject::DecRef();
    }
    msg->type = msg->id = msg->argument1 = msg->argument2 = 0;
    msg->vector[0] = NiPoint3::ZERO.x;
    msg->vector[1] = NiPoint3::ZERO.y;
    msg->vector[2] = NiPoint3::ZERO.z;
    FreeMessages.Push(msg);
}

'''


def audio_state(text, path):
    if path == 'src/bsaudio/bsaudiodefines.h':
        # Let the native manager import the actual data/ctor/dtor without
        # the unrelated matcher-only list helpers or NiPointer definitions.
        text = edit(text, '#include "bsaudiodefines_decls.h"',
                    '#if !defined(FNV_AUDIO_STATE_ONLY)\n#include "bsaudiodefines_decls.h"\n#endif')
        text = block(text, 'FNV_STATIC_ASSERT(sizeof(NiPoint3)', '#pragma pack(push, 4)',
                     'static_assert(sizeof(NiPoint3) == 12 && offsetof(NiPoint3, x) == 0 &&\n'
                     '              offsetof(NiPoint3, y) == 4 && offsetof(NiPoint3, z) == 8);\n'
                     '#define FNV_AUDIO_LAYOUT_CHECK(condition) static_assert(condition, #condition)\n')
        # Same null-terminated copies as 00AE88C0. Both destinations are
        # already set by the embedded definition's constructor.
        text = edit(text, 'strcpy(pDstName, pSrcName);', 'memcpy(pDstName, pSrcName, strlen(pSrcName) + 1);')
        text = edit(text, 'strcpy(pSrcFile, pDstFile);', 'memcpy(pSrcFile, pDstFile, strlen(pDstFile) + 1);')
        text = edit(text, '#undef FNV_AUDIO_LAYOUT_CHECK', '#undef FNV_AUDIO_LAYOUT_CHECK\n#ifndef FNV_AUDIO_STATE_ONLY')
        text = text.rstrip() + '\n#endif\n'
        return edit(text, '// @fnv 0x00ae8a40', '''// @fnv 0x00ae89f0
    // The PC default constructor leaves +08 alone.
    BSSoundInfo() : m_uiSoundID(0), m_fSoundVolume(0.0f), m_uiValueAt0C(0),
                    m_uiPlaybackFlags(0), m_bValueAt14(false) {}

// @fnv 0x00ae8a40''')
    if path == 'src/bsaudio/audio_manager_map.h':
        return edit(text, 'struct AudioSoundInfo;', 'class BSSoundInfo;\nusing AudioSoundInfo = BSSoundInfo;')
    if path == 'src/bsaudio/audio_sound_map.h':
        return block(text, '// Common prefix', 'static_assert(sizeof(void*)', '''#define FNV_AUDIO_STATE_ONLY
#include "bsaudiodefines.h"
#undef FNV_AUDIO_STATE_ONLY

static_assert(sizeof(BSSoundInfo) == 0x254 && offsetof(BSSoundInfo, m_fFadeDuration) == 8,
              "PC audio state fields");
static_assert(offsetof(BSAudioManager, bPrecacheCompleted) == 0x134 &&
              offsetof(BSAudioManager, ProcessingCritSection) == 0xf4, "PC update fields");

''')
    if path == BASE:
        text = block(text, 'struct BSAudioDefinition\n', '// @fnv 0x00ad9da0', '')
        text = block(text, 'extern char $SG6265[];', '// @fnv 0x00ada1d0', '')
        text = edit(text, 'void FUN_00ada1d0_shell::BSAudioManager_Update(', 'void BSAudioManager::Update(')
        text = edit(text, 'm_bUISoundsEnabled', 'bPrecacheCompleted', 2)
        text = edit(text, '$SG6265, 0', 'const_cast<char*>("UIMenuMode"), 0')
        text = edit(text, 'reinterpret_cast<FUN_00ada330_shell*>(this)->BSAudioManager_SynchVoiceStates();',
                    'BSAudioManager_SynchVoiceStates();')
        text = edit(text, 'reinterpret_cast<FUN_00addc00_shell&>(BSAudioManager::GetRandomGenerator())',
                    'BSAudioManager::GetRandomGenerator()')
        text = edit(text, 'info->soundID', 'info->m_uiSoundID')
        text = edit(text, 'info->volume', 'info->m_fFadeDuration')
        text = block(text, 'namespace fnv_00addc70 {', 'struct Handle_ae5680\n', QUEUE)
        text = block(text, 'extern "C" __declspec(dllimport) int __stdcall fnv_Import_TryEnterCriticalSection',
                     'extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA', PROCESS)
        text = edit(text, 'reinterpret_cast<AudioManagerUpdate*>(&BSAudioManager::GetRandomGenerator())->',
                    'BSAudioManager::GetRandomGenerator().')
    if path == MANAGER:
        text = block(text, 'struct BSAudioDefinition\n', 'struct FUN_00ae6d30_shell\n', '')
        text = block(text, 'extern char $SG6265[];', 'struct CritSecA\n', '')
        text = edit(text, 'info->duration', 'info->m_uiPlaybackFlags')
        text = edit(text, 'info->playing', 'info->m_bValueAt14')
        text = edit(text, 'info->soundType', 'info->m_uiValueAt0C')
        text = block(text, 'struct BSSoundInfo70\n', 'struct BSSoundMsg70\n', 'using BSSoundInfo70 = BSSoundInfo;\n')
        text = block(text, 'namespace fnv_00ada330 {', 'namespace fnv_00adad80 {', SYNC)
        text = block(text, 'namespace fnv_00adad80 {', 'namespace fnv_00adafa0 {', RECYCLE)
        text = block(text, 'struct SoundInfoWrap\n', 'struct TempInfo\n', 'using SoundInfoWrap = BSSoundInfo;\n')
        text = edit(text, 'info->head.', 'info->', 6)
        text = edit(text, '*(float*)&info->_08', 'info->m_fFadeDuration')
        text = block(text, 'struct BSSoundInfoC\n', 'struct AllocatorAda\n', 'using BSSoundInfoC = BSSoundInfo;\n')
        text = edit(text, 'reinterpret_cast<FUN_00ada330_shell*>(this)->',
                    'reinterpret_cast<BSAudioManager*>(this)->')
    return text
