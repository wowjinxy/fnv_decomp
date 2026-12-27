// Test-only cell and world services. Never included in the game's link.
#include <cassert>
#include "start_cell_test.inl"

namespace {
SLDataHandler handler;
SLTES tes;
SLSky sky;
SLCell interior, exterior;
SLWorldSpace firstWorld, selectedWorld;
SLWorldSpaceList second{&selectedWorld, nullptr}, first{&firstWorld, &second};
int setInterior, setPosition, loadArea, attached, warnings, finish;
SLWorldSpace* assigned;
}

SLDataHandler* g_pSLDataHandler = &handler;
SLTES* g_pSLTES = &tes;
unsigned BSStringLength(const char* s) { return std::strlen(s); }
void FNV_Warning(const char*, ...) { ++warnings; }
bool SLCell::IsInterior() { return this == &interior; }
SLWorldSpace* SLCell::GetParentWorldSpace() { return &selectedWorld; }
int SLCell::GetPosX() { return -12; }
int SLCell::GetPosY() { return 29; }
const char* SLWorldSpace::GetEditorID() { return this == &selectedWorld ? "tEsTwOrLd" : "Other"; }
SLCell* SLWorldSpace::GetCellAtCoords(int x, int y)
{
    assert(this == &selectedWorld && x == -12 && y == 29);
    return &exterior;
}
bool SLWorldSpaceList::IsEmpty() { return !pItem; }
SLWorldSpace** SLWorldSpaceList::GetItem() { return &pItem; }
SLWorldSpaceList* SLWorldSpaceList::GetNext() { return pNext; }
SLWorldSpaceList* SLDataHandler::GetWorldSpaces() { return &first; }
SLCell* SLDataHandler::GetCellByName(const char* name)
{
    return std::strcmp(name, "Forced") == 0 ? &interior : nullptr;
}
SLWorldSpace* SLDataHandler::GetWorldSpaceForCell(const char* name, int* x, int* y)
{
    if (std::strcmp(name, "TestCell")) return nullptr;
    *x = 3;
    *y = -2;
    return &selectedWorld;
}
SLCell* SLDataHandler::GetContainingCell(int x, int y, SLWorldSpace* world, bool create)
{
    assert(world == &selectedWorld && x == 3 && y == -2 && !create);
    return &exterior;
}
void SLDataHandler::FUN_004650a0(int value) { assert(value == -1); ++finish; }
void SLSky::AttachAllLand3D() { ++attached; }
void SLTES::AssignWorldSpace(SLWorldSpace* world) { assigned = world; }
void SLTES::SetPosition(SLPoint3*) { ++setPosition; }
void SLTES::SetInteriorCell(SLCell* cell, SLPoint3*) { assert(cell == &interior); ++setInterior; }
void SLTES::LoadArea(SLPoint3*, bool full) { assert(full); ++loadArea; }
SLSky* SLTES::GetSky() { return &sky; }

static void CheckStartCell()
{
    SLPoint3 pos{1, 2, 3};
    Main_InitStartCell("Forced", &pos);
    assert(setInterior == 1 && !setPosition && finish == 1 && !warnings);
    Main_InitStartCell(nullptr, &pos);
    assert(assigned == &selectedWorld && setPosition == 1 && finish == 1);
    assert(pos.x == 14336 && pos.y == -6144 && pos.z == 0);
    assigned = nullptr;
    g_011ded5c.SetStringAndPromoteKeyOwnership("");
    Main_InitStartCell(nullptr, &pos);
    assert(assigned == &selectedWorld && setPosition == 2 && finish == 2);
    assert(pos.x == -47104 && pos.y == 120832 && pos.z == 0 && !warnings);
    g_011ded5c.SetStringAndPromoteKeyOwnership("Missing");
    Main_InitStartCell(nullptr, &pos);
    assert(warnings == 1 && loadArea == 1 && attached == 1 && finish == 3);
    g_011ded5c.SetStringAndPromoteKeyOwnership("TestCell");
    std::puts("Start cell: forced interior, named and grid exteriors, missing-cell fallback passed.");
}
