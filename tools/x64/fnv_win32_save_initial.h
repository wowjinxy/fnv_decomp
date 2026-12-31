#pragma once

#include <stddef.h>
#include "NiPoint3.h"

class SaveLoadFile;
class TESObjectCELL;
class TESWorldSpace;
class TESForm;

// The three-byte ID is in big-endian byte order even on Win32.
// Cell records instead index the worldspace map with a little-endian word.
unsigned __fastcall BGSNumericIDIndex_GetNumericID(void* bytes);

namespace FnvSave {
#pragma pack(push, 1)
struct SmallCell {
    unsigned short world;
    signed char x, y;
    unsigned detachTime;
};
struct LargeCell {
    unsigned short world;
    short x, y;
    unsigned detachTime;
};
#pragma pack(pop)
static_assert(sizeof(SmallCell) == 8 && offsetof(SmallCell, detachTime) == 4);
static_assert(sizeof(LargeCell) == 10 && offsetof(LargeCell, detachTime) == 6);
}

struct CellDetachTimeData {
    unsigned worldID;
    int x, y;
    unsigned m_uiDetachTime;
    void Initialize(const FnvSave::SmallCell& data);
    void Initialize(const FnvSave::LargeCell& data);
    void Initialize(const unsigned& detachTime);
};
static_assert(sizeof(CellDetachTimeData) == 16);
static_assert(offsetof(CellDetachTimeData, m_uiDetachTime) == 12);

// This is the expanded in-memory record, not the 27/31/34-byte wire data.
class ReferencePlacementData {
public:
    ReferencePlacementData();
    unsigned m_uiLocationFormID;
    unsigned m_uiBaseFormID;
    unsigned originalLocationID;
    int m_iCellX, m_iCellY;
    NiPoint3 Location, Angle;
    unsigned char m_ucFlags;

    void InitializeLocation(void* bytes);
    void InitializeCreated(void* bytes);
    void InitializeMoved(void* bytes);
    bool GetLocationCellAndWorld(TESObjectCELL*& cell, TESWorldSpace*& world);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL*& cell, TESWorldSpace*& world);
};
static_assert(sizeof(ReferencePlacementData) == 0x30);
static_assert(offsetof(ReferencePlacementData, m_uiLocationFormID) == 0);
static_assert(offsetof(ReferencePlacementData, m_uiBaseFormID) == 4);
static_assert(offsetof(ReferencePlacementData, originalLocationID) == 8);
static_assert(offsetof(ReferencePlacementData, m_iCellX) == 12);
static_assert(offsetof(ReferencePlacementData, m_iCellY) == 16);
static_assert(offsetof(ReferencePlacementData, Location) == 20);
static_assert(offsetof(ReferencePlacementData, Angle) == 32);
static_assert(offsetof(ReferencePlacementData, m_ucFlags) == 44);

int __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct(void*, int, void*);
unsigned __cdecl BGSSaveLoadInitialData_GetInitialDataTypeDataSize(int);
unsigned __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct_0(SaveLoadFile*, int, void*);
TESForm* __cdecl BGSSaveLoadInitialData_CreateReference(unsigned, ReferencePlacementData*, TESForm*);
int __cdecl FloatToInt(float);
