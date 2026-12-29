"""Win32 462FB0 through 54C740 and 565870/56A380, with controlled script effects."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA, TRY


def run():
    def native(file):
        return (ROOT / 'tools/x64' / (file + '.inl')).read_text()

    scene = native('fnv_native_tes_cell')
    ref = native('fnv_win32_reference_scripts')
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    check('cell_scripts', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)), source(TRY), SETUP,
        scene[scene.index('struct ScopedCellReferences'):scene.index('template<class T>\nT* ResolveCellForm')],
        *(l for l in scene.splitlines() if l.startswith('void TESObjectCELL::CellRefLock')),
        ref[ref.index('// @fnv 0x0055d310'):],
        native('fnv_win32_cell_scripts'),
        method(handler, 'void TESDataHandler::InitializeCellData()'),
        TEST,
    ]))


SETUP = r'''
#include <vector>
#include <string>
#include <limits>
std::string history;
bool menu;
bool Interface_IsInMenuMode() { return menu; }
struct Clock { float fDelta; } g_timeGlobal;
struct TESForm {
    int type = 0;
    bool deleted = false, disabled = false;
    bool IsDeleted() const { return deleted; }
    bool GetDisabled() const { return disabled; }
    int GetFormType() const { return type; }
};
struct TESContainer { int dummy; };
struct TESBoundObject : TESForm {};
struct TESActorBase : TESBoundObject, TESContainer {};
struct TESObjectCONT : TESBoundObject, TESContainer {};
struct TESObjectREFR;
template<class T> struct List { T* m_item{}; List* m_pkNext{}; };
struct ReferenceFloatEntry { TESObjectREFR* m_pFourthReference; float m_fDelay; };
struct ExtraActivateRefChildren { List<ReferenceFloatEntry> ChildList; float f; };
struct ScriptLocals {};
struct Script {
    bool invalidate{};
    char id;
    bool Run(TESObjectREFR*,ScriptLocals*,TESObjectREFR* container,bool skip) {
        assert(!container && !skip);
        history+=id;
        return invalidate;
    }
};
struct ExtraDataList {
    Script* script{};
    ScriptLocals* locals{};
    bool say{};
    ExtraActivateRefChildren* children{};
    Script* ExtraDataList_GetScript() {return script;}
    ScriptLocals* ExtraDataList_GetScriptLocals() {return locals;}
    void* GetExtraData(unsigned id) {
        if (id==0x75) return say ? this : nullptr;
        assert(id==0x54);
        return children;
    }
};
struct InventoryChanges {
    static InventoryChanges* CreateForReference(TESObjectREFR*);
    bool RunScripts(TESObjectREFR*) {history+='I'; return true;}
} inventory;
InventoryChanges* InventoryChanges::CreateForReference(TESObjectREFR*) {return &inventory;}
struct TESObjectREFR : TESForm {
    enum : unsigned { CHANGE_SCRIPT_VARIABLES = 0x80000000u };
    TESBoundObject* base{};
    ExtraDataList extra;
    bool visible{}, mobile{};
    int modified{}, cleared{};
    ExtraActivateRefChildren* replace{};
    TESBoundObject* GetObjectReference() {return base;}
    ExtraDataList* GetExtraData() {return &extra;}
    bool GetNiNode() {return visible;}
    bool Get3D() {return visible;}
    bool IsMobileObject() {return mobile;}
    void MarkAsModified(unsigned f) {assert(f==0x80000000u); ++modified;}
    void MarkAsUnmodified(unsigned f) {assert(f==0x04000000); ++cleared;}
    void vfn_140() {history+='S';}
    bool Activate(TESObjectREFR* owner, bool flag, TESBoundObject* item, int count) {
        assert(!flag && !item && count==1);
        history+='A';
        if(replace) owner->extra.children=replace;
        return true;
    }
    bool UpdateChildActivates();
    bool TESObjectREFR_RunScript();
};
struct MobileObject : TESObjectREFR {
    void* pCurrentProcess{};
    unsigned level{};
    unsigned GetCurrentProcessLevel() {return level;}
};
struct Loaded { std::vector<TESObjectREFR*> scripted, activating; };
const char* kTESObjectCELLCellRefLockEnter = "cell";
struct TESObjectCELL {
    RecursiveSpinLock referenceLock;
    List<TESObjectREFR> references;
    Loaded* loadedData{};
    bool RunScripts(bool,bool);
    void CellRefLockEnter();
    void CellRefLockLeave();
};
struct TESWorldSpace { TESObjectCELL* pPersistentCell; };
struct Cells {
    TESObjectCELL* items[3];
    unsigned GetSize(){return 3;}
    TESObjectCELL* GetAt(unsigned i){return items[i];}
};
struct TESDataHandler {
    Cells arrayInteriorCells[1];
    List<TESWorldSpace> worlds;
    List<TESWorldSpace>* GetTESWorldSpaceList(){return &worlds;}
    void InitializeCellData();
};
'''

TEST = r'''
int main() {
    TESObjectCELL first, second;
    TESObjectREFR a,b,c;
    TESBoundObject form;
    Script ca{true,'a'}, cb{false,'b'}, cc{false,'c'};
    a.base=b.base=c.base=&form;
    a.extra.script=&ca; b.extra.script=&cb; c.extra.script=&cc;
    List<TESObjectREFR> last{&b}, gap{nullptr,&last};
    first.references={&a,&gap};
    second.references={&c};
    TESDataHandler h{};
    h.arrayInteriorCells[0]={{&first,nullptr,&second}};
    TESWorldSpace world{&first}, blank{};
    List<TESWorldSpace> end{&world}, hole{nullptr,&end};
    h.worlds={&blank,&hole};
    assert(!first.RunScripts(false,true) && history.empty());
    h.InitializeCellData();
    assert(history=="abcab" && !first.referenceLock.m_uiOwningThreadID);
    history.clear();
    Loaded scene{{&a,nullptr,&b,&c},{&a,&b}};
    first.loadedData=&scene;
    b.disabled=true; c.visible=true;
    menu=true;
    assert(!first.RunScripts(false,true) && history=="bc");
    assert(scene.activating.size()==2);
    menu=false;
    history.clear();
    a.visible=true;
    assert(first.RunScripts(false,false) && history=="a");
    assert(!first.referenceLock.m_uiOwningThreadID && scene.activating.size()==2);
    history.clear();
    assert(!first.RunScripts(true,true) && history=="abc");
    assert(scene.activating.empty() && a.cleared==1 && b.cleared==1);
    scene.scripted.clear();

    history.clear();
    TESObjectREFR child;
    ReferenceFloatEntry past{&child,1.f}, due{&child,1.5f}, future{&child,2.f};
    List<ReferenceFloatEntry> tail{&future}, mid{&due,&tail};
    ExtraActivateRefChildren timers{{&past,&mid},1.f};
    b.extra.children=&timers;
    scene.activating={&a,&b,&c,&a};
    g_timeGlobal.fDelta=.5f;
    assert(!first.RunScripts(false,false));
    assert(history=="A" && timers.f==1.5f && b.cleared==1);
    assert(scene.activating.size()==1 && scene.activating.front()==&b);
    assert(!first.RunScripts(false,false));
    assert(history=="AA" && timers.f==0.f && b.cleared==2 && scene.activating.empty());
    ExtraActivateRefChildren other{};
    child.replace=&other;
    timers.f=1.f;
    assert(b.UpdateChildActivates());
    assert(timers.f==1.f && other.f==1.5f && history=="AAA");
    b.extra.children=&timers;
    g_timeGlobal.fDelta=std::numeric_limits<float>::quiet_NaN();
    assert(b.UpdateChildActivates() && history=="AAA");
    history.clear();
    MobileObject actor;
    TESActorBase npc;
    npc.type=0x2a;
    actor.mobile=true;
    actor.base=&npc;
    actor.pCurrentProcess=&actor;
    actor.extra.script=&cb;
    ScriptLocals locals;
    actor.extra.locals=&locals;
    actor.extra.say=true;
    assert(!actor.TESObjectREFR_RunScript() && history.empty());
    actor.visible=true;
    assert(actor.TESObjectREFR_RunScript() && history=="Ib" && actor.modified==1);
    npc.type=0x2b;
    actor.visible=false; actor.level=1;
    assert(actor.TESObjectREFR_RunScript() && history=="IbIb");
    TESObjectCONT cont;
    cont.type=0x1b;
    c.base=&cont; c.extra.say=true;
    history.clear();
    assert(c.TESObjectREFR_RunScript() && history=="IcS");
    c.deleted=true;
    assert(!c.TESObjectREFR_RunScript() && history=="IcS");
    c.deleted=false; c.base=nullptr;
    assert(!c.TESObjectREFR_RunScript());
}
'''


if __name__ == '__main__':
    run()
