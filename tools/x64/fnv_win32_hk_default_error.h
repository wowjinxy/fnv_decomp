#pragma once
#include "fnv_win32_hk_ptr_lookup.h"
#include "fnv_native_havok_base.h"
#include "hkError.h"
#include "hkBool.h"

struct FnvHkDefaultError : hkError {
    FUN_00cb18f0_t filters;
    struct Sections {
        int* data;
        int count;
        unsigned capacity;
    } ids;
    FnvHavok::ErrorReport callback;
    void* user;

    FnvHkDefaultError(FnvHavok::ErrorReport, void*);
    ~FnvHkDefaultError() override;
    static void operator delete(void*) noexcept;
    int message(int, int, const char*, const char*, int) override;
    void setEnabled(int id, hkBool enabled) override;
    hkBool isEnabled(int id) override;
    void enableAll() override;
    void beginSection(int id, const char*) override;
    void endSection() override;
    void showMessage(const char*, int, const char*, const char*, int, bool);
};
static_assert(sizeof(FnvHkDefaultError) == 0x28 && offsetof(FnvHkDefaultError, filters) == 8);
static_assert(offsetof(FnvHkDefaultError, ids) == 0x14 && offsetof(FnvHkDefaultError, callback) == 0x20);
