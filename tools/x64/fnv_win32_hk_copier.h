#pragma once
#include "hkReferencedObject.h"
#include "fnv_win32_hk_layout.h"
#include "fnv_win32_hk_ptr_lookup.h"

#include "hkOArchive.h"
// Body and extras still declare their parameter as Scratch16*.
struct Scratch16 { hkOArchive archive; };
static_assert(sizeof(Scratch16) == 16 && offsetof(Scratch16, archive) == 0);
struct VtableClassReg;
struct LoadedObjectReg;

struct FUN_00e04920_cls : hkReferencedObject {
    StructureLayoutRules input, output;
    int flags;
    unsigned char m_flag14;

    FUN_00e04920_cls(const StructureLayoutRules&, const StructureLayoutRules&, int);
    ~FUN_00e04920_cls() override;
    static void operator delete(void*) noexcept;

    // 010EA3B0: three inherited slots, then E04920, E032D0 and DC1660.
    virtual int hkObjectCopier_copyObject(unsigned, unsigned, unsigned, unsigned, unsigned);
    virtual int compatible(const void*, const void*);
    virtual const void* original(const void* value) { return value; }

    unsigned hkObjectCopier_saveBody(unsigned, unsigned, Scratch16*, unsigned);
    unsigned hkObjectCopier_saveExtras(unsigned, unsigned, Scratch16*, unsigned, unsigned, unsigned, unsigned);
};
static_assert(sizeof(FUN_00e04920_cls) == 24);
static_assert(offsetof(FUN_00e04920_cls, input) == 8);
static_assert(offsetof(FUN_00e04920_cls, output) == 12);
static_assert(offsetof(FUN_00e04920_cls, flags) == 16);
static_assert(offsetof(FUN_00e04920_cls, m_flag14) == 20);

void* Object_ProcessEntries_00e4afe0(const void*, const hkClass&, FUN_00cb18f0_t*,
                                   VtableClassReg*, LoadedObjectReg*, int);
