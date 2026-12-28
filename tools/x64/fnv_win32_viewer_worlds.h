#pragma once
#include <cstddef>
#include <new>
#include "hkArray.h"
#include "fnv_win32_hk_context_view.h"
#include "fnv_win32_hk_world_listeners.h"
#include "hkpEntityListener.h"
#include "hkpWorldPostSimulationListener.h"

namespace FnvPhysics {
void attach(hkpWorld*, hkpWorldPostSimulationListener*);
void detach(hkpWorld*, hkpWorldPostSimulationListener*);

// D65970 and D68E60 visit active, inactive, then fixed islands.
// Non-owning views keep the world header out of the viewer translation units.
struct ViewerIsland {
    char prefix[0x48];
    hkArrayBase<hkpEntity*> entities;
};
struct ViewerWorld {
    char prefix[0x20];
    ViewerIsland* fixed;
    void* reserved;
    hkArrayBase<ViewerIsland*> active, inactive;
};
struct ViewerRecord {
    hkpWorld* world;
    hkArrayBase<void*> ids;
};
static_assert(offsetof(ViewerWorld, active) == 0x28 && offsetof(ViewerWorld, inactive) == 0x34);
static_assert(offsetof(ViewerIsland, entities) == 0x48);
static_assert(sizeof(ViewerRecord) == 16 && offsetof(ViewerRecord, ids) == 4);

struct ViewerWorlds {
    char prefix[0x24];
    ContextView* context;
    void* entityTable;
    void* postTable;
    hkArrayBase<ViewerRecord*> records;

    hkpEntityListener* entities() {
        return reinterpret_cast<hkpEntityListener*>(&entityTable);
    }
    hkpWorldPostSimulationListener* post() {
        return reinterpret_cast<hkpWorldPostSimulationListener*>(&postTable);
    }
    void visit(ViewerIsland* island) {
        for (int i = 0; i < island->entities.getSize(); ++i)
            entities()->EntityAddedCallback(island->entities[i]);
    }
    void add(hkpWorld* world) {
        FnvWorld::addEntityListener(world, entities());
        attach(world, post());
        auto* entry = new (hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(ViewerRecord)))
            ViewerRecord{world};
        auto& heap = hkMemoryRouter::getInstance().heap();
        if (records.getSize() == (records.m_iCapacityState & 0x3fffffff))
            hkArrayUtil::_reserveMore(heap, &records, sizeof(entry));
        records.m_data[records.m_iElementCount++] = entry;
        auto* view = reinterpret_cast<ViewerWorld*>(world);
        for (int i = 0; i < view->active.getSize(); ++i) visit(view->active[i]);
        for (int i = 0; i < view->inactive.getSize(); ++i) visit(view->inactive[i]);
        if (view->fixed) visit(view->fixed);
    }
    void init() {
        if (context)
            for (int i = 0; i < context->worlds.getSize(); ++i) add(context->worlds[i]);
    }
    // D65FC0/D69010: reload the record after the callbacks. The display
    // owns neither the entities nor the IDs stored in the world record.
    template<class RemoveGeometries>
    void remove(int i, RemoveGeometries removeGeometries) {
        FnvWorld::removeEntityListener(records[i]->world, entities());
        detach(records[i]->world, post());
        removeGeometries(i);
        if (auto* entry = records[i]) {
            auto& heap = hkMemoryRouter::getInstance().heap();
            auto& ids = entry->ids;
            ids.m_iElementCount = 0;
            if (ids.m_iCapacityState >= 0)
                heap.bufFree(ids.m_data, (ids.m_iCapacityState & 0x3fffffff) * sizeof(void*));
            ids.m_data = nullptr;
            ids.m_iCapacityState = int(0x80000000);
            entry->~ViewerRecord();
            hkMemoryRouter::getInstance().heap().blockFree(entry, sizeof(ViewerRecord));
        }
        const int last = --records.m_iElementCount;
        if (last != i) records[i] = records[last];
    }
};
static_assert(offsetof(ViewerWorlds, entityTable) == 0x28 && offsetof(ViewerWorlds, postTable) == 0x2c);
static_assert(offsetof(ViewerWorlds, records) == 0x30 && sizeof(ViewerWorlds) == 0x3c);
}
