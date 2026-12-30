"""Test 005785E0 ownership and its distinct global/rank fallback chains."""
from test_x86_pair_map import check


def run():
    check('door_ownership', r'''
#include <cassert>
struct TESForm {
    virtual ~TESForm() {}
    unsigned type{};
    int GetFormType() { return type; }
};
struct TESBoundObject : TESForm {};
struct TESActorBase : TESBoundObject {};
struct TESFaction : TESForm { struct { unsigned iFlags; } data; };
struct TESGlobal {
    float value;
    int reads;
    float GetValue() { ++reads; return value; }
};
struct Actor {
    TESBoundObject* primary;
    TESBoundObject* fallback;
    TESFaction* member;
    int checks;
    unsigned GetActorUnk0148() { return reinterpret_cast<unsigned>(primary); }
    TESBoundObject* GetObjectReference() { return fallback; }
    bool HasFaction(TESFaction* f) { ++checks; return f == member; }
};
struct Extra {};
struct ExtraRank : Extra { int m_iRank; };
struct ExtraGlobal : Extra { TESGlobal* pGlobalForm; };
struct ExtraDataList {
    ExtraRank* rank;
    ExtraGlobal* global;
    int reads;
    Extra* GetExtraData(unsigned char t) {
        ++reads;
        if (t == 0x23) return rank;
        assert(t == 0x22);
        return global;
    }
};
struct TESObjectREFR;
struct Link { TESObjectREFR* m_pLinkedDoorReference; };
struct Zone { struct { char m_cRank; } Data; };
Zone sentinel{{47}};
Zone* BGSEncounterZone_GetNoZone() { return &sentinel; }
struct Cell { ExtraDataList extraData; };
struct TESObjectREFR {
    ExtraDataList m_Extra;
    TESForm* owner;
    Link* link;
    Zone* zone;
    Cell* parent;
    int ownerReads;
    TESForm* GetOwner() { ++ownerReads; return owner; }
    Link* GetTeleport() { return link; }
    Zone* FindEncounterZone() { return zone; }
    Cell* GetParentCell() { return parent; }
    int GetOwnershipRank();
    TESGlobal* GetOwnershipGlobal();
    bool CanBeUsed(Actor*,bool);
};
#include "fnv_win32_door_ownership.inl"
int main() {
    TESObjectREFR a{}, b{}, c{};
    assert(a.CanBeUsed(nullptr, false) && a.ownerReads == 1 && !a.m_Extra.reads);
    assert(a.GetOwnershipRank() == 0 && !a.GetOwnershipGlobal());
    ExtraRank local{{}, 9}, linked{{}, 7}, other{{}, 6};
    TESGlobal g{}, h{}, k{};
    ExtraGlobal gl{{}, &g}, gh{{}, &h}, gk{{}, &k};
    Link toB{&b}, toC{&c};
    Zone zone{{4}};
    Cell cell{{&other, &gk}};
    a.zone = &zone;
    a.parent = &cell;
    a.link = &toB;
    b.link = &toC;
    c.m_Extra = {&local, &gl};
    assert(a.GetOwnershipRank() == 4 && a.GetOwnershipGlobal() == &k && !c.m_Extra.reads);
    zone.Data.m_cRank = char(0xfe);
    assert(a.GetOwnershipRank() == -2);
    zone.Data.m_cRank = char(0xff);
    assert(a.GetOwnershipRank() == 6);
    a.zone = &sentinel;
    assert(a.GetOwnershipRank() == 6);
    b.m_Extra = {&linked, &gh};
    assert(a.GetOwnershipRank() == 7 && a.GetOwnershipGlobal() == &h);
    a.m_Extra = {&local, &gl};
    assert(a.GetOwnershipRank() == 9 && a.GetOwnershipGlobal() == &g);
    TESActorBase npc;
    TESBoundObject notActor;
    TESFaction faction{};
    npc.type = 42;
    faction.type = 8;
    Actor actor{nullptr, &npc, &faction};
    a.owner = &npc;
    a.ownerReads = a.m_Extra.reads = 0;
    assert(!a.CanBeUsed(nullptr, true) && a.ownerReads == 2 && a.m_Extra.reads == 2);
    assert(a.CanBeUsed(&actor, false));
    a.owner = &faction;
    assert(!a.CanBeUsed(&actor, false) && g.reads == 1);
    g.value = 1;
    assert(!a.CanBeUsed(&actor, false) && g.reads == 2);
    assert(a.CanBeUsed(&actor, true) && actor.checks == 1);
    faction.data.iFlags = 0x200;
    npc.type = 43;
    assert(a.CanBeUsed(&actor, false) && actor.checks == 2);
    actor.primary = &notActor;
    notActor.type = 42;
    assert(!a.CanBeUsed(&actor, true) && actor.checks == 2);
    actor.primary = &npc;
    npc.type = 41;
    assert(!a.CanBeUsed(&actor, true) && actor.checks == 2);
    npc.type = 42;
    actor.member = nullptr;
    assert(!a.CanBeUsed(&actor, true) && actor.checks == 3);
    a.owner = &notActor;
    assert(!a.CanBeUsed(&actor, true) && g.reads == 3);
}
''')


if __name__ == '__main__':
    run()
