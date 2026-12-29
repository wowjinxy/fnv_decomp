"""Win32 551480 with production list, cache, locks and controlled mobiles."""
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_cell_middle_low import CELL_EXTRA, CELL_RTTI, INIT, NATIVE, native_lists


def run():
    extra = source(EXTRA)
    assert 'g_tlsDirty' not in extra and 'DAT_011c38e4' not in extra
    assert 'RecursiveSpinLock g_011c3920;' in source(INIT)
    native = native_lists()

    def region(a, b):
        pos = native.index(a)
        return native[pos:native.index(b, pos)]

    def line(name, prefix):
        text = (NATIVE / (name + '.inl')).read_text(encoding='latin1')
        return next(l for l in text.splitlines() if l.startswith(prefix))

    check('cell_middle_low', '\n'.join([
        lock_support(source(OWNER), extra), SETUP,
        region('void SetPresent(', 'struct CellEditorIDExtra'),
        method(native, 'void ClearExtraChain('),
        region('BSExtraData::BSExtraData(', 'ExtraActorCause::~ExtraActorCause()'),
        method(extra, 'bool __cdecl BaseExtraList_IsHighUseExtra('),
        region('BSExtraData* BaseExtraList::AddExtra(', 'void ExtraDataList::SetCellEditorID('),
        method(source(CELL_EXTRA), 'ExtraProcessMiddleLow::ExtraProcessMiddleLow()'),
        method(source('src/fallout_shared/tesform.cpp'), 'bool TESForm::GetDisabled() const'),
        method(source('src/fallout/ai/movement/actormover.cpp'), 'unsigned int MobileObject::GetCurrentProcessLevel()'),
        method((NATIVE / 'fnv_win32_cell_process.inl').read_text(), 'PROCESS_TYPE BaseProcess::GetProcessLevel()'),
        line('fnv_x86_actor_process', 'BaseProcess* MobileObject::GetCurrentAIProcess() const'),
        line('fnv_native_tes_cell', 'void TESObjectCELL::CellRefLockEnter()'),
        line('fnv_native_tes_cell', 'void TESObjectCELL::CellRefLockLeave()'),
        method(source(CELL_RTTI), 'void TESObjectCELL::SetLowestProcessToMiddleLow('),
        TEST,
    ]), headers=('include/BaseExtraList.h', 'include/BSExtraData.h'))


SETUP = r'''
#include "fnv_win32_extra_cache.inl"
#include "fnv_win32_middle_low.h"
#include "PROCESS_TYPE.h"
RecursiveSpinLock g_011c3920;
struct Save { bool GetReconstructingForms() { return false; } } *g_BGSSaveLoadGame;
struct ExtraDataList : BaseExtraList {
    ~ExtraDataList();
    void* vf00(unsigned) override;
    BSExtraData* GetExtraData(unsigned char);
    void BaseExtraList_RemoveAll(bool);
    void RemoveNonPersistentCellData();
};
struct TESForm {
    virtual ~TESForm() = default;
    unsigned iFormFlags = 0;
    bool GetDisabled() const;
};
struct TESObjectREFR : TESForm {};
struct BaseProcess {
    PROCESS_TYPE m_eProcessType;
    PROCESS_TYPE GetProcessLevel();
};
struct MobileObject : TESObjectREFR {
    BaseProcess* pCurrentProcess = nullptr;
    BaseProcess* GetCurrentAIProcess() const;
    unsigned GetCurrentProcessLevel();
};
const char* kTESObjectCELLCellRefLockEnter = "cell";
struct Link { TESObjectREFR* m_item; Link* m_pkNext; };
struct TESObjectCELL {
    ExtraDataList extraData;
    Link references{};
    RecursiveSpinLock referenceLock;
    void CellRefLockEnter();
    void CellRefLockLeave();
    void SetLowestProcessToMiddleLow(bool);
} cell;
struct ProcessLists {
    MobileObject* seen[4];
    unsigned count;
    void AddMobileObjectToList(MobileObject* mobile) {
        assert(cell.referenceLock.m_uiRecursionCount == 1);
        assert(count < 4);
        seen[count++] = mobile;
    }
} g_processLists;
'''

