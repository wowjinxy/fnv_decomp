"""Win32 audio precache: keep name, ID and resolved filename entry points distinct."""

from x86_audio_manager import BASE, MANAGER
from x86_doors import block, edit


CACHE = '''static_assert(offsetof(BSAudioManager, CachedSoundList) == 0x94);
static_assert(offsetof(BSAudioManager, CacheCritSection) == 0xdc);
static_assert(offsetof(BSGameSound, iSoundHash) == 0x144 && offsetof(BSGameSound, iDirectoryHash) == 0x148);

// @fnv 0x00add480
bool BSAudioManager::BSAudioManager_IsInCache(unsigned hash, bool fuzzy)
{
    if (!hash)
        return false;
    auto* lock = reinterpret_cast<CritSecA*>(CacheCritSection);
    EnterCriticalSection(lock);
    bool found = false;
    for (auto* node = CachedSoundList.m_pkHead; node; node = node->m_pkNext) {
        auto* sound = node->m_element;
        if (sound && (hash == sound->iSoundHash || (fuzzy && hash == sound->iDirectoryHash))) {
            found = true;
            break;
        }
    }
    LeaveCriticalSection(lock);
    return found;
}

'''

BY_ID = '''// @fnv 0x00add630
void BSAudioManager::Precache_00add630(unsigned id, unsigned flags)
{
    using Resolve = bool (__cdecl*)(unsigned, char*, unsigned*, void**);
    auto resolve = reinterpret_cast<Resolve>(DAT_011f6d98->pfnIDCallback);
    unsigned adjusted = flags;
    void* context = nullptr;
    char path[260];
    if (DAT_011f6d98->bAudioEnabled && resolve && resolve(id, path, &adjusted, &context))
        BSAudioManager_Precache_00add6f0(path, flags | adjusted, context);
}

'''

BY_NAME = '''class TESSound;
static_assert(offsetof(BSAudio, pfnIDCallback) == 0x20);
static_assert(offsetof(BSAudio, pfnNameCallback) == 0x24);
static_assert(offsetof(BSAudio, pfnSettingsCallback) == 0x2c);
static_assert(offsetof(BSGameSound, iLoopStart) == 0x174 && offsetof(BSGameSound, iLoopEnd) == 0x178);

// @fnv 0x00add570
void BSAudioManager::BSAudioManager_Precache(char* name, unsigned flags)
{
    using Resolve = bool (__cdecl*)(const char*, char*, unsigned*, void**);
    auto resolve = reinterpret_cast<Resolve>(DAT_011f6d98->pfnNameCallback);
    unsigned adjusted = flags;
    void* context = nullptr;
    char path[260];
    // Unlike the ID overload, this call uses the original flags.
    if (DAT_011f6d98->bAudioEnabled && resolve && resolve(name, path, &adjusted, &context))
        BSAudioManager_Precache_00add6f0(path, flags, context);
}

// @fnv 0x00add6f0
void BSAudioManager::BSAudioManager_Precache_00add6f0(const char* filename, unsigned flags, void* context)
{
    if (!filename || !DAT_011f6d98->bAudioEnabled)
        return;
    const auto id = GetNextID();
    BSSoundHandle handle(id);
    char normalized[260];
    strcpy_s(normalized, sizeof(normalized), filename);
    DAT_011f6d98->vfn_18(normalized);
    if (BSAudioManager_IsInCache(BSGameSound::ComputeSoundNameHash(normalized), true))
        return;

    auto* sound = DAT_011f6d98->Create(filename);
    sound->iSoundID = id;
    sound->iSoundTypeFlags = flags;
    sound->LoadFromFilename(false);
    using Apply = unsigned (__cdecl*)(BSSoundHandle*, void*, unsigned*);
    unsigned modifier = 0;
    if (auto apply = reinterpret_cast<Apply>(DAT_011f6d98->pfnSettingsCallback))
        apply(&handle, context, &modifier);
    using Points = bool (__cdecl*)(TESSound*, int*, int*);
    auto points = reinterpret_cast<Points>(DAT_011f6d98->GetPfnB());
    int first = 0, last = 0;
    if (points && points(static_cast<TESSound*>(context), &first, &last)) {
        sound->iLoopStart = first;
        sound->iLoopEnd = last;
    }
    sound->iModifierFlags = modifier;
    BSAudioManager_Precache_00add960(sound);
}

'''


def audio_precache(text, path):
    if path == 'include/BSAudioManager.h':
        text = edit(text, '    void BSAudioManager_Precache_00add6f0(unsigned int, unsigned int, unsigned int);\n', '')
        text = edit(text, '    void BSAudioManager_Precache_00add6f0(const char*, int, int);\n', '')
        return edit(text, 'BSAudioManager_Precache_00add6f0(const char*, unsigned int, unsigned int);',
                    'BSAudioManager_Precache_00add6f0(const char*, unsigned int, void*);')
    if path == 'src/bsaudio/bsaudio.cpp':
        # Keep the original Win32 word-sized wrapper at the external boundary.
        return edit(text, '.BSAudioManager_Precache_00add6f0(apFilenameToCache, aiFlags, apSettingsContext);',
                    '.BSAudioManager_Precache_00add6f0(\n'
                    '        reinterpret_cast<const char*>(apFilenameToCache), aiFlags, reinterpret_cast<void*>(apSettingsContext));')
    if path == BASE:
        text = edit(text, 'struct BSGameSound;', '#include "../../include/BSGameSound.h"')
        text = block(text, 'struct ObjEntry\n', 'extern "C" void __cdecl Warning_005b5e40', CACHE)
        return block(text, 'typedef bool(__cdecl* ADD630ResolveFunc)', 'struct Sub\n', BY_ID)
    if path == MANAGER:
        text = block(text, 'typedef bool(__cdecl* AudioFileResolverD570)', 'extern float DAT_010a3484;', BY_NAME)
        text = edit(text, '    bool BSAudioManager_IsInCache(int aiSoundHash, bool abFuzzy);\n', '')
        return edit(text, '!BSAudioManager_IsInCache(apToCache->GetID(), false)',
                    '!reinterpret_cast<BSAudioManager*>(this)->BSAudioManager_IsInCache(apToCache->GetID(), false)')
    return text
