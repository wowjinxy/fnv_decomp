"""Exercise the PC base-versus-extra rank rules with signed bytes."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    getter = method(source('src/fallout_shared/extradatalist.cpp'),
                    'ExtraFactionChanges* ExtraDataList::GetFactionChangesExtra(')
    check('actor_factions', r'''
#include <cassert>
struct TESFaction {};
struct FactionReaction { TESFaction* pFaction; char m_ucRank; };
struct Link { FactionReaction* m_item; Link* m_pkNext; };
struct TESActorBaseData {
    Link listFactions;
    bool HasFaction(TESFaction*);
};
struct Base : TESActorBaseData {};
struct BSExtraData {};
struct ExtraFactionChanges : BSExtraData {
    Link* m_pFactionChanges;
    bool HasMatchingValue(TESFaction*);
    bool HasActiveRank(TESFaction*);
};
struct ExtraDataList {
    ExtraFactionChanges* changes;
    BSExtraData* GetExtraData(unsigned char type) { assert(type == 0x5e); return changes; }
    ExtraFactionChanges* GetFactionChangesExtra();
};
struct Actor {
    Base base;
    ExtraDataList extras;
    Base* GetActorBase() { return &base; }
    ExtraDataList* GetExtraData() { return &extras; }
    bool HasFaction(TESFaction*);
};
#include "fnv_win32_faction_ranks.inl"
#include "fnv_win32_actor_factions.inl"
''' + getter + r'''
int main() {
    TESFaction a, b, other;
    Actor actor{};
    assert(!actor.HasFaction(&a));
    FactionReaction member{&a, -1}, edit{&a, 0}, join{&a, 3}, different{&other, -1};
    Link tail{&member, nullptr};
    actor.base.listFactions = {nullptr, &tail};
    assert(actor.HasFaction(&a) && !actor.HasFaction(&b));
    ExtraFactionChanges changes{};
    actor.extras.changes = &changes;
    assert(actor.HasFaction(&a));
    Link first{&edit, nullptr};
    changes.m_pFactionChanges = &first;
    for (int i = -128; i < 128; ++i) {
        edit.m_ucRank = char(i);
        edit.pFaction = &a;
        assert(actor.HasFaction(&a) == (i != -1));
        edit.pFaction = &b;
        assert(actor.HasFaction(&b) == (i >= 0));
        assert(actor.HasFaction(&a));
    }
    Link next{&join, nullptr};
    first = {&member, &next};
    assert(actor.HasFaction(&a));
    next.m_item = &different;
    assert(!actor.HasFaction(&a));
    first = {nullptr, &tail};
    assert(actor.HasFaction(&a));
    join.pFaction = &b;
    next.m_item = &join;
    first.m_pkNext = &next;
    assert(!actor.HasFaction(&b));
}
''')


if __name__ == '__main__':
    run()
