"""Win32 sound resolution: real lookup/flag paths with an isolated form table."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_sound_lookup import AUDIO, SOUND
from x86_sound_settings import MASK


def run():
    sounds = source(SOUND)
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    masks = source(MASK)
    header = source('include/TESSound.h')
    parameters = header[header.index('    struct SoundPlaybackParameters'):header.index('    TESSound();')]
    check('sound_lookup', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include "TESSound__SOUND_DATA.h"
#include "fnv_win32_audio_lookup.h"
struct EditorMap;
class TESForm {
public:
    int type = 0;
    virtual ~TESForm() {}
    int GetFormType() { return type; }
    static TESForm* GetFormByID(unsigned int);
    static TESForm* LookupFormByEditorID(const char*);
    static EditorMap* ms_pEditorIDMap;
};
class TESSoundFile {
public:
    virtual ~TESSoundFile() {}
    struct { const char* pString; } cSoundFile{};
    const char* GetSoundFile() const;
};
class TESSound : public TESForm, public TESSoundFile {
public:
''', parameters, r'''
    TESSound__SOUND_DATA data{};
    SoundPlaybackParameters CopyBig();
    static unsigned GetPlaybackFlags(unsigned);
    const char* TESSound_GetFilename();
} sound;
TESForm other;
TESForm* TESForm::GetFormByID(unsigned id) {
    if (id==1) return &sound;
    return id==2 ? &other : nullptr;
}
struct EditorMap {
    int queries = 0;
    bool GetAt(const char* name, TESForm*& result) {
        ++queries;
        result = !strcmp(name, "other") ? &other : &sound;
        return !strcmp(name, "other") || !strcmp(name, "sound");
    }
} registry;
EditorMap* TESForm::ms_pEditorIDMap;
struct TESDataHandler {
    unsigned iNumCompile;
    bool bSaveLoad;
    unsigned GetCompiledFileCount();
    bool GetSaveLoad();
    TESSound* GetSound(const char*);
    TESSound* GetSoundByEditorID(unsigned);
} handler, *g_dataHandler = &handler;
struct TaskQueueInterface {
    static void CopyStringToBuffer(char* dest, unsigned n, const char* src) {
        assert(n == 260 && !strcpy_s(dest, n, src));
    }
};
int warnings;
void Warning(const char*, const char*) { ++warnings; }
''',
        method(masks, 'int __cdecl GetFlagMask('),
        method(masks, 'unsigned int TESSound::GetPlaybackFlags('),
        method(sounds, 'TESSound::SoundPlaybackParameters TESSound::CopyBig('),
        method(sounds, 'const char* TESSoundFile::GetSoundFile() const'),
        method(sounds, 'const char* TESSound::TESSound_GetFilename('),
        method(source('src/fallout_shared/tesform.cpp'), 'TESForm* TESForm::LookupFormByEditorID('),
        method(handler, 'TESSound* TESDataHandler::GetSound('),
        method(handler, 'TESSound* TESDataHandler::GetSoundByEditorID('),
        method(handler, 'unsigned int TESDataHandler::GetCompiledFileCount('),
        method(source('src/fallout_shared/tes.cpp'), 'bool TESDataHandler::GetSaveLoad('),
        method(sounds, 'bool GetSoundPathAndFlags('),
        method(source(AUDIO), 'bool FalloutAudio::ResolveSoundName('),
        r'''
int main() {
    auto byName = FalloutAudio::ResolveSoundName;
    sound.type = 13;
    assert(!TESForm::LookupFormByEditorID("sound"));
    TESForm::ms_pEditorIDMap = &registry;
    assert(!TESForm::LookupFormByEditorID(nullptr) && !TESForm::LookupFormByEditorID(""));
    assert(!registry.queries && !TESForm::LookupFormByEditorID("missing"));
    assert(registry.queries == 1 && TESForm::LookupFormByEditorID("other") == &other);
    unsigned flags=0;
    void* context=nullptr;
    TESSound* output=nullptr;
    char path[260] = "unchanged";
    assert(!byName(nullptr,path,&flags,&context));
    assert(!byName("other",path,&flags,&context) && !warnings);
    handler.iNumCompile = 256;
    handler.bSaveLoad = true;
    assert(!byName("missing",path,&flags,&context) && !warnings);
    handler.bSaveLoad = false;
    assert(!byName("missing",path,&flags,&context) && warnings==1);
    assert(!GetSoundPathAndFlags(2,path,&flags,&output));
    assert(!GetSoundPathAndFlags(0,path,&flags,&output));
    assert(!GetSoundPathAndFlags(1,nullptr,&flags,&output));
    assert(!context && !output && !flags && !strcmp(path,"unchanged"));
    assert(byName("sound",path,&flags,&context));
    assert(!*path && context==&sound && flags==2);
    static const char filename[] = "sound\\test.wav";
    sound.cSoundFile.pString=filename;
    assert(sound.TESSound_GetFilename()==filename);
    sound.data.soundFlags=0x841;
    assert(GetSoundPathAndFlags(1,path,&flags,&output));
    assert(!strcmp(path,filename) && flags==0x08000041 && output==&sound);
    flags=1;
    sound.data.soundFlags=0x200;
    assert(byName("sound",path,&flags,&context) && flags==0x02000001);
    assert(!strcmp(path,filename) && context==&sound && warnings==1);
}
''']), headers=['include/TESSound__SOUND_DATA.h'])


if __name__ == '__main__':
    run()
