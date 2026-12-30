"""Check Win32 startup file filters, the warning bracket and default object routing."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    file = source('src/fallout_shared/tesfile.cpp')
    script = source('src/fallout_shared/tesscriptfunctions.cpp')

    def part(start, end):
        i = handler.index(start)
        return handler[i:handler.index(end, i)]

    check('start_files', '\n'.join([
        r'''
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include "fnv_win32_atomic_counts.h"
#include "DEFAULT_OBJECT.h"
int DAT_01202d6c;
int warnings, expected;
void FNV_Warning(const char* msg, ...) {
    assert(DAT_01202d6c == expected);
    assert(!std::strcmp(msg,"File old.esp is a higher version than this EXE can load."));
    ++warnings;
}
struct TESFile {
    void* m_pFile;
    bool bCached;
    int checks;
    float version;
    float GetFileVersion() { return version; }
    const char* GetFilename() { return "old.esp"; }
    bool IsFileVersionTooHigh();
    bool GetByteAt428() { ++checks; return bCached; }
};
struct TESForm {};
struct TESEffectShader : TESForm {};
struct BGSDefaultObjectManager {
    TESForm* entries[3];
    static BGSDefaultObjectManager* Instance() {
        static BGSDefaultObjectManager obj{};
        return &obj;
    }
    TESForm* GetDefaultObjectByIndex(unsigned index) {
        assert(index>=31 && index<=33);
        return entries[index-31];
    }
};
struct Topic {
    int order;
    static int count;
    virtual void InitItem() { order=++count; }
};
int Topic::count;
struct Node { Topic* m_item; Node* m_pkNext; };
struct TESDataHandler {
    Node head;
    Node* GetTESTopicList() { return &head; }
    TESEffectShader *pSpotterShader, *pItemDetectedShader, *pCateyeMobileShader;
    void SetSpotterShader(TESEffectShader*);
    void SetItemDetectedShader(TESEffectShader*);
    void SetField638(TESForm*);
    void load();
};
TESDataHandler* g_dataHandler;
''',
        method(script, 'void MessageHandler_IncDisableWarningCount(bool abTF)'),
        method(file, 'bool TESFile::IsFileVersionTooHigh()'),
        method(handler, 'void TESDataHandler::SetSpotterShader('),
        method(handler, 'void TESDataHandler::SetItemDetectedShader('),
        method(handler, 'void TESDataHandler::SetField638('),
        'void TESDataHandler::load() { TESForm *pdefobj, *pshaderList;',
        part('    for (auto* node = GetTESTopicList();', '    TESTopic::IsQuestValidForTopics(nullptr);'),
        part('    pdefobj = BGSDefaultObjectManager::Instance()->GetDefaultObjectByIndex(DEFAULT_OBJECT_DO_SPOTTER_EFFECT);',
             '    auto* pRecipeList = GetBGSRagdollList();'),
        '}',
        'int filter(TESFile** pFileIndex, bool abDownloadedContentOnly) { int mask = 0;',
        '    for (int pDeckList = 0; pDeckList < 3; ++pDeckList) {',
        part('        if (abDownloadedContentOnly && (!pFileIndex', '        if (!((TESDataHandler*)this)->TESDataHandler_ConstructObjectList'),
        '        mask |= 1 << pDeckList; } return mask; }',
        r'''
int main() {
    TESFile a{}, b{&a}, c{&a, true};
    TESFile* files[]{&a,&b,&c};
    assert(filter(files,false)==7 && !a.checks && !b.checks && !c.checks);
    assert(filter(files,true)==4 && !a.checks && b.checks==1 && c.checks==1);
    DAT_01202d6c=3;
    a.version=1.34f;
    assert(!a.IsFileVersionTooHigh());
    a.version=std::numeric_limits<float>::quiet_NaN();
    assert(!a.IsFileVersionTooHigh() && !warnings && DAT_01202d6c==3);
    a.version=std::nextafter(1.34f,2.0f);
    expected=2;
    assert(a.IsFileVersionTooHigh() && warnings==1 && DAT_01202d6c==3);
    DAT_01202d6c=expected=0;
    assert(a.IsFileVersionTooHigh() && warnings==2 && DAT_01202d6c==1);
    TESDataHandler caller{}, target{};
    g_dataHandler=&target;
    Topic first{}, second{}, skipped{};
    Node tail{&skipped,nullptr}, empty{nullptr,&tail}, next{&second,&empty};
    caller.head=Node{&first,&next};
    TESEffectShader shaders[4];
    target.pItemDetectedShader=shaders;
    auto slots=BGSDefaultObjectManager::Instance()->entries;
    slots[0]=shaders+1;
    slots[2]=shaders+3;
    caller.load();
    assert(first.order==1 && second.order==2 && !skipped.order && !caller.pSpotterShader);
    assert(target.pSpotterShader==shaders+1 && target.pItemDetectedShader==shaders);
    assert(target.pCateyeMobileShader==shaders+3);
    slots[0]=slots[2]=nullptr;
    slots[1]=shaders+2;
    caller.load();
    assert(target.pSpotterShader==shaders+1 && target.pItemDetectedShader==shaders+2);
    assert(target.pCateyeMobileShader==shaders+3);
}
''',
    ]))


if __name__ == '__main__':
    run()
