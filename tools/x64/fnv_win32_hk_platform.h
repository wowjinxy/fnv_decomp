#pragma once
#include "fnv_win32_hk_copier.h"
#include "fnv_win32_hk_offset_writer.h"
#include "hkArray.h"

void fnvHkComputeOffsets(const StructureLayoutRules&, hkClass*, FUN_00cb18f0_t&, int);

struct FnvHkClassCache {
    FUN_00cb18f0_t copies, processed;
    hkArrayBase<hkClass*> roots;
    FnvHkClassCache();
    ~FnvHkClassCache();
    hkClass* resolve(const void*, const StructureLayoutRules&);
};
static_assert(sizeof(FnvHkClassCache) == 36);
static_assert(offsetof(FnvHkClassCache, processed) == 12 && offsetof(FnvHkClassCache, roots) == 24);

struct hkPlatformObjectWriter : hkReferencedObject {
    explicit hkPlatformObjectWriter(const StructureLayoutRules&);
    ~hkPlatformObjectWriter() override;
    static void operator delete(void*) noexcept;
    virtual int writeObject(hkStreamWriter*, const void*, const hkClass*, void*);
    virtual int writeRaw(hkStreamWriter*, const void*, int);
    const StructureLayoutRules& layout() const;

    FUN_00e04920_cls* copier;
    FnvHkClassCache* cache;
};
static_assert(sizeof(hkPlatformObjectWriter) == 16);
static_assert(offsetof(hkPlatformObjectWriter, copier) == 8 && offsetof(hkPlatformObjectWriter, cache) == 12);
void __cdecl chasePointers(void*, void*, void*);
