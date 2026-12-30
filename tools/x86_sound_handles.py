"""Win32 sound handle creation: form, editor name and direct filename paths."""
from x86_audio_manager import BASE, MANAGER
from x86_doors import block, edit

AUDIO = 'src/bsaudio/bsaudio.cpp'
HEADER = 'include/BSAudioManager.h'

FORWARD = '''// @fnv 0x00ad73b0
BSSoundHandle BSAudio::GetSoundHandleByFormID_00ad73b0(unsigned id, unsigned flags)
{
    AutoMemContext guard(11);
    return BSAudioManager::GetRandomGenerator().GetSoundHandleByNumericID(id, flags);
}

// @fnv 0x00ad7480
BSSoundHandle BSAudio::GetSoundHandleByFilePath(const char* filename, unsigned flags, void* context)
{
    AutoMemContext guard(11);
    return BSAudioManager::GetRandomGenerator().FindSoundHandleByPath(filename, flags, context);
}

// @fnv 0x00ad7550
BSSoundHandle BSAudio::GetSoundHandleByEditorID(const char* name, unsigned flags)
{
    AutoMemContext guard(11);
    return BSAudioManager::GetRandomGenerator().GetSoundHandleByName(name, flags);
}

namespace fnv_00ad7620 {
'''

BY_NAME = '''// @fnv 0x00ae5680
BSSoundHandle BSAudioManager::GetSoundHandleByName(const char* name, unsigned flags)
{
    if (!DAT_011f6d98->bAudioEnabled)
        return BSSoundHandle(~0u);
    using Resolve = bool (__cdecl*)(const char*, char*, unsigned*, void**);
    auto resolve = reinterpret_cast<Resolve>(DAT_011f6d98->pfnNameCallback);
    char path[260];
    unsigned fileFlags = 0;
    void* context = nullptr;
    if (!resolve || !resolve(name, path, &fileFlags, &context))
        return BSSoundHandle(~0u);
    if (fileFlags & 0x08000000)
        flags |= 0x08000001;
    if (fileFlags & 0x02000000)
        flags = (flags | 0x02000000) & ~0x10u;
    else if (fileFlags & 0x04000000)
        flags = (flags | 0x04000000) & ~0x10u;
    if (!*path)
        return BSSoundHandle(~0u);
    return FindSoundHandleByPath(path, flags, context);
}

'''

BY_ID = '''// @fnv 0x00ae5870
BSSoundHandle BSAudioManager::GetSoundHandleByNumericID(unsigned id, unsigned flags)
{
    if (!DAT_011f6d98->bAudioEnabled)
        return BSSoundHandle(~0u);
    using Resolve = bool (__cdecl*)(unsigned, char*, unsigned*, void**);
    auto resolve = reinterpret_cast<Resolve>(DAT_011f6d98->pfnIDCallback);
    char path[260];
    unsigned fileFlags = 0;
    void* context = nullptr;
    if (!resolve || !resolve(id, path, &fileFlags, &context))
        return BSSoundHandle(~0u);
    if ((fileFlags & 1) && (flags & 2))
        flags = (flags & ~2u) | 1;
    if (fileFlags & 0x08000000)
        flags = (flags & ~2u) | 0x08000001;
    if (fileFlags & 0x02000000)
        flags = (flags | 0x02000000) & ~0x10u;
    else if (fileFlags & 0x04000000)
        flags = (flags | 0x04000000) & ~0x10u;
    // Unlike the name path, even an empty resolved path reaches the ID increment.
    return FindSoundHandleByPath(path, flags, context);
}

'''

BY_FILE = '''#include "../../include/BSAudioListener.h"
static_assert(offsetof(BSAudio, bAudioEnabled) == 4 && offsetof(BSAudio, pListener) == 0x10);
static_assert(offsetof(BSAudioManager, SoundStateMap) == 0x64);
static_assert(offsetof(BSAudioManager, StateCritSection) == 0xc4);
static_assert(offsetof(BSGameSound, iSoundID) == 4 && offsetof(BSGameSound, iSoundTypeFlags) == 8);
static_assert(offsetof(BSGameSound, iModifierFlags) == 0xc);
static_assert(offsetof(BSGameSound, iCleanupDelayInMS) == 0x160);
static_assert(sizeof(BSSoundHandle) == 12);

// @fnv 0x00ae5a50
BSSoundHandle BSAudioManager::FindSoundHandleByPath(const char* filename, unsigned flags, void* context)
{
    if (!DAT_011f6d98->bAudioEnabled)
        return BSSoundHandle(~0u);
    const auto id = GetNextID();
    if (!*filename) {
        ::Warning("Trying to create a sound with no filename\\n");
        return BSSoundHandle(~0u);
    }
    if (!(flags & 3)) {
        ::Warning("Audio: Attempting to init %s without defining it as a 2D or 3D sound.", filename);
        flags |= 1;
    }
    auto* sound = DAT_011f6d98->Create(filename);
    sound->iSoundTypeFlags = flags;
    sound->iSoundID = id;
    sound->iCleanupDelayInMS = static_cast<unsigned>(g_011f6e68.uValue.f * 1000.0);
    if (DAT_011f6d98->pListener)
        sound->SetListenerID(DAT_011f6d98->pListener->GetListenerID());

    BSSoundHandle handle(id);
    auto* lock = reinterpret_cast<CritSecA*>(StateCritSection);
    EnterCriticalSection(lock);
    SoundStateMap.SetAt(id, new BSSoundInfo(id));
    LeaveCriticalSection(lock);

    using Apply = unsigned (__cdecl*)(BSSoundHandle*, void*, unsigned*);
    auto apply = reinterpret_cast<Apply>(DAT_011f6d98->pfnSettingsCallback);
    unsigned modifier = 0;
    unsigned adjustment = 0;
    if (context && apply)
        adjustment = apply(&handle, context, &modifier);
    sound->iModifierFlags = modifier;
    if (adjustment) {
        if (adjustment & 0x08000000)
            flags = (flags & ~2u) | 0x08000001;
        if (adjustment & 0x06000010)
            flags = (flags & ~0x06000010u) | (adjustment & 0x06000010);
        sound->iSoundTypeFlags = flags;
    }

    BSAudioManager_ComposeMessage(0x25, sound->iSoundID, 0, reinterpret_cast<unsigned>(sound),
                                  NiPointer<NiAVObject>(), NiPoint3::ZERO);
    if (context && apply)
        apply(&handle, context, nullptr);
    using Points = bool (__cdecl*)(TESSound*, int*, int*);
    auto points = reinterpret_cast<Points>(DAT_011f6d98->GetPfnB());
    int first = 0, last = 0;
    if (points && points(static_cast<TESSound*>(context), &first, &last)) {
        sound->iLoopStart = first;
        sound->iLoopEnd = last;
    }
    return handle;
}

'''


