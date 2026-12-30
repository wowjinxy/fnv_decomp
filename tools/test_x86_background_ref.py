"""Win32 cell reference list and cross-thread background scene selection."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_background_ref import HEADER, LISTS, LOADER, MOBILE, REF, THREADS


def run():
    lists, loader, mobile, ref, threads = map(source, (LISTS, LOADER, MOBILE, REF, THREADS))
    operations = '\n'.join((
        lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):
              lists.index('// @fnv 0x00905820')],
        *(method(lists, 'template <class T> ' + sig) for sig in (
            'void BSSimpleList<T>::AddHead(', 'void BSSimpleList<T>::RemoveHead(',
            'void BSSimpleList<T>::RemoveAll(', 'BSSimpleList<T>::~BSSimpleList(')),
        method(lists, 'template<class T> void RemoveSourceItem('),
        method(lists, 'template<> bool BSSimpleList<TESObjectREFR*>::IsInList('),
        method(lists, 'template<> void BSSimpleList<TESObjectREFR*>::Remove('),
    ))
    state = loader[loader.index('namespace FnvLoading {'):loader.index(
        '#include "../../include/MEM_CONTEXT.h"', loader.index('namespace FnvLoading {'))]
    scene = '\n'.join((
        method(ref, 'NiAVObject* TESObjectREFR::Get3D()'),
        method(ref, 'NiAVObject* TESObjectREFR::Get3DSimple()'),
        method(source('src/fallout/ai/playercharacter.cpp'), 'NiNode* PlayerCharacter::GetNode('),
        method(mobile, 'int FUN_009334b0_shell::GetCellLoadState()'),
    ))
    check('background_ref', HEADER + r'''
#include <cassert>
#include <cstring>
#include <thread>
#include "BSSimpleList.h"

class NiAVObject { public: int refs; };
struct NiNode : NiAVObject {};
struct Record { char pad[0x14]; NiAVObject *first, *other; };
struct TESObjectCELL {
    bool middle;
    bool GetLowestProcessMiddleLow() { return middle; }
};
class TESObjectREFR {
public:
    Record* pLoadedData;
    NiAVObject* Get3D();
    NiAVObject* Get3DSimple();
};
struct PlayerCharacter : TESObjectREFR {
    struct { NiNode* m_pObject; } firstPersonNode;
    NiNode* GetNode(bool);
};
struct FUN_009334b0_shell : TESObjectREFR {
    TESObjectCELL* pParentCell;
    int GetCurrentProcessLevel() { return 9; }
    int GetCellLoadState();
};
struct Services {
    bool loading, sleeping, restoring, queued, near, buffered;
    int queries;
    TESObjectCELL* expected;
    bool GetLoading() { return loading; }
    bool IsSleepingOrResting() { return sleeping; }
    bool GetSaveGameLoading() { return restoring; }
    bool ModelLoader_IsReferenceQueued(void*) { ++queries; return queued; }
    bool IsCellBuffered(TESObjectCELL* cell, bool close) {
        assert(cell == expected);
        return close ? near : buffered;
    }
} svc, *g_TESSaveLoadGame=&svc, *_g_thePlayer=&svc, *g_BGSSaveLoadGame=&svc,
       *g_modelLoader=&svc, *g_TES=&svc;
''' + operations + '\n' + scene + r'''

int main()
{
    NiNode first{{5}}, third{{8}}, borrowed{{13}};
    Record view{{}, &third, &first};
    PlayerCharacter player{{nullptr}, {nullptr}};
    assert(!player.GetNode(false) && !player.GetNode(true));
    player.pLoadedData = &view;
    assert(player.GetNode(false) == &third && !player.GetNode(true));
    player.firstPersonNode.m_pObject = &first;
    TESObjectREFR_SetBackgroundLoadingRef(&player, &borrowed);
    assert(player.GetNode(false) == &borrowed && player.GetNode(true) == &first);
    std::thread([&] {
        assert(player.GetNode(false) == &third && player.GetNode(true) == &first);
    }).join();
    TESObjectREFR_SetBackgroundLoadingRef(&player, nullptr);
    assert(!player.GetNode(false) && player.GetNode(true) == &first);
    TESObjectREFR_ClearBackgroundLoadingRef();
    assert(player.GetNode(false) == &third && player.GetNode(true) == &first);
    assert(first.refs == 5 && third.refs == 8 && borrowed.refs == 13);
    NiAVObject saved{3}, temp{7}, sibling{11};
    Record data{{}, &saved, &sibling};
    TESObjectCELL cell{};
    FUN_009334b0_shell a{{&data}, &cell};
    TESObjectREFR b{nullptr}, c{&data};
    TESObjectREFR *p=&a, *q=&b, *r=&c, *empty=nullptr;
    BSSimpleList<TESObjectREFR*> list;
    assert(!list.IsInList(p) && list.IsInList(empty));
    list.AddHead(p); list.AddHead(q); list.AddHead(p);
    list.Remove(r); list.Remove(empty);
    assert(list.IsInList(p) && list.IsInList(q) && !list.IsInList(r));
    list.Remove(p);
    assert(list.m_item == q && list.m_pkNext->m_item == p);
    list.AddHead(r);
    list.Remove(q);
    assert(!list.IsInList(q) && list.m_item == r && list.m_pkNext->m_item == p);
    list.Remove(p); list.Remove(r);
    assert(!list.m_item && !list.m_pkNext);

    assert(!TESObjectREFR_GetBackgroundLoadingRef() && !b.Get3D());
    assert(a.Get3D() == &saved && a.Get3DSimple() == &saved);
    TESObjectREFR_SetBackgroundLoadingRef(p, &temp);
    assert(a.Get3D() == &temp && c.Get3DSimple() == &saved);
    std::thread worker([&]{
        assert(!TESObjectREFR_GetBackgroundLoadingRef() && a.Get3D() == &saved);
        TESObjectREFR_SetBackgroundLoadingRef(q, &sibling);
        assert(b.Get3DSimple() == &sibling && a.Get3D() == &saved);
        TESObjectREFR_ClearBackgroundLoadingRef();
        assert(!b.Get3D() && !FnvLoading::current.node);
    });
    worker.join();
    assert(TESObjectREFR_GetBackgroundLoadingRef() == p && a.Get3DSimple() == &temp);

    svc.expected=&cell;
    svc.sleeping=true;
    assert(a.GetCellLoadState() == 9);
    svc.loading=true; svc.near=true;
    assert(a.GetCellLoadState() == 0 && !svc.queries);
    TESObjectREFR_SetBackgroundLoadingRef(p, nullptr);
    assert(!a.Get3D() && !a.Get3DSimple());
    assert(a.GetCellLoadState() == 3 && svc.queries == 1);
    svc.near=false; svc.buffered=true;
    assert(a.GetCellLoadState() == 2);
    svc.queued=true;
    assert(a.GetCellLoadState() == 1 && svc.queries == 3);
    svc.queued=false; svc.restoring=true;
    assert(a.GetCellLoadState() == 1 && svc.queries == 3);
    svc.restoring=false; svc.buffered=false; cell.middle=true;
    assert(a.GetCellLoadState() == 2);
    a.pParentCell=svc.expected=nullptr;
    assert(a.GetCellLoadState() == 3);
    TESObjectREFR_ClearBackgroundLoadingRef();
    assert(!TESObjectREFR_GetBackgroundLoadingRef() && !FnvLoading::current.node);
    assert(a.Get3DSimple() == &saved && data.other == &sibling);
    assert(saved.refs == 3 && temp.refs == 7 && sibling.refs == 11);
}
''', headers=('include/BSSimpleList.h',), companions=(
        HEADER + state, HEADER + method(threads, 'void* __cdecl TESObjectREFR_GetBackgroundLoadingRef()')))


if __name__ == '__main__':
    run()
