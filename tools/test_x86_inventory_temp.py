"""Exercise the owner, borrower and teardown of the Win32 inventory reference."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_inventory_temp import INVENTORY, LOAD, CLEAR


def run():
    s = source(INVENTORY)
    assert 'apLoadGameBuffer->SetForm(InventoryChanges::GetTempRef());' in source(LOAD)
    assert 'InventoryChanges::KillTempRef();' in source(CLEAR)
    check('inventory_temp', r'''
#include <cassert>
#include <cstring>
using MEM_CONTEXT=unsigned;
struct AutoMemContext {
    AutoMemContext(unsigned context,bool active,const char* file,unsigned line) {
        assert(context==0x36 && active && strstr(file,"InventoryChanges.cpp") && line==0x6de);
    }
};
struct TESForm { void NotifySaveLoadGameOfFormChange(); };
struct TESObjectREFR : TESForm {
    TESObjectREFR();
    virtual ~TESObjectREFR();
};
struct InventoryStackRecord {};
struct SL {};
template<class T> struct BSSimpleList {};
struct InventoryChanges {
    TESObjectREFR* pRef;
    BSSimpleList<InventoryStackRecord*>* pListofChanges;
    float fcontainerweight, fpreviousContainerWeight;
    bool bcountdirty;
    InventoryChanges(TESObjectREFR*);
    ~InventoryChanges() { delete reinterpret_cast<SL*>(pListofChanges); }
    static TESObjectREFR* GetTempRef();
    static void KillTempRef();
};
static int created, notified, destroyed, resets;
void InventoryChanges_ResetCachedWeights(InventoryChanges* inv) {
    assert(inv->fcontainerweight==-1 && inv->fpreviousContainerWeight==-1);
    ++resets;
}
''' + s.splitlines()[0] + '\n' + s[s.index('static TESObjectREFR* inventoryTempRef;'):s.index('// 0x00474a40 selects form type')] + method(
        s, 'InventoryChanges::InventoryChanges(TESObjectREFR*') + r'''
TESObjectREFR::TESObjectREFR() { assert(!InventoryChanges::GetTempRef()); ++created; }
void TESForm::NotifySaveLoadGameOfFormChange() {
    assert(InventoryChanges::GetTempRef()==this);
    ++notified;
}
TESObjectREFR::~TESObjectREFR() {
    assert(InventoryChanges::GetTempRef()==this);
    ++destroyed;
}
int main() {
    assert(!InventoryChanges::GetTempRef());
    InventoryChanges::KillTempRef();
    for (int cycle=1;cycle<=3;++cycle) {
        {
            InventoryChanges first(nullptr);
            auto* temp=InventoryChanges::GetTempRef();
            assert(temp && !first.bcountdirty);
            InventoryChanges second(temp);
            assert(second.pRef==temp && temp==InventoryChanges::GetTempRef());
            assert(created==cycle && notified==cycle && resets==2*cycle);
        }
        assert(InventoryChanges::GetTempRef() && destroyed==cycle-1);
        InventoryChanges::KillTempRef();
        assert(!InventoryChanges::GetTempRef() && destroyed==cycle);
        InventoryChanges::KillTempRef();
        assert(!InventoryChanges::GetTempRef() && destroyed==cycle);
    }
}
''')


if __name__ == '__main__':
    run()
