"""Isolate the Win32 follower loop, current package and list ownership."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_frame_followers import ACTOR, EXTRA, PROCESSES


def run():
    actor = source(ACTOR)
    impl = '\n'.join([
        method(source(EXTRA), 'void ExtraDataList::AddFollower('),
        method(actor, 'TESObjectREFR* Actor::GetCurrentPackageTarget('),
        method(actor, 'void Actor::AddFollower('),
        method(source(PROCESSES), 'void ProcessLists::UpdateFollowerTempList('),
    ])
    check('followers', FIXTURE + impl + CASES)


FIXTURE = r'''
#include <cassert>
#include <initializer_list>
struct Actor;
struct PlayerCharacter;
PlayerCharacter* _g_thePlayer;
template<class T> struct BSSimpleList {
    T m_item{};
    BSSimpleList* m_pkNext{};
    T& GetItem() { return m_item; }
    BSSimpleList* GetNext() { return m_pkNext; }
    ~BSSimpleList() { delete m_pkNext; }
};
struct ExtraFollower {
    BSSimpleList<Actor*>* list = new BSSimpleList<Actor*>;
    ~ExtraFollower() { delete list; }
};
struct ExtraDataList {
    ExtraFollower* extra = nullptr;
    ~ExtraDataList() { delete extra; }
    ExtraFollower* GetExtraData(int id) { assert(id==0x1D); return extra; }
    void AddExtra(ExtraFollower* value) { assert(!extra); extra = value; }
    void AddFollower(Actor*);
};
struct TESObjectREFR {
    virtual bool IsActor() { return false; }
};
enum PACKAGE_TYPE { Travel = 0, Escort = 2 };
struct TESPackage {
    PACKAGE_TYPE type;
    int GetPackType() { return type; }
};
struct BaseProcess {
    struct { TESObjectREFR* pTarget; } m_kProcessData;
    TESPackage* pack = nullptr;
    int assigned = 0;
    TESPackage* GetOneTimePackage() const { return pack; }
    void SetPackageForActor(Actor*, TESPackage*, bool);
};
struct Actor : TESObjectREFR {
    bool loading = false;
    BaseProcess* pCurrentProcess = nullptr;
    ExtraDataList extra;
    int marks = 0;
    bool IsActor() override { return true; }
    bool IsStillLoading() const { return loading; }
    BaseProcess* GetCurrentAIProcess() const { return pCurrentProcess; }
    TESObjectREFR* GetCurrentPackageTarget();
    ExtraDataList* GetExtraData() { return &extra; }
    void AddFollower(Actor*);
    void MarkAsModified(unsigned flag) { assert(flag == 0x800); ++marks; }
};
struct PlayerCharacter : Actor {};
void BaseProcess::SetPackageForActor(Actor* who, TESPackage* value, bool flag) {
    assert(who->pCurrentProcess == this && value == pack && !flag);
    ++assigned;
}
struct ProcessLists {
    BSSimpleList<TESObjectREFR*> m_kObjectReferenceList;
    void UpdateFollowerTempList();
};
'''

CASES = r'''
int main() {
    Actor a, b, c;
    PlayerCharacter player;
    _g_thePlayer = &player;
    TESObjectREFR other;
    ProcessLists lists;
    lists.UpdateFollowerTempList();
    auto& refs = lists.m_kObjectReferenceList;
    refs.m_item = &other;
    refs.m_pkNext = new BSSimpleList<TESObjectREFR*>;
    refs.m_pkNext->m_item = &a;
    assert(!a.GetCurrentPackageTarget());
    lists.UpdateFollowerTempList();
    BaseProcess ai{};
    a.pCurrentProcess = &ai;
    ai.m_kProcessData.pTarget = &b;
    assert(a.GetCurrentPackageTarget()==&b);
    lists.UpdateFollowerTempList();
    TESPackage pack{Travel};
    ai.pack = &pack;
    a.loading = true;
    lists.UpdateFollowerTempList();
    a.loading = false;
    for (auto* item : {static_cast<TESObjectREFR*>(nullptr), &other,
                       static_cast<TESObjectREFR*>(&player)}) {
        ai.m_kProcessData.pTarget = item;
        lists.UpdateFollowerTempList();
    }
    assert(!a.extra.extra && !a.marks && !ai.assigned);
    ai.m_kProcessData.pTarget = &b;
    pack.type = Escort;
    lists.UpdateFollowerTempList();
    assert(ai.assigned==1 && !a.marks);
    pack.type = Travel;
    lists.UpdateFollowerTempList();
    auto* head = a.extra.extra->list;
    assert(head->m_item == &b && !head->m_pkNext && a.marks==1);
    lists.UpdateFollowerTempList();
    assert(!head->m_pkNext && a.marks==2);
    a.AddFollower(&player);
    a.AddFollower(&c);
    a.AddFollower(&b);
    assert(a.marks==5 && head == a.extra.extra->list);
    assert(head->m_item==&c && head->m_pkNext->m_item==&b && !head->m_pkNext->m_pkNext);
    b.extra.AddFollower(&player);
    assert(!b.extra.extra);
    b.extra.AddFollower(nullptr);
    assert(b.extra.extra && !b.extra.extra->list->m_item);
}
'''

if __name__ == '__main__':
    run()