TEST = r'''
static int deaths;
struct Observed : BSExtraData {
    Observed() : BSExtraData(9) {}
    ~Observed() {
        assert(g_011c3920.m_uiRecursionCount != 0);
        assert(extraCache.entries[9] == nullptr);
        ++deaths;
    }
};

static void cache_checks() {
    ExtraDataList list, second;
    auto* head = list.AddExtra(new BSExtraData(4));
    auto* middle = list.AddExtra(new Observed);
    auto* tail = list.AddExtra(new BSExtraData(10));
    auto* different = second.AddExtra(new BSExtraData(9));
    assert(list.GetExtraData(9) == middle);
    assert(list.GetExtraData(10) == tail);
    assert(extraCache.list == &list && extraCache.entries[9] == middle);
    assert(!BaseExtraList_GetLastExtra(&list, -1));
    assert(!BaseExtraList_GetLastExtra(&list, 147));
    assert(second.GetExtraData(9) == different && !extraCache.entries[10]);
    assert(list.GetExtraData(9) == middle);
    auto before = extraStamp.load();
    list.RemoveExtra(nullptr, true);
    assert(extraStamp == before);
    list.RemoveExtra(middle, false);
    assert(!deaths && middle->pNext == nullptr && head->pNext == tail);
    assert(!list.HasExtraData(9) && !list.GetExtraData(9));
    assert(extraStamp == before + 2 && extraCache.stamp == before + 2);
    list.AddExtra(middle);
    assert(list.GetExtraData(9) == middle);
    list.RemoveExtra(static_cast<unsigned char>(9));
    assert(deaths == 1 && extraStamp == before + 3 && !tail->pNext);
    list.RemoveExtra(head, true);
    assert(list.pHead == tail && extraStamp == before + 5);
    list.RemoveExtra(tail, true);
    assert(!list.pHead && !list.HasExtraData(10));
    auto* stale = list.AddExtra(new BSExtraData(9));
    assert(list.GetExtraData(9) == stale);
    const auto stamp = extraCache.stamp;
    BSExtraData* replacement = new BSExtraData(9);
    std::thread worker([&]() {
        assert(!extraCache.list);
        assert(list.GetExtraData(9) == stale);
        list.RemoveExtra(stale, true);
        list.AddExtra(replacement);
    });
    worker.join();
    assert(extraCache.stamp == stamp && extraStamp == stamp + 2);
    assert(list.GetExtraData(9) == replacement && extraCache.stamp == extraStamp);
    list.RemoveNonPersistentCellData();
    assert(!list.pHead && !list.HasExtraData(9) && !extraCache.list);
    assert(!g_011c3920.m_uiRecursionCount);
}

int main() {
    cache_checks();
    BaseProcess low{PROCESS_TYPE_PROCESS_TYPE_LOW}, higher{PROCESS_TYPE_PROCESS_TYPE_MIDDLE_LOW};
    MobileObject first, disabled, noProcess, already, last;
    first.pCurrentProcess = disabled.pCurrentProcess = last.pCurrentProcess = &low;
    already.pCurrentProcess = &higher;
    disabled.iFormFlags = 0x800;
    TESObjectREFR nonMobile;
    Link f{&last}, e{&already, &f}, d{&noProcess, &e}, c{&disabled, &d}, b{&nonMobile, &c};
    cell.references = {&first, &b};
    cell.SetLowestProcessToMiddleLow(false);
    assert(!cell.extraData.pHead && !g_processLists.count);
    cell.SetLowestProcessToMiddleLow(true);
    auto* x = static_cast<ExtraProcessMiddleLow*>(cell.extraData.GetExtraData(9));
    assert(x && x->references == 1 && g_processLists.count == 2);
    assert(g_processLists.seen[0] == &first && g_processLists.seen[1] == &last);
    cell.SetLowestProcessToMiddleLow(true);
    ExtraProcessMiddleLow y;
    assert(!x->Compare(&y) && x->Compare(nullptr));
    assert(x->references == 2 && g_processLists.count == 2);
    cell.SetLowestProcessToMiddleLow(false);
    assert(x->references == 1);
    cell.SetLowestProcessToMiddleLow(false);
    assert(!cell.extraData.GetExtraData(9) && !cell.extraData.pHead);
    assert(!cell.referenceLock.m_uiRecursionCount && !g_011c3920.m_uiRecursionCount);
}
'''


if __name__ == '__main__':
    run()
