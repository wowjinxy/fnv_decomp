"""Win32 save manager: callbacks, ownership and dispatch without game files."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_save_manager import MANAGER, SAVE, FILE
from x86_curve_owners import definition
from x86_menu_strings import FONT


def core_strings():
    core = source('src/bscore/bsstring.cpp')
    return core[core.index('unsigned int __cdecl BSMAX'):core.index('struct FUN_00403a00_class')]


def list_methods():
    lists = source('src/bscore/bssimplelist.inl')
    return '\n'.join(method(lists, text) for text in (
        'template<class T> BSSimpleList<T>::BSSimpleList()',
        'template<class T> void BSSimpleList<T>::RemoveAll()',
        'template<class T> BSSimpleList<T>::~BSSimpleList()'))


SETUP = r'''
#include <cassert>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <new>
#include <initializer_list>
#include "fnv_win32_save_manager.h"
#include "fnv_win32_fader.h"
#include "fnv_loading_menu_state.h"
#include "BSSimpleList.h"

// Poison new allocations and record deallocations, including direct
// calls to the global delete used for the five string fields.
static void* freed[64];
static int nfreed;
static bool trace;
void* operator new(size_t size) {
    auto p = std::malloc(size);
    if (!p) throw std::bad_alloc();
    return std::memset(p, 0xa5, size);
}
void operator delete(void* p) noexcept {
    if (trace && p) {
        assert(nfreed < 64 && DAT_011de134);
        freed[nfreed++] = p;
    }
    std::free(p);
}
void operator delete(void* p, size_t) noexcept { ::operator delete(p); }
void* operator new[](size_t size) { return ::operator new(size); }
void operator delete[](void* p) noexcept { ::operator delete(p); }

class BGSSaveLoadFileEntry {
public:
    char* pFileName;
    unsigned reserved[2];
    char* m_pStringBeforeSaveFileName;
    char* m_pSaveFileName;
    char* pLocation;
    char* m_pStringAfterLocation;
    void* marker;
};
static unsigned count, checks;
class Utility : public BSSaveDataSystemUtility {
public:
    unsigned vf0C(const char* pattern, int a, int b) override {
        assert(DAT_011de134 && !std::strcmp(pattern,"-SAVE-") && !a && !b);
        ++checks;
        return count;
    }
};
void* BSSaveDataSystemUtility::vf00(unsigned) { assert(false); return nullptr; }
void BSSaveDataSystemUtility::vf04() { assert(false); }
void BSSaveDataSystemUtility::Destroy() { assert(false); }
unsigned BSSaveDataSystemUtility::vf0C(const char*, int, int) { assert(false); return 0; }
bool BSSaveDataSystemUtility::vf10(const char*, void*) { assert(false); return false; }
void BSSaveDataSystemUtility::vf14() { assert(false); }
void BSSaveDataSystemUtility::vf18() { assert(false); }
void BSSaveDataSystemUtility::vf1C(int) { assert(false); }
void BSSaveDataSystemUtility::vf20() { assert(false); }
void BSSaveDataSystemUtility::vf24() { assert(false); }
static Utility utility;
extern "C" BSSaveDataSystemUtility* BSSaveDataSystemUtility_GetSingleton() {
    return &utility;
}

FaderManager* DAT_011d8804;
FaderManager::FaderManager() {}
FaderManager::~FaderManager() {}
static unsigned block, calls, saved, updates;
static const char* built;
bool FaderManager::HasFader(FADER_ENUM color) {
    assert(color == ++calls);
    return block == color;
}
bool FnvStartup::IsLoadingMenuEnabled() { assert(++calls == 3); return block == 3; }
static float Main_QFrameAnimTime() { return 1.25f; }
struct Sky {
    void Update(float dt) {
        assert(dt == 1.25f && !DAT_011de134->bhandledCorrupt && !updates++);
    }
};
struct TES { Sky sky; Sky* GetSky() { return &sky; } } world;
TES* g_TES = &world;
static const char DAT_0107fae0[] = "autosave";
void BGSSaveLoadManager::BuildAutosaveName(char* name) {
    assert(updates == 1 && !DAT_011de134->bShouldSystemSave);
    strcpy_s(name,260,built);
}
bool BGSSaveLoadManager::SaveGame_008503b0(const char* name, int mode, bool stats) {
    assert(!saved && mode == -1 && !stats && calls == 3);
    if (!name) {
        assert(!updates && cQueuedForceSave == 1);
        saved = 2;
    } else if (!strcmp(name,"autosave")) {
        assert(updates == 1 && !cQueuedAutosave);
        saved = 1;
    } else {
        assert(updates == 1 && !bShouldSystemSave && !strcmp(name,built));
        saved = 3;
    }
    return false; // forced saves still consume the countdown
}
'''

CASES = r'''
int main() {
    FaderManager fades;
    DAT_011d8804 = &fades;
    SaveGameManager_Shutdown();
    FnvStartup::CreateSaveManager();
    auto* m = DAT_011de134;
    assert(m && !m->pSaveGameList && !m->iSaveGameCount && !m->iCurrentSaveGameNumber);
    assert(!m->bSimulatedMode && !m->bAutosaveDisabledForDiskspace && !m->bhandledCorrupt);
    assert(!m->cQueuedAutosave && !m->cQueuedForceSave && !m->bShouldSystemSave);
    assert(!m->pMostRecentSaveGame && m->iMostRecentSaveGameDeviceID == -1);
    assert(!m->bSysUtilHasSaveData && checks == 1 && !m->pSaveLoadFile);
    assert(m->bReturnedFromSysUtil && !m->bSysUtilLoadDataComplete && !m->bStartMenuLoading);
    assert(!m->pSysUtilSaveCompleteCallback && !m->pSysUtilLoadCompleteCallback);
    assert(!m->sSystemSaveName.pString && !m->sSystemSaveName.sLen && !m->sSystemSaveName.sMaxLen);
    for (auto i : {0x12,0x13,0x1d,0x1e,0x1f,0x27})
        assert(reinterpret_cast<unsigned char*>(m)[i] == 0xa5);
    count = 2;
    utility.pDeleteCompleteCallback(Utility::RESULT_FAILED);
    assert(m->bSysUtilHasSaveData && checks == 2);
    count = 0;
    utility.pDeleteCompleteCallback(Utility::RESULT_SUCCESS);
    assert(!m->bSysUtilHasSaveData && checks == 3);

    const unsigned values[] = {0, 1, 2, 255};
    built = "systemsave first";
    for (unsigned a : values) for (unsigned f : values) for (unsigned s : values)
    for (block = 0; block < 4; ++block) {
        m->cQueuedAutosave = a;
        m->cQueuedForceSave = f;
        m->bShouldSystemSave = s;
        m->bhandledCorrupt = true;
        saved = calls = updates = 0;
        m->ProcessQueuedSaveLoad();
        unsigned timer = a ? a : f ? f : s;
        bool advance = timer > 1 || (timer == 1 && !block);
        assert(m->cQueuedAutosave == a - (a && advance));
        assert(m->cQueuedForceSave == f - (!a && f && advance));
        assert(m->bShouldSystemSave == s - (!a && !f && s && advance));
        assert(calls == (timer == 1 ? (block ? block : 3) : 0));
        assert(saved == (timer==1 && !block ? (a ? 1 : f ? 2 : 3) : 0));
        assert(m->bhandledCorrupt == (saved != 1 && saved != 3));
    }
    assert(!strcmp(m->sSystemSaveName.pString,"systemsave first"));
    built = "systemsave second";
    m->cQueuedAutosave = m->cQueuedForceSave = 0;
    m->bShouldSystemSave = 1;
    block = calls = updates = saved = 0;
    m->ProcessQueuedSaveLoad();
    assert(saved == 3 && !strcmp(m->sSystemSaveName.pString,"systemsave first"));

    using Node = BSSimpleList<BGSSaveLoadFileEntry*>;
    auto* a = new Node;
    auto* b = a->m_pkNext = new Node;
    auto* c = b->m_pkNext = new Node;
    m->pSaveGameList = a;
    m->iSaveGameCount = 2;
    void* expected[15];
    int n = 0;
    for (auto* p : {a,c}) {
        auto* e = p->m_item = new BGSSaveLoadFileEntry;
        e->marker = &fades;
        expected[n++] = e->pFileName = new char;
        expected[n++] = e->m_pStringAfterLocation = new char;
        expected[n++] = e->pLocation = new char;
        expected[n++] = e->m_pStringBeforeSaveFileName = new char;
        expected[n++] = e->m_pSaveFileName = new char;
        expected[n++] = e;
    }
    expected[n++] = b;
    expected[n++] = c;
    expected[n++] = a;
    trace = true;
    m->BGSSaveLoadManager_FreeSavesList();
    m->BGSSaveLoadManager_FreeSavesList();
    assert(!m->iSaveGameCount && !m->pSaveGameList && nfreed == 15);
    for (int i=0; i<n; ++i) assert(freed[i] == expected[i]);
    auto* recent = m->pMostRecentSaveGame = new char;
    auto* cached = m->sSystemSaveName.pString;
    SaveGameManager_Shutdown();
    SaveGameManager_Shutdown();
    trace = false;
    assert(!DAT_011de134 && nfreed == 18);
    assert(freed[15] == recent && freed[16] == cached && freed[17] == m);
}
'''


def run():
    save = source(SAVE)
    font = source(FONT)
    utility = source('src/bssystemutilities/bssavedatasystemutility.cpp')
    setter, = [line for line in utility.splitlines() if '::SetResultCallback(' in line]
    check('save_manager', '\n'.join((
        SETUP, setter, core_strings(), list_methods(),
        definition(font, 'inline unsigned int FontStringRuntimeLength'),
        definition(font, 'template <class T> __forceinline const T* BSStringT<T>::String'),
        definition(font, 'template <class T> __forceinline unsigned int BSStringT<T>::Length'),
        '#include "fnv_win32_save_lifetime.inl"',
        '#include "fnv_win32_save_list.inl"',
        method(source(FILE), 'void __fastcall Bgssaveloadfile_ReleaseStorage_00846690('),
        method(save, 'void BGSSaveLoadManager::Autosave()'),
        method(save, 'void BGSSaveLoadManager::SystemSave()'),
        method(save, 'void BGSSaveLoadManager::ProcessQueuedSaveLoad()'),
        CASES,
    )), headers=(MANAGER,))


if __name__ == '__main__':
    run()
