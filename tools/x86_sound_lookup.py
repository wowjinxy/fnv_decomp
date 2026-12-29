"""Win32 audio resolver registration and the typed sound filename component."""
from x86_doors import block, edit
from x86_sound_settings import MAIN, SOUND


AUDIO = 'src/fallout/audio/falloutaudio.cpp'
LOOKUP = '#include "fnv_win32_audio_lookup.h"'


def sound_lookup(s, path):
    if path == 'src/fallout/audio/falloutaudio_decls.h':
        return block(s, 'class FalloutAudio // src: XBOX_RETAIL_PDB 0x0082d280',
                     'namespace std {', LOOKUP + '\n')
    if path == MAIN:
        s = edit(s, 'struct SoundPlaybackManager;', LOOKUP)
        s = edit(s, 'void __cdecl GetSoundPathAndFlags();\n', '')
        s = edit(s, '''struct SoundPlaybackManager
{
    static bool __cdecl ResolveSoundName(char const*, char*, unsigned int*, void**);
};''', '''static_assert(offsetof(BSAudio, pfnIDCallback) == 0x20);
static_assert(offsetof(BSAudio, pfnNameCallback) == 0x24);''')
        return edit(s, '&SoundPlaybackManager::ResolveSoundName', '&FalloutAudio::ResolveSoundName')
    if path == AUDIO:
        # 0082D2EB / 0082D2FD: the missing-sound warning tests +61A then +218.
        s = edit(s, 'g_dataHandler->FUN_004516b0()', 'g_dataHandler->GetSaveLoad()')
        return edit(s, 'g_dataHandler->GetFirstSceneObject()', 'g_dataHandler->GetCompiledFileCount()')
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        # 004616CD and the VATS camera script at 005CB5D3 both call 00483A00.
        s = edit(s, 'TESFormInitFlag::LookupFormByEditorID(soundID)',
                 'TESForm::LookupFormByEditorID(soundID)')
        # 004615E7: the integer lookup calls 004839C0 before the RTTI cast.
        return edit(s, 'dynamic_cast<TESSound*>(GetFormByID(aiSearchID))',
                    'dynamic_cast<TESSound*>(TESForm::GetFormByID(aiSearchID))')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        s = edit(s, '''struct TESFormInitFlag {
    static TESForm* LookupFormByEditorID(const char*);
};
''', '')
        return edit(s, 'TESFormInitFlag::LookupFormByEditorID(cameraPathFormName)',
                    'TESForm::LookupFormByEditorID(cameraPathFormName)')
    if path != SOUND:
        return s
    s = edit(s, '''struct DataHandler
{
    TESSound* LookupSound(unsigned int aiSearchID);
};
extern DataHandler* g_dataHandler;

int CopySoundPath(char* dest, unsigned int size, const char* src);''', LOOKUP + '''
#include "../../include/TESDataHandler.h"
extern TESDataHandler* g_dataHandler;

// 00511840 adjusts to the sound-file base before 00408DA0 reads its string.
static_assert(offsetof(TESSound, cSoundFile) == 0x34);
static_assert(offsetof(TESSoundFile, cSoundFile) == 4);
const char* TESSoundFile::GetSoundFile() const
{
    return cSoundFile.pString ? cSoundFile.pString : "";
}

const char* TESSound::TESSound_GetFilename()
{
    return static_cast<const TESSoundFile*>(this)->GetSoundFile();
}''')
    s = edit(s, 'g_dataHandler->LookupSound(formID)', 'g_dataHandler->GetSoundByEditorID(formID)')
    return edit(s, 'CopySoundPath(path, 0x104,', 'TaskQueueInterface::CopyStringToBuffer(path, 0x104,')
