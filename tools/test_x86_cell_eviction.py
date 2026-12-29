"""Run the PC cell eviction paths with controlled grid, renderer and unload observers."""
from pathlib import Path

from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_cell_eviction import WORLD, RESET


def run():
    world = source(WORLD)
    assert '#include "fnv_win32_cell_eviction.inl"' in world
    assert '->RemoveCell(' not in world
    assert '::g_TES->iCurrentGridY = 0x7fffffff;' in source(RESET)
    settings = Path(__file__).parent / 'x64'
    lists = source('src/bscore/bssimplelist.cpp')
    access = (settings / 'fnv_worldspace_access.inl').read_text()
    cache = (settings / 'fnv_native_cell_buffers.inl').read_text()
    check('cell_eviction', '\n'.join([
        PREFIX,
        lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):
              lists.index('// Initializes m_item from item')],
        method(lists, 'template <class T> void BSSimpleList<T>::RemoveAll('),
        method(lists, 'template <class T> BSSimpleList<T>::~BSSimpleList('),
        method(access, 'TESObjectCELL* TES::GetInteriorCell('),
        method(access, 'TESWorldSpace* TES::GetParentWorldSpace('),
        cache[cache.index('bool TES::ContainsCell('):cache.index('bool TES::IsExteriorBuffered(')],
        method(cache, 'void TES::UpdateExteriorCellBuffer('),
        method(world, 'bool TES::IsCellBuffered('),
        (settings / 'fnv_win32_cell_eviction.inl').read_text().split('// @fnv 0x00557090')[1],
        method(world, 'bool TES::TES_ClearOldestBufferedCell('),
        TEST,
    ]))


PREFIX = r'''
#include <cassert>
#include <string>
#include "BSSimpleList.h"
#include "RecursiveSpinLock.h"
#include "fnv_world_grid.h"
#include "fnv_cell_buffers.h"

static std::string events;
struct Setting { unsigned n; unsigned GetUInt() { return n; } } g_011c3c90{36}, g_011c3e38{3};
struct Terrain { void UnloadAll_006fce00() { events += 'T'; } };
struct TESWorldSpace {
    Terrain* terrain;
    Terrain* GetWorldTerrainManager() { return terrain; }
};
class TESObjectCELL {
public:
    char id;
    unsigned char cCellState = 0;
    TESWorldSpace* world = nullptr;
    RecursiveSpinLock referenceLock;
    bool IsRefListLocked();
    TESWorldSpace* GetParentWorldSpace() { return world; }
    int GetCellGridX() { return 0; }
    int GetCellGridY() { return 0; }
};
struct Grid {
    FnvStartup::WorldGridSlots cells{5};
    unsigned GetGridDimension() { return cells.Side(); }
    void DetachAllCells() { events += 'D'; }
} grid;
static TESObjectCELL** observed;
static bool alreadyCleared;
struct Handler {
    void UnloadCell(TESObjectCELL* p) {
        if (observed) assert(*observed == (alreadyCleared ? nullptr : p));
        events += p->id;
    }
} handler, *g_dataHandler = &handler;
void BSShaderManager_SetProjectedShadowMaskTexture(void* p) { assert(!p); events += 'S'; }
void GridCellArray_SetRecreateCanopyShadowMaskTexture(unsigned v) { assert(v == 1); events += 'M'; }
void* BSAudio_QInstance() { events += 'Q'; return nullptr; }

struct TES {
    Grid* pGridCellA = &grid;
    TESObjectCELL* pInteriorCell = nullptr;
    TESWorldSpace* pWorldSpace = nullptr;
    TESObjectCELL* pInteriorBuffer[3]{};
    TESObjectCELL* pExteriorBuffer[36]{};
    BSSimpleList<TESObjectCELL*> listLastLoadedExteriors;
    int iCurrentGridX = 0, iCurrentQueuedX = 0, iCurrentQueuedY = 0;
    bool bFadeWhenLoading = false, bUpdateGridString = false;
    TESObjectCELL* GetInteriorCell();
    TESWorldSpace* GetParentWorldSpace();
    bool ContainsCell(TESObjectCELL*);
    bool IsInteriorBuffered(TESObjectCELL*);
    bool IsCellBuffered(TESObjectCELL*, bool);
    void UpdateExteriorCellBuffer();
    void DetachGridCells();
    unsigned FreeInteriorBuffer(bool);
    unsigned FreeExteriorBuffer(bool, TESWorldSpace*);
    void TES_ClearAllCells(int, int);
    bool TES_ClearOldestBufferedCell();
    void RemoveCellFromInteriorBuffer(TESObjectCELL*);
};
'''


