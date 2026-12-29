"""Win32 manager storage and lifetime (00AD9060, 00AD90E0, 00AD93F0)."""

from x86_audio_fade import MANAGER
from x86_doors import block, edit

BASE = 'src/bsaudio/bsaudiomanager.cpp'

CTOR = '''static_assert(sizeof(BSAudioManager) == 0x188);
static_assert(offsetof(BSAudioManager, SoundList) == 0x54);
static_assert(offsetof(BSAudioManager, MovingRefrList) == 0x84);
static_assert(offsetof(BSAudioManager, CachedSoundList) == 0x94);
static_assert(offsetof(BSAudioManager, CacheLoadTaskCritSection) == 0x10c);
static_assert(offsetof(BSAudioManager, CacheLoadTaskList) == 0x124);
static_assert(offsetof(BSAudioManager, iDelayTimerDelta) == 0x130);
static_assert(offsetof(BSAudioManager, iNextID) == 0x180);
static_assert(sizeof(AudioRefMap) == 16 && sizeof(AudioSoundMap) == 16);

// @fnv 0x00ad90e0
BSAudioManager::BSAudioManager()
{
    InitializeCriticalSection(reinterpret_cast<CritSecA*>(MessageCritSection));
    InitializeCriticalSection(reinterpret_cast<CritSecA*>(StateCritSection));
    InitializeCriticalSection(reinterpret_cast<CritSecA*>(CacheCritSection));
    InitializeCriticalSection(reinterpret_cast<CritSecA*>(ProcessingCritSection));
    InitializeCriticalSection(reinterpret_cast<CritSecA*>(CacheLoadTaskCritSection));
    dwAudioThreadID = 0;
    fMasterVolume = fFootVolume = fVoiceVolume = 0.0f;
    fEffectsVolume = fMusicVolume = fRadioVolume = 0.0f;
    fMasterSecondaryVolume = fFootSecondaryVolume = fVoiceSecondaryVolume = 0.0f;
    fEffectsSecondaryVolume = fMusicSecondaryVolume = fRadioSecondaryVolume = 0.0f;
    bPrecacheCompleted = false;
    iWeatherFlags = 0;
    iNextID = 1;
    iMessageListIndex = 0;
    iMessageProcessingListIndex = 1;
    iCurrentCachSize = 0;
    pUpdateThread = nullptr;
    iMuteMask = 0;
    bListenerMoved = false;
    fCurrentGamehour = 0.0f;
    iDelayTimerDelta = GetTickCount();
    bDialogueFade = bListenerUnderwater = false;
}

'''

DTOR = '''extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

// @fnv 0x00ad93f0
BSAudioManager::~BSAudioManager()
{
    // The +124 list must be empty before the locks disappear. The
    // remaining lists, maps and stacks unwind in reverse member order.
    // Shutdown, not this destructor, owns the pause entries and thread.
    CacheLoadTaskList.ClearNodes();
    DeleteCriticalSection(reinterpret_cast<CritSecA*>(CacheLoadTaskCritSection));
    DeleteCriticalSection(reinterpret_cast<CritSecA*>(ProcessingCritSection));
    DeleteCriticalSection(reinterpret_cast<CritSecA*>(CacheCritSection));
    DeleteCriticalSection(reinterpret_cast<CritSecA*>(StateCritSection));
    DeleteCriticalSection(reinterpret_cast<CritSecA*>(MessageCritSection));
}

'''

GETTER = '''// @fnv 0x00ad9060
// The reconstructed GetRandomGenerator spelling is BSAudioManager::QInstance.
// Function-local storage models 011F6EF0 and registers its destructor once.
BSAudioManager& BSAudioManager::GetRandomGenerator()
{
    static BSAudioManager instance;
    return instance;
}

'''


def audio_manager(text, path):
    if path == 'include/BSAudioManager.h':
        text = edit(text, '#include "../src/bscore/bs_uint_pointer_map.h"',
                    '#include "../src/bsaudio/audio_manager_map.h"')
        text = edit(text, 'class BSAudioManagerThread;', 'class BSAudioManagerThread;\nclass AudioLoadTask;')
        text = edit(text, 'unsigned char SoundList[16];', 'AudioSoundMap SoundList;')
        text = edit(text, 'BSUIntPointerMap SoundStateMap;', 'AudioStateMap SoundStateMap;')
        text = edit(text, 'BSUIntPointerMap StateUpdateMap;', 'AudioStateMap StateUpdateMap;')
        text = edit(text, 'unsigned char MovingRefrList[16];', 'AudioRefMap MovingRefrList;')
        text = edit(text, 'unsigned char CachedSoundList[12];', 'BSPooledPointerList<BSGameSound> CachedSoundList;')
        return edit(text, 'unsigned char CacheLoadTaskList[12];', 'BSPooledPointerList<AudioLoadTask> CacheLoadTaskList;')
    if path == BASE:
        text = block(text, 'extern int DAT_011f6ef0;', 'extern "C" __declspec(dllimport) int __stdcall fnv_Import_TryEnterCriticalSection', GETTER)
        text = edit(text, 'BSAudioManager_QInstance_00ad9060()', '&BSAudioManager::GetRandomGenerator()', 3)
        text = edit(text, '((FUN_00ad93f0_shell*)this)->FUN_00ad93f0();',
                    'reinterpret_cast<BSAudioManager*>(this)->BSAudioManager::~BSAudioManager();')
        return edit(text, 'reinterpret_cast<LinkedSoundQueue*>(CachedSoundList)',
                    'reinterpret_cast<LinkedSoundQueue*>(&CachedSoundList)', 8)
    if path == MANAGER:
        text = edit(text, 'extern void* __cdecl NiMalloc(unsigned int);\n', '')
        text = block(text, 'struct SoundMapBase\n', 'extern "C" void* __cdecl FUN_00ec61c0', CTOR)
        text = block(text, 'extern int DAT_010a3368, DAT_010a3308, DAT_010a33b0;',
                     '// 0x00ad9870 -- BSAudioManager::Update', DTOR)
        text = block(text, 'template <class TVAL> struct AudioMapItem_adf080',
                     'extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore',
                     'using AudioSoundItem_adf080 = AudioSoundMap::Entry;\n'
                     'using AudioRefItem_adf080 = AudioRefMap::Entry;\n\n')
        text = edit(text, '(*reinterpret_cast<AudioSoundMap_adf080*>(SoundList))', 'SoundList', 55)
        text = edit(text, '(*reinterpret_cast<AudioRefMap_adf080*>(MovingRefrList))', 'MovingRefrList', 8)
        return text + '\n#include "fnv_win32_audio_map.inl"\n'
    return text
