"""Check the actual filename callback and wildcard file finder with recorded allocations."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_random_sound import FINDER, MASK


def run():
    s = source(MASK)
    check('random_sound', '\n'.join([
        FIXTURE,
        method(source('src/bsaudio/bsgamesound.cpp'), 'unsigned int BSGameSound::ComputeSoundNameHash('),
        method(source(FINDER), 'FileMatchList* FileFinder_BuildFileList(const char* apSearchName,'),
        method(s, 'bool ArchiveManager_GetInvalidateOlderFiles()'),
        s[s.index('static unsigned int directoryHashes'):s.index('// Searches a directory for a .wav')],
        method(s, 'bool FindDialogueFile('),
        TEST,
    ]), headers=['include/MemoryManager.h', 'include/MemoryManagerGlobals.h'])


FIXTURE = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include "fnv_win32_file_matches.h"
MemoryManager g_memoryManager;
int nodes, names, queries, retries;
void* tracked[3];
MemoryManager::~MemoryManager() = default;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
void* MemoryManager::Allocate(unsigned int n) {
    assert(n == sizeof(FileMatchList));
    ++nodes;
    return malloc(n);
}
void MemoryManager::Deallocate(void* p) {
    assert(nodes>0 && !names);
    --nodes;
    free(p);
}
void __cdecl operator delete(void* p) noexcept {
    for (auto& name : tracked)
        if (name && p==name) { name=nullptr; --names; }
    free(p);
}
class BSGameSound { public: static unsigned ComputeSoundNameHash(const char*); };
bool DAT_011acdf8, DAT_011acdf9;
int mode;
unsigned DialogueRandom() { return 0; }
unsigned RandomUnsignedInt(unsigned limit) { assert(limit==2); ++retries; return 1; }
bool ArchiveManager_GetRandomFileNameForDirectory(const char* pattern, char* path, int kind) {
    assert(!strcmp(pattern,"fx/*.wav") && !strcmp(path,"fx/") && kind==8);
    strcpy_s(path,260,"archive.wav");
    return mode==1;
}
FileMatchList* FileFinder_BuildSingleFileList(const char*,const char*,unsigned,FileMatchList*) {
    abort();
}
void ArchiveManager_AddToFileList(FileMatchList*,const char*,const char*,unsigned kind) {
    assert(kind==8);
}
void add(FileMatchList* node, const char* text) {
    assert(names<3);
    tracked[names++] = node->data = malloc(32);
    strcpy_s(static_cast<char*>(node->data),32,text);
}
void CollectDirectoryEntries(const char* pattern,const char* base,FileMatchList* node) {
    assert(!strcmp(base,"fx/"));
    bool ogg = !strcmp(pattern,"fx/*.ogg");
    assert(ogg || !strcmp(pattern,"fx/*.wav"));
    ++queries;
    if (mode==2 && !ogg) add(node,"fallback.wav");
    if (mode==3 && ogg) {
        add(node,"first.ogg");
        node->next=new FileMatchList;
        add(node->next,"second.ogg");
    }
}
'''

TEST = r'''
void pick(int which, const char* expected, int calls) {
    mode=which;
    queries=0;
    char path[260]="fx/";
    assert(FindDialogueFile(path)==(expected!=nullptr));
    assert(!strcmp(path,expected ? expected : "fx/"));
    assert(queries==calls && !nodes && !names);
}
int main() {
    pick(0,nullptr,0);
    pick(1,"archive.wav",0);
    DAT_011acdf9=true;
    pick(0,nullptr,2);
    pick(2,"fallback.wav",2);
    pick(3,"first.ogg",1);
    assert(!historySlot && !retries);
    pick(3,"second.ogg",1);
    assert(!historySlot && retries==1 && lastSelections[0]==1);
    pick(3,"first.ogg",1);
    assert(retries==1 && lastSelections[0]==0);
}
'''


if __name__ == '__main__':
    run()
