#include "fnv_win32_hk_ptr_lookup.h"
#include "fnv_win32_hk_sections.h"
#include "hkArray.h"
#include "hkMemoryRouter.h"

struct FnvHkDefaultError {
    void* table;
    unsigned short sizeFlags, refs;
    FUN_00cb18f0_t filters;
    struct Sections {
        int* data;
        int count;
        unsigned capacity;
    } ids;
    int callback, user;

    unsigned char* isEnabled(unsigned char* out, int id);
    void enableAll();
    void setEnabled(int id, char enabled);
    void sectionBegin(int id, const char*);
    void sectionEnd();
    FnvHkDefaultError* init(int, int);
    void shutdown();
    void* destroy(unsigned char);
};
static_assert(sizeof(FnvHkDefaultError) == 0x28 && offsetof(FnvHkDefaultError, filters) == 8);
static_assert(offsetof(FnvHkDefaultError, ids) == 0x14 && offsetof(FnvHkDefaultError, callback) == 0x20);

// @fnv 0x00d2b3b0
unsigned char* FnvHkDefaultError::isEnabled(unsigned char* out, int id) {
    FUN_00cb1930_t view{reinterpret_cast<int*>(filters.m_uiStandInValue),
                        filters.m_iValueAfterStandIn, filters.m_iPairCount};
    *out = view.LookupHashEntry(id, 0) == 0;
    return out;
}

// @fnv 0x00d2b3d0
void FnvHkDefaultError::enableAll() { filters.clear(); }

// @fnv 0x00d2b5b0
void FnvHkDefaultError::sectionEnd() { --ids.count; }

// @fnv 0x00d2b5c0
void FnvHkDefaultError::setEnabled(int id, char enabled) {
    if (enabled)
        filters.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(id);
    else
        filters.insert(hkMemoryRouter::getInstance().heap(), id, 1);
}

// @fnv 0x00d2b600
void FnvHkDefaultError::sectionBegin(int id, const char*) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (ids.count == (ids.capacity & 0x3fffffffu))
        hkArrayUtil::_reserveMore(heap, &ids, sizeof(int));
    ids.data[ids.count++] = id;
}

// The two tables remain explicit full-link dependencies.
extern char DAT_010ce5d4[];
extern int DAT_0102e388;

// @fnv 0x00d2b640
FnvHkDefaultError* FnvHkDefaultError::init(int report, int object) {
    refs = 1;
    table = DAT_010ce5d4;
    filters = {0, 0, -1};
    filters.reservePairs(hkMemoryRouter::getInstance().heap(), 0);
    ids = {nullptr, 0, 0x80000000u};
    callback = report;
    user = object;
    return this;
}

// @fnv 0x00d2b6b0
void FnvHkDefaultError::shutdown() {
    auto& heap = hkMemoryRouter::getInstance().heap();
    ids.count = 0;
    if (!(ids.capacity & 0x80000000u))
        heap.bufFree(ids.data, (ids.capacity & 0x3fffffffu) * 4);
    ids = {nullptr, 0, 0x80000000u};
    filters.release(hkMemoryRouter::getInstance().heap());
    table = &DAT_0102e388;
}

// @fnv 0x00d2b710
void* FnvHkDefaultError::destroy(unsigned char flags) {
    shutdown();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, sizeFlags);
    return this;
}
