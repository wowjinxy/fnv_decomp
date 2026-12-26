#include "fnv_win32_hk_ptr_lookup.h"
#include "fnv_win32_hk_sections.h"
#include "hkArray.h"
#include "hkMemoryRouter.h"

#include "fnv_win32_hk_default_error.h"
#include "fnv_win32_hk_tracer.h"
#include "fnv_win32_hk_format.h"
#include <cstring>

// @fnv 0x00d2b3b0
hkBool FnvHkDefaultError::isEnabled(int id) {
    FUN_00cb1930_t view{reinterpret_cast<int*>(filters.m_uiStandInValue),
                        filters.m_iValueAfterStandIn, filters.m_iPairCount};
    return view.LookupHashEntry(id, 0) == 0;
}

// @fnv 0x00d2b3d0
void FnvHkDefaultError::enableAll() { filters.clear(); }

// @fnv 0x00d2b5b0
void FnvHkDefaultError::endSection() { --ids.count; }

// @fnv 0x00d2b5c0
void FnvHkDefaultError::setEnabled(int id, hkBool enabled) {
    if (enabled)
        filters.hkMapBase_unsigned_long_unsigned_long_hkMapOperations_unsigned_long_remove(id);
    else
        filters.insert(hkMemoryRouter::getInstance().heap(), id, 1);
}

// @fnv 0x00d2b600
void FnvHkDefaultError::beginSection(int id, const char*) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (ids.count == (ids.capacity & 0x3fffffffu))
        hkArrayUtil::_reserveMore(heap, &ids, sizeof(int));
    ids.data[ids.count++] = id;
}

// @fnv 0x00d2b640
FnvHkDefaultError::FnvHkDefaultError(FnvHavok::ErrorReport report, void* object) {
    filters = {0, 0, -1};
    filters.reservePairs(hkMemoryRouter::getInstance().heap(), 0);
    ids = {nullptr, 0, 0x80000000u};
    callback = report;
    user = object;
}

// @fnv 0x00d2b6b0
FnvHkDefaultError::~FnvHkDefaultError() {
    auto& heap = hkMemoryRouter::getInstance().heap();
    ids.count = 0;
    if (!(ids.capacity & 0x80000000u))
        heap.bufFree(ids.data, (ids.capacity & 0x3fffffffu) * 4);
    ids = {nullptr, 0, 0x80000000u};
    filters.release(hkMemoryRouter::getInstance().heap());
}

// D2B710: deleting destructor receives the unmasked allocation size.
void FnvHkDefaultError::operator delete(void* p) noexcept {
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(p) + 4, sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(p, bytes);
}

// @fnv 0x00d2b4f0
int FnvHkDefaultError::message(int type, int id, const char* text, const char* file, int line) {
    if (id == -1 && ids.count)
        id = ids.data[ids.count - 1];
    if (!isEnabled(id))
        return 0;
    const char* names[] = {"Report", "Warning", "Assert", "Error"};
    const bool stop = type == MESSAGE_ASSERT || type == MESSAGE_ERROR;
    showMessage(unsigned(type) < 4 ? names[type] : "", id, text, file, line, stop);
    return stop;
}

// @fnv 0x00d2b3e0
void FnvHkDefaultError::showMessage(const char* what, int id, const char* text,
                                    const char* file, int line, bool trace) {
    char buffer[2048];
    if (!id && !file)
        hkString_snprintf(buffer, sizeof(buffer), "%s\n", text);
    else
        hkString_snprintf(buffer, sizeof(buffer), "%s(%d): [0x%08X] %s : %s\n", file, line, id, what, text);
    buffer[2047] = 0;
    callback(buffer, user);
    if (trace) {
        unsigned frames[20];
        int count = FnvHkTrace::acquire()->capture(frames, 20);
        if (count > 2) {
            callback("Stack trace is:\n", user);
            FnvHkTrace::instance->dump(frames + 2, count - 2, callback, user);
        }
    }
}
