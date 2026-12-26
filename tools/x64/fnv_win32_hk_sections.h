#pragma once
#include "fnv_win32_hk_string_map.h"

class hkClass;

// CB1930: unlike the string maps this is an interleaved pointer/value table.
struct FUN_00cb1930_t
{
    int* m_uiStandInValue;
    int m_iValueAfterStandIn;
    int m_iPairCount;
    int LookupHashEntry(int key, int defaultValue);
};

extern char fnvHkTypesTag[];
extern char fnvHkDataTag[];
extern char fnvHkClassNamesTag[];

struct FnvHkPendingWrite {
    void* object;
    const hkClass* type;
    void* original;
    const hkClass* originalType;
    int section;
    int offset;
};

// Prefix view only. DBE4D0 and DBDF60 own the full writer lifetime.
struct FnvHkWriterSections {
    unsigned prefix[2];
    struct { FnvHkPendingWrite* data; int count; unsigned capacity; } pending;
    unsigned otherMaps[20];
    struct { char** data; int count; unsigned capacity; } tags;
    FnvHkStringMap tagIndices;
    unsigned exportsAndContents[5];
    int objectCount, classCount;
    FUN_00cb1930_t pointers;
    FnvHkStringMap classes;

    int sectionTagToIndex(const char* tag);
    int addSection(const char* tag);
    void setSectionForClass(const hkClass* type, const char* tag);
    int findSectionFor(void* object, const hkClass* type, const char* tag);
    void addPendingWrite(void* object, const hkClass* type, void* original,
                         const hkClass* originalType, const char* tag);
};
static_assert(sizeof(FnvHkPendingWrite) == 24);
static_assert(offsetof(FnvHkWriterSections, pending) == 8);
static_assert(offsetof(FnvHkWriterSections, tags) == 0x64);
static_assert(offsetof(FnvHkWriterSections, tagIndices) == 0x70);
static_assert(offsetof(FnvHkWriterSections, objectCount) == 0x94);
static_assert(offsetof(FnvHkWriterSections, classCount) == 0x98);
static_assert(offsetof(FnvHkWriterSections, pointers) == 0x9c);
static_assert(offsetof(FnvHkWriterSections, classes) == 0xa8);
static_assert(sizeof(FnvHkWriterSections) == 0xb8);
