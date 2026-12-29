"""54AF40 / 96E150. Run the native walk with real locks and controlled mobiles."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA, TRY
from x86_cell_process import CELL, HANDLER, WORLD


def run():
    def native(name):
        return (ROOT / 'tools/x64' / (name + '.inl')).read_text(encoding='latin1')

    def one(text, signature):
        return next(line for line in text.splitlines() if line.startswith(signature))

    cell = source(CELL)
    assert cell.count('reinterpret_cast<::TESObjectCELL*>(this)->ChangeProcessLevel(') == 2
    assert 'reinterpret_cast<::TESObjectCELL*>(sceneTmp)->ChangeProcessLevel(true)' in source(WORLD)
    assert 'cell->ChangeProcessLevel(!::_g_thePlayer->IsSleepingOrResting())' in source(HANDLER)
    # Keep the PC virtual dispatch indices in this controlled object.
    def slots(first, stop):
        return '\n'.join(f'virtual void slot{i}() {{ assert(false); }}' for i in range(first, stop))

    check('cell_process', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)), source(TRY),
        SETUP.replace('SLOTS_BEFORE_MOBILE', slots(0, 63)).replace('SLOTS_BEFORE_CHANGE', slots(64, 152)),
        one(native('fnv_native_tes_form_types'), 'bool TESForm::IsDeleted() const'),
        method(source('src/fallout_shared/tesform.cpp'), 'bool TESForm::GetDisabled() const'),
        one(native('fnv_x86_actor_process'), 'BaseProcess* MobileObject::GetCurrentProcess()'),
        method(source('src/fallout/ai/movement/actormover.cpp'), 'unsigned int MobileObject::GetCurrentProcessLevel()'),
        one(native('fnv_native_tes_cell'), 'void TESObjectCELL::CellRefLockEnter()'),
        one(native('fnv_native_tes_cell'), 'void TESObjectCELL::CellRefLockLeave()'),
        native('fnv_win32_cell_process'),
        method(cell, 'void TESObjectCELL::ChangeProcessLevel('),
        TEST,
    ]))

SETUP = r'''
#include "PROCESS_TYPE.h"
#include <atomic>
#include <string>
template<class T> struct BSSimpleList { T m_item; BSSimpleList* m_pkNext; };
struct TESForm {
    SLOTS_BEFORE_MOBILE
    virtual bool IsMobileObject() const { return false; }
    unsigned iFormFlags = 0;
    bool IsDeleted() const;
    bool GetDisabled() const;
};
struct TESObjectREFR : TESForm {};
struct BaseProcess {
    virtual ~BaseProcess();
    unsigned char pad[0x24];
    PROCESS_TYPE m_eProcessType = PROCESS_TYPE_PROCESS_TYPE_MIDDLE_LOW;
    PROCESS_TYPE GetProcessLevel();
};
struct MobileObject : TESObjectREFR {
    bool IsMobileObject() const override { return true; }
    SLOTS_BEFORE_CHANGE
    virtual bool Change();
    unsigned char pad[0x60];
    BaseProcess* pCurrentProcess = nullptr;
    BaseProcess* GetCurrentProcess();
    unsigned GetCurrentProcessLevel();
    void ClearCurrentProcess();
    char id;
};
struct PlayerCharacter : MobileObject {} player, *_g_thePlayer = &player;
struct TESObjectCELL {
    RecursiveSpinLock referenceLock;
    BSSimpleList<TESObjectREFR*> references;
    void CellRefLockEnter();
    void CellRefLockLeave();
    void ChangeProcessLevel(unsigned char);
} cell;
const char* kTESObjectCELLCellRefLockEnter = "cell";
struct ProcessLists {
    int first;
    struct Array { void RemoveActor(MobileObject*, int); } m_kMobileObjectProcessList;
    unsigned char pad[0x10320 - 8];
    RecursiveSpinLock kUpdateLock;
    void AddMobileObjectToList(MobileObject*);
    void ChangeProcessLevel(BSSimpleList<TESObjectREFR*>*, bool);
} g_processLists;
std::string events;
MobileObject* removing;
bool restart;
void held() {
    assert(cell.referenceLock.m_uiOwningThreadID == GetCurrentThreadId());
}
void ProcessLists::Array::RemoveActor(MobileObject* object, int level) {
    held();
    assert(this == &g_processLists.m_kMobileObjectProcessList);
    assert(level == 2 && g_processLists.kUpdateLock.m_uiOwningThreadID == GetCurrentThreadId());
    assert(!removing && object->pCurrentProcess);
    removing = object;
    events += object->id;
}
BaseProcess::~BaseProcess() {
    held();
    assert(removing && removing->pCurrentProcess == this);
    assert(g_processLists.kUpdateLock.m_uiOwningThreadID == GetCurrentThreadId());
    events += '-';
    removing = nullptr;
}
void ProcessLists::AddMobileObjectToList(MobileObject* obj) {
    held();
    assert(this == &g_processLists);
    events += obj->id;
}
bool MobileObject::Change() {
    held();
    events += id;
    if (restart) {
        restart = false;
        auto* replaced = cell.references.m_pkNext;
        cell.references = *replaced;
        delete replaced;
        return false;
    }
    return true;
}
'''

TEST = r'''
int main() {
    using Node = BSSimpleList<TESObjectREFR*>;
    TESObjectREFR nonmobile;
    MobileObject a, b, dormant, deleted, disabled;
    a.id = 'a'; b.id = 'b'; dormant.id = 'n'; deleted.id = 'd'; disabled.id = 'x'; player.id = 'p';
    deleted.iFormFlags = 0x20;
    disabled.iFormFlags = 0x800;
    a.pCurrentProcess = new BaseProcess;
    b.pCurrentProcess = new BaseProcess;
    player.pCurrentProcess = new BaseProcess;
    deleted.pCurrentProcess = new BaseProcess;
    disabled.pCurrentProcess = new BaseProcess;

    Node last{ &b, nullptr }, stop{ nullptr, &last }, idle{ &dormant, &stop };
    Node gone{ &deleted, &idle }, off{ &disabled, &gone }, me{ &player, &off };
    Node skip{ &nonmobile, &me };
    cell.references = { &a, &skip };
    cell.ChangeProcessLevel(0);
    assert(events == "apxdn");
    events.clear();
    auto& lock = g_processLists.kUpdateLock;
    std::atomic<int> phase{0};
    std::thread busy([&] {
        lock.Lock(nullptr);
        phase = 1;
        while (phase == 1) std::this_thread::yield();
        lock.Unlock();
    });
    while (!phase) std::this_thread::yield();
    cell.ChangeProcessLevel(1);
    phase = 2;
    busy.join();
    assert(events == "a" && deleted.pCurrentProcess && disabled.pCurrentProcess);
    events.clear();
    lock.Lock(nullptr);
    cell.ChangeProcessLevel(1);
    assert(events == "ax-d-" && !deleted.pCurrentProcess && !disabled.pCurrentProcess);
    assert(lock.m_uiRecursionCount == 1);
    lock.Unlock();
    events.clear();
    restart = true;
    cell.references = { &a, new Node{&b, nullptr} };
    cell.ChangeProcessLevel(1);
    assert(events == "ab" && !restart);
    events.clear();
    a.iFormFlags = b.iFormFlags = player.iFormFlags = 0x20;
    Node tail{ &player, nullptr }, second{ &b, &tail };
    cell.references = { &a, &second };
    cell.ChangeProcessLevel(1);
    assert(events == "a-b-p-" && !removing && !player.pCurrentProcess);
    assert(!cell.referenceLock.m_uiOwningThreadID && !lock.m_uiOwningThreadID);
}
'''


if __name__ == '__main__':
    run()
