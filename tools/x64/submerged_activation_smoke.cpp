// Run the native TES and CELL loops; record only actor, scene and physics dispatch.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Requires Win32 and enabled assertions
#endif
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <new>
#include "ENUM_FORM_ID.h"
#include "Setting.h"
#include "TES.h"
#include "GridCellArray.h"
#include "TESBoundObject.h"
#include "TESObjectCELL.h"
#include "TESObjectREFR.h"
#include "NiNode.h"
#include "bhkWorldActivate.h"

namespace {
template<class T> struct Storage {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* get() { return reinterpret_cast<T*>(bytes); }
};

enum Cell { A, B, C, Interior, CellCount };
enum Ref { ActorRef, DoorRef, Unflagged, First, Second, RefCount };
using Link = BSSimpleList<TESObjectREFR*>;
struct Records {
    Storage<TES> world;
    Storage<GridCellArray> grid;
    Storage<TESObjectCELL> cells[CellCount];
    Storage<NiNode> roots[CellCount];
    Storage<TESBoundObject> door, other;
    Storage<TESObjectREFR> refs[RefCount];
    Storage<Link> links[6];
} records;
Storage<Setting> side;
Cell activated[16];
Ref visited[16];
unsigned activations, visits, sceneReads;
bool noScene, shrink;

// PC +0x100 is the IsActor virtual. Only the actor has a null base, so looking
// up its form type before the actor check would also fault in this fixture.
bool __fastcall IsActorCall(TESForm* form, void*)
{
    for (int i = 0; i < RefCount; ++i)
        if (form == records.refs[i].get())
        {
            assert(visits < 16);
            visited[visits++] = static_cast<Ref>(i);
            return i == ActorRef;
        }
    assert(false);
    return false;
}
}

Setting& g_011c63cc = *side.get();

NiNode* TESObjectCELL::Get3D_00545cb0()
{
    ++sceneReads;
    for (int i = 0; i < CellCount; ++i)
        if (this == records.cells[i].get())
            return noScene ? nullptr : records.roots[i].get();
    assert(false);
    return nullptr;
}

bool __cdecl bhkWorld_Activate(NiAVObject* root, bool first, bool second, bool third)
{
    assert(first && second && third);
    for (int i = 0; i < CellCount; ++i)
        if (root == records.roots[i].get())
        {
            assert(activations < 16);
            activated[activations++] = static_cast<Cell>(i);
            if (shrink && activations == 1)
                g_011c63cc.uValue.u = 2;
            return true;
        }
    assert(false);
    return false;
}

#include "submerged_activation_bodies.inl"

static void Check(std::initializer_list<Cell> expected, std::initializer_list<Ref> reads, unsigned scenes)
{
    unsigned char before[sizeof(records)];
    std::memcpy(before, &records, sizeof(records));
    auto expectedSetting = side;
    if (shrink)
        expectedSetting.get()->uValue.u = 2;
    auto& slots = records.grid.get()->cells;
    assert(slots.Side() == 5);
    GridCell snapshot[25];
    std::memcpy(snapshot, slots.Get(0, 0), sizeof(snapshot));
    activations = visits = sceneReads = 0;
    records.world.get()->TES_ActivateAllSubmergedReferencesIslands();
    assert(!std::memcmp(&records, before, sizeof(records)));
    assert(!std::memcmp(&side, &expectedSetting, sizeof(side)));
    assert(!std::memcmp(snapshot, slots.Get(0, 0), sizeof(snapshot)));
    assert(activations == expected.size() && visits == reads.size() && sceneReads == scenes);
    unsigned pos = 0;
    for (Cell cell : expected)
        assert(activated[pos++] == cell);
    pos = 0;
    for (Ref ref : reads)
        assert(visited[pos++] == ref);
}

int main()
{
    void* table[65]{};
    table[0x100 / sizeof(void*)] = reinterpret_cast<void*>(IsActorCall);
    records.door.get()->cFormType = ENUM_FORM_ID_DOOR_ID;
    records.other.get()->cFormType = ENUM_FORM_ID_STAT_ID;
    for (int i = 0; i < RefCount; ++i)
    {
        auto* ref = records.refs[i].get();
        *reinterpret_cast<void***>(ref) = table;
        ref->data.m_pPlacedObject = i == ActorRef ? nullptr : i == DoorRef ? records.door.get() : records.other.get();
        ref->iFormFlags = i == Unflagged ? 0x80 : 0xc0;
    }

    auto* world = records.world.get();
    auto* grid = records.grid.get();
    world->pGridCellA = grid;
    // Construct only the real native slot owner, not the renderer-dependent grid.
    auto* slots = new (&grid->cells) FnvStartup::WorldGridSlots(5);
    grid->iDimension = slots->Side();
    for (auto& cell : records.cells)
        cell.get()->references.m_item = records.refs[First].get();
    slots->Set(0, 0, records.cells[A].get());
    slots->Set(0, 2, records.cells[B].get());
    slots->Set(1, 0, records.cells[C].get());
    slots->Set(1, 1, records.cells[A].get());
    slots->Set(2, 1, records.cells[B].get());
    slots->Set(2, 2, records.cells[C].get());
    slots->Set(0, 3, records.cells[Interior].get());
    slots->Set(3, 0, records.cells[Interior].get());

    g_011c63cc.uValue.u = 3;
    world->pInteriorCell = records.cells[Interior].get();
    Check({Interior}, {First}, 2);
    world->pInteriorCell = nullptr;
    Check({A, B, C, A, B, C}, {First, First, First, First, First, First}, 12);
    shrink = true; // 0045CDA0 reloads the setting in both loop conditions.
    Check({A, C, A}, {First, First, First}, 6);
    assert(g_011c63cc.GetUInt() == 2);
    shrink = false;
    g_011c63cc.uValue.u = 0;
    Check({}, {}, 0);

    // Two accepted references activate the same CELL root twice. A null item
    // terminates the walk even though there is another valid node beyond it.
    world->pInteriorCell = records.cells[Interior].get();
    auto* link = &world->pInteriorCell->references;
    link->m_item = records.refs[ActorRef].get();
    TESObjectREFR* items[] = {records.refs[DoorRef].get(), records.refs[Unflagged].get(),
                              records.refs[First].get(), records.refs[Second].get(), nullptr, records.refs[First].get()};
    for (unsigned i = 0; i < 6; ++i)
    {
        link->m_pkNext = records.links[i].get();
        link = link->m_pkNext;
        link->m_item = items[i];
    }
    Check({Interior, Interior}, {ActorRef, DoorRef, Unflagged, First, Second}, 4);
    noScene = true;
    Check({}, {ActorRef, DoorRef, Unflagged, First, Second}, 2);
    slots->~WorldGridSlots();
    std::puts("Win32 submerged activation: interior, live grid bounds, order, CELL filters, scene and storage passed");
}