TEST = r'''
int main() {
    TESObjectCELL a{'a'}, b{'b'}, c{'c'}, d{'d'};
    Terrain terrain;
    TESWorldSpace first{&terrain}, second{};
    a.world = b.world = &first;
    c.world = &second;
    auto expect = [](const char* s) { assert(events == s); events.clear(); };

    {
        TES w;
        assert(!w.TES_ClearOldestBufferedCell());
        w.pInteriorBuffer[2] = &a;
        a.referenceLock.m_uiOwningThreadID = 99;
        observed = &w.pInteriorBuffer[2];
        alreadyCleared = true;
        assert(w.TES_ClearOldestBufferedCell());
        expect("a"); // Single interior choice does not use the bulk lock filter.
        observed = nullptr;
        w.pExteriorBuffer[35] = &a;
        w.pExteriorBuffer[25] = &b;
        assert(!w.TES_ClearOldestBufferedCell());
        assert(w.pExteriorBuffer[25] == &b);
        w.pInteriorCell = &c;
        assert(w.TES_ClearOldestBufferedCell());
        assert(!w.pExteriorBuffer[25] && w.pExteriorBuffer[35] == &a);
        expect("b");
        w.pInteriorBuffer[2] = &c;
        w.pInteriorBuffer[0] = &d;
        assert(w.TES_ClearOldestBufferedCell() && w.pInteriorBuffer[2] == &c);
        expect("d");
        w.pWorldSpace = &first;
        w.pExteriorBuffer[0] = &b;
        w.pExteriorBuffer[24] = &d;
        assert(w.TES_ClearOldestBufferedCell());
        expect("DSMbT");
        assert(w.pExteriorBuffer[24] == &d && !w.pExteriorBuffer[0]);
        d.cCellState = 5;
        assert(!w.TES_ClearOldestBufferedCell());
        d.cCellState = 6;
        assert(!w.TES_ClearOldestBufferedCell());
        d.cCellState = 4;
        assert(w.TES_ClearOldestBufferedCell());
        expect("DSMdT");
        a.referenceLock.m_uiOwningThreadID = 0;
    }
    {
        TES w;
        w.pWorldSpace = &first;
        w.pExteriorBuffer[0] = &a;
        w.pExteriorBuffer[25] = &b;
        w.pExteriorBuffer[26] = &c;
        b.referenceLock.m_uiOwningThreadID = 99;
        observed = &w.pExteriorBuffer[0];
        alreadyCleared = false;
        assert(w.FreeExteriorBuffer(false, &first) == 1);
        observed = nullptr;
        assert(w.pExteriorBuffer[25] == &b && w.pExteriorBuffer[26] == &c);
        expect("aT");
        b.referenceLock.m_uiOwningThreadID = 0;
        w.pWorldSpace = &second;
        assert(w.FreeExteriorBuffer(false, nullptr) == 2);
        expect("bc");
    }

    for (bool keep : {false, true}) {
        TES w;
        w.listLastLoadedExteriors.m_item = &a;
        w.listLastLoadedExteriors.m_pkNext = new BSSimpleList<TESObjectCELL*>();
        w.listLastLoadedExteriors.m_pkNext->m_item = &b;
        w.pInteriorCell = &a;
        w.pInteriorBuffer[1] = &b;
        w.pExteriorBuffer[0] = &d;
        w.TES_ClearAllCells(0, keep);
        expect("DSMQdab");
        assert(w.pInteriorCell == (keep ? &a : nullptr) && w.bFadeWhenLoading);
        assert(!w.listLastLoadedExteriors.m_pkNext && !w.listLastLoadedExteriors.m_item);
    }
    {
        TES w;
        w.pInteriorCell = w.pInteriorBuffer[0] = &a;
        w.pInteriorBuffer[1] = &b;
        w.pInteriorBuffer[2] = &c;
        b.referenceLock.m_uiOwningThreadID = 3;
        w.TES_ClearAllCells(1, 0);
        expect("DSMQc");
        assert(w.pInteriorCell == &a && w.pInteriorBuffer[1] == &b);
        b.referenceLock.m_uiOwningThreadID = 0;
        w.TES_ClearAllCells(0, 0);
        expect("DSMQab");
        w.TES_ClearAllCells(1, 0);
        expect("Q");
        w.pInteriorBuffer[0] = &a;
        w.pInteriorBuffer[1] = &b;
        w.pInteriorBuffer[2] = &c;
        w.RemoveCellFromInteriorBuffer(&b);
        assert(w.pInteriorBuffer[0] == &a && w.pInteriorBuffer[1] == &c);
        assert(!w.pInteriorBuffer[2] && w.bUpdateGridString);
        expect("b");
        g_dataHandler = nullptr;
        w.DetachGridCells();
        expect("");
    }
}
'''


if __name__ == '__main__':
    run()