def sound_handles(s, path):
    if path in ('include/original_global_object_initializers.h', 'src/generated/global_object_initializers.cpp'):
        # Retain the CRT sites and order: F9DDF0, F9DE10, F9E480, F9E4A0
        # construct separate 12-byte handles via 0041A250, not four-byte shells.
        for addr in ('011dd0a0', '011dd0d8', '011dd5bc', '011dd638'):
            s = edit(s, f'GlobalObject_0041a250 g_{addr};', f'BSSoundHandle DAT_{addr};')
        return '#include "BSSoundHandle.h"\n' + s if path.startswith('include/') else s
    if path == 'src/fallout/audio/falloutradio.cpp':
        # PipboyUpdate sees the same voice and static handles as the other
        # radio functions, including the separate declaration variant.
        return edit(s, 'extern BSSoundHandle DAT_011dd638, DAT_011dd5bc;', '')
    if path == 'src/bsaudio/bssoundhandle.cpp':
        return s + '''
static_assert(sizeof(BSSoundHandle) == 12 && offsetof(BSSoundHandle, bAssumeSuccess) == 4);
static_assert(sizeof(BSSoundHandle::bAssumeSuccess) == 1);
// @fnv 0x004f15a0
void BSSoundHandle::SetAssumeSuccess(bool assume)
{
    bAssumeSuccess = assume;
}
'''
    if path == HEADER:
        return edit(s, '    BSSoundHandle FindSoundHandleByPath(',
                    '    BSSoundHandle GetSoundHandleByName(const char*, unsigned);\n'
                    '    BSSoundHandle GetSoundHandleByNumericID(unsigned, unsigned);\n'
                    '    BSSoundHandle FindSoundHandleByPath(')
    if path == 'src/bsaudio/bsaudiodefines.h':
        return edit(s, '// @fnv 0x00ae8a40', '''    // Inline playback construction at 00AE5CB6 leaves +04 and +08 alone.
    explicit BSSoundInfo(unsigned id)
        : m_uiSoundID(id), m_uiValueAt0C(0), m_uiPlaybackFlags(0), m_bValueAt14(false) {}

// @fnv 0x00ae8a40''')
    if path == AUDIO:
        s = block(s, '// BSAudioManager.h lacks BSSoundHandle FUN_00ae5870(unsigned int, unsigned int).\n'
                  'struct FUN_00ae5870_t\n{\n'
                  '    BSSoundHandle BSAudioManager_GetSoundHandleByNumericID(unsigned int, unsigned int);\n'
                  '};\nextern __declspec(thread) int BSAudioThreadContext;',
                  '// BSAudio.h lacks this four-argument positioned-handle factory.', FORWARD)
        return edit(s, '''    MemContextScope tempMemContext(11);
    BSSoundHandle hndl =
        reinterpret_cast<FUN_00ae5870_t*>(&BSAudioManager::GetRandomGenerator())->BSAudioManager_GetSoundHandleByNumericID(aiFormID, aiTypeFlags);''',
                    '''    AutoMemContext tempMemContext(11);
    BSSoundHandle hndl = BSAudioManager::GetRandomGenerator().GetSoundHandleByNumericID(aiFormID, aiTypeFlags);''')
    if path not in (BASE, MANAGER):
        return s
    s = edit(s, 'extern "C" void __cdecl Warning_005b5e40(const char* msg, int value);',
             '#include "FnvWarning.h"')
    if path == BASE:
        s = edit(s, 'Warning_005b5e40("AUDIO: Attempted', '::Warning("AUDIO: Attempted')
        return block(s, 'struct Handle_ae5680\n', 'struct FUN_00ae8650_cls\n', BY_NAME)
    s = edit(s, 'extern char DAT_010a3488[];', '')
    s = edit(s, '::Warning_005b5e40(DAT_010a3488, (int)pkSound->pFilename);',
             '::Warning("Sound %s is trying to load no filename\\n", pkSound->pFilename);')
    s = block(s, 'struct IdentifierState\n',
              'extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);', BY_ID)
    return block(s, 'namespace fnv_00ae5a50 {', 'namespace fnv_00ae9150 {', BY_FILE)
