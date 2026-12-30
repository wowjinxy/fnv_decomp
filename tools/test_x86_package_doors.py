"""Exercise Win32 package actions and ownership of linked door lock changes."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    records = source('src/fallout_shared/extradataobjects.cpp')
    extras = source('src/fallout_shared/extradatalist.cpp')
    package = source('src/fallout_shared/package.cpp')
    check('linked_locks', r'''
#include <cassert>
#include <new>
#include "fnv_win32_lock_data.h"
struct BSExtraData { unsigned pad[3]; };
struct ExtraLock : BSExtraData {
    LockExtraData* pLock;
    explicit ExtraLock(LockExtraData* value) : pLock(value) {}
    void Lock();
    void Unlock();
};
struct ExtraDataList {
    ExtraLock* entry;
    BSExtraData* GetExtraData(unsigned char id) { assert(id == 0x2a); return entry; }
    LockExtraData* GetLock();
    void AddExtra(ExtraLock* p) { assert(!entry); entry = p; }
    ExtraLock* SetLockData(LockExtraData*);
};
#include "fnv_win32_lock_records.inl"
struct TESObjectREFR;
struct Link { TESObjectREFR* m_pLinkedDoorReference; };
struct TESObjectREFR {
    ExtraDataList m_Extra;
    Link* teleport;
    unsigned changed;
    Link* GetTeleport() { return teleport; }
    BSExtraData* GetExtraData(unsigned char id) const { assert(id == 0x2a); return m_Extra.entry; }
    void MarkAsModified(unsigned mask) { assert(mask == 0x1000); ++changed; }
    LockExtraData* GetLock();
    LockExtraData* TESObjectREFR_AddLock();
    ExtraLock* FindExtraLock();
    void TESObjectREFR_AddLockChange();
    void Lock();
    void Unlock();
};
#include "fnv_win32_package_locks.inl"
''' + '\n'.join([method(records, 'void LockExtraData::SetLocked('),
                 method(records, 'void ExtraLock::Lock('),
                 method(records, 'void ExtraLock::Unlock('),
                 method(extras, 'LockExtraData* ExtraDataList::GetLock(')]) + r'''
int main() {
    TESObjectREFR a{}, b{}, c{};
    Link toB{&b}, toC{&c}, empty{};
    a.Lock();
    a.teleport = &empty;
    a.Unlock();
    assert(!a.GetLock() && !a.FindExtraLock() && !a.changed);
    LockExtraData first, other;
    first.cFlags = 0x74;
    first.m_uiLockDifficulty = 9;
    first.m_uiLockValue = 77;
    other.cFlags = 0x30;
    other.m_uiLockDifficulty = 7;
    ExtraLock x(&first), y(&other);
    a.teleport = &toB;
    b.m_Extra.entry = &y;
    assert(a.GetLock() == &other && a.FindExtraLock() == &y);
    a.Lock();
    assert(other.cFlags == 0x31 && other.m_uiLockDifficulty == 7 && !a.changed && b.changed == 1);
    a.m_Extra.entry = &x;
    a.Lock();
    assert(first.cFlags == 0x75 && a.GetLock() == &first && a.changed == 1);
    a.Unlock();
    assert(first.cFlags == 0x74 && !first.m_uiLockDifficulty && first.m_uiLockValue == 77);
    assert(a.changed == 2 && b.changed == 1 && other.cFlags == 0x31);
    x.pLock = nullptr;
    assert(a.FindExtraLock() == &x && a.GetLock() == &other);
    a.m_Extra.entry = b.m_Extra.entry = nullptr;
    b.teleport = &toC;
    c.m_Extra.entry = &y;
    assert(!a.GetLock() && a.FindExtraLock() == &y);
    a.Unlock();
    assert(other.cFlags == 0x30 && !other.m_uiLockDifficulty);
    assert(a.changed == 2 && b.changed == 1 && !c.changed);
    auto* own = b.TESObjectREFR_AddLock();
    assert(own && own != &other && b.GetLock() == own && c.GetLock() == &other);
    assert(!own->m_uiLockState && !own->pKey && !own->cFlags);
    assert(!own->m_uiLockDifficulty && !own->m_uiLockValue);
    auto* entry = b.FindExtraLock();
    own->m_uiLockDifficulty = 17;
    assert(b.TESObjectREFR_AddLock() == own && own->m_uiLockDifficulty == 17);
    auto* replacement = new LockExtraData;
    assert(b.m_Extra.SetLockData(replacement) == entry);
    assert(b.GetLock() == replacement);
    delete replacement;
    delete entry;
}
''', headers=['include/LOCK_LEVEL.h'])
    check('package_doors', r'''
#include <cassert>
struct TESObjectREFR {
    bool cell = true;
    mutable int read = 0;
    int loc[2] = {1, 2};
    int* GetParentCell() { return cell ? loc : nullptr; }
    const int* GetPos() const { return &loc[read++ % 2]; }
};
struct TESPackage {
    unsigned PackData;
    bool blocked, near;
    bool IsPackageBlockingGreeting() { return blocked; }
    bool IsActorWithinPackageRadius(TESObjectREFR*, bool a, float b, bool c) {
        assert(!a && b == -1 && !c); return near;
    }
    bool TESPackage_GetLockDoorsAtStart();
    bool GetUnlockDoorsAtStart();
    bool GetLockDoorsAtLocation();
    bool GetUnlockDoorsAtLocation();
};
''' + '\n'.join(method(package, 'bool TESPackage::' + name + '(')
                for name in ('TESPackage_GetLockDoorsAtStart', 'GetUnlockDoorsAtStart',
                             'GetLockDoorsAtLocation', 'GetUnlockDoorsAtLocation')) + r'''
struct LowProcess {
    TESPackage* pkg;
    bool active;
    bool IsAnimationStateActive() { return active; }
    void SetAnimationStateActive(bool set) { active = set; }
    TESPackage* GetCurrentPackage() { return pkg; }
    static bool HandlePackageLocationLoaded(TESObjectREFR*, long) { return true; }
    static bool HandlePackageTargetLoaded(TESObjectREFR*, long) { return false; }
};
struct Actor : TESObjectREFR {
    LowProcess* pCurrentProcess;
    bool skip;
    bool HasHealth(bool b) { assert(!b); return skip; }
    void RefreshPackageState();
};
struct Save {
    bool loading;
    bool BGSSaveLoadGame_GetSaveGameLoading() { return loading; }
} save, *g_BGSSaveLoadGame = &save;
struct TESDataHandler {
    Actor* actor;
    int calls;
    LowProcess* swap;
    void GetReferencesInArea(int* cell, int a, float r, int b, float s,
                             bool (__cdecl *cb)(TESObjectREFR*, long), long id) {
        assert(cell == actor->loc && a == 2 && b == 1 && r == 5000 && s == 5000);
        assert(reinterpret_cast<Actor*>(id) == actor);
        calls = calls * 10 + (cb(nullptr, id) ? 1 : 2);
        if (swap) actor->pCurrentProcess = swap;
    }
} handler, *g_dataHandler = &handler;
#include "fnv_win32_package_doors.inl"
int main() {
    Actor a{};
    handler.actor = &a;
    a.RefreshPackageState();
    LowProcess p{}, after{};
    a.pCurrentProcess = &p;
    a.RefreshPackageState();
    TESPackage pkg{0x168, false, true};
    p.pkg = &pkg;
    save.loading = true;
    a.RefreshPackageState();
    save.loading = false;
    a.skip = true;
    a.RefreshPackageState();
    a.skip = false;
    a.cell = false;
    a.RefreshPackageState();
    a.cell = true;
    pkg.blocked = true;
    a.RefreshPackageState();
    assert(!a.read && !handler.calls);
    pkg.blocked = false;
    for (int mask = 0; mask < 512; ++mask) {
        pkg.PackData = mask;
        for (int state = 0; state < 4; ++state) {
            p.active = (state & 1) != 0;
            pkg.near = (state & 2) != 0;
            int expected = mask & 8 ? 1 : mask & 64 ? 2 : 0;
            int end = mask & 32 ? 1 : mask & 256 ? 2 : 0;
            if (state == 2 && end) expected = expected * 10 + end;
            handler.calls = 0;
            a.RefreshPackageState();
            assert(handler.calls == expected);
            assert(p.active == ((state & 1) || (state == 2 && end == 1)));
        }
    }
    pkg = {32, false, true};
    handler.swap = &after;
    p.active = false;
    a.RefreshPackageState();
    assert(!p.active && after.active);
}
''')


if __name__ == '__main__':
    run()
