// Test-only cell and world services. Never included in the game's link.
#include <cassert>

struct TESWorldSpace;
struct TESForm { const char* id; const char* GetName() const { return id; } };
struct TESObjectCELL : TESForm {
    bool IsCellInterior() const;
    TESWorldSpace* GetParentWorldSpace();
    int GetCellGridX() { return -12; }
    int GetCellGridY() { return 29; }
};
struct TestCellMap {
    TESObjectCELL* items[3]{};
    void* GetFirstPos() { return items; }
    void GetNext(void*& pos, unsigned& key, TESObjectCELL*& cell) {
        auto it = static_cast<TESObjectCELL**>(pos);
        key = unsigned(it - items);
        cell = *it;
        pos = key < 2 ? it + 1 : nullptr;
    }
};
struct TESWorldSpace : TESForm {
    TestCellMap* cellMap;
    TESObjectCELL* LoadExteriorCell(int, int);
    TESObjectCELL* LookupCellByEditorID(const char*);
};
template<class T> struct BSSimpleList {
    T m_item;
    BSSimpleList* m_pkNext;
    T GetItem() { return m_item; }
    BSSimpleList* GetNext() { return m_pkNext; }
};
struct TESDataHandler {
    struct {
        TESObjectCELL* item;
        unsigned GetSize() const { return 1; }
        TESObjectCELL* GetAt(unsigned i) { assert(!i); return item; }
    } arrayInteriorCells[1];
    BSSimpleList<TESWorldSpace*>* GetTESWorldSpaceList();
    TESObjectCELL* LookupCellByEditorID(char*);
    TESObjectCELL* GetCellAtGridPosition(int, int, TESWorldSpace*, bool);
    void SetSaveLoadGameState(int);
};
extern TESDataHandler* g_dataHandler;
struct GridCellArray { void AttachAllLand3D(); };
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
struct TES { GridCellArray* pGridCellA; void TES_InitGridCells(const NiPoint3*, bool); };
extern TES* g_TES;
namespace FnvStartup { void SetWorldSpace(void*, TESWorldSpace*); }
#include "start_cell_test.inl"

namespace {
SLDataHandler handler;
SLTES tes;
GridCellArray grid;
TES worldGrid{&grid};
TESObjectCELL interior{{"Forced"}}, exterior{{"Outside"}}, duplicate{{"Forced"}};
TestCellMap firstMap, secondMap;
TESWorldSpace firstWorld{{"Other"}, &firstMap}, selectedWorld{{"tEsTwOrLd"}, &secondMap};
BSSimpleList<TESWorldSpace*> second{&selectedWorld, nullptr}, first{&firstWorld, &second};
TESDataHandler nativeHandler;
int setInterior, setPosition, loadArea, attached, warnings, finish;
TESWorldSpace* assigned;
}

TESDataHandler* g_dataHandler = &nativeHandler;
TES* g_TES = &worldGrid;
SLDataHandler* g_pSLDataHandler = &handler;
SLTES* g_pSLTES = &tes;
unsigned BSStringLength(const char* s) { return std::strlen(s); }
void FNV_Warning(const char*, ...) { ++warnings; }
bool TESObjectCELL::IsCellInterior() const { return this == &interior; }
TESWorldSpace* TESObjectCELL::GetParentWorldSpace() { return &selectedWorld; }
TESObjectCELL* TESWorldSpace::LoadExteriorCell(int x, int y)
{
    assert(this == &selectedWorld && x == -12 && y == 29);
    return &exterior;
}
BSSimpleList<TESWorldSpace*>* TESDataHandler::GetTESWorldSpaceList() { return &first; }
SLWorldSpace* SLDataHandler::GetWorldSpaceForCell(const char* name, int* x, int* y)
{
    if (std::strcmp(name, "TestCell")) return nullptr;
    *x = 3;
    *y = -2;
    return reinterpret_cast<SLWorldSpace*>(&selectedWorld);
}
TESObjectCELL* TESDataHandler::GetCellAtGridPosition(int x, int y, TESWorldSpace* world, bool create)
{
    assert(world == &selectedWorld && x == 3 && y == -2 && !create);
    return &exterior;
}
void TESDataHandler::SetSaveLoadGameState(int value) { assert(value == -1); ++finish; }
void GridCellArray::AttachAllLand3D() { assert(this == &grid); ++attached; }
void FnvStartup::SetWorldSpace(void* owner, TESWorldSpace* world) { assert(owner == &worldGrid); assigned = world; }
void SLTES::SetPosition(SLPoint3*) { ++setPosition; }
void SLTES::SetInteriorCell(SLCell* cell, SLPoint3*) { assert(cell == reinterpret_cast<SLCell*>(&interior)); ++setInterior; }
void TES::TES_InitGridCells(const NiPoint3* pos, bool full) {
    assert(this == &worldGrid && full && pos->x == -47104 && pos->y == 120832 && !pos->z);
    ++loadArea;
}

static void CheckStartCell()
{
    SLPoint3 pos{1, 2, 3};
    nativeHandler.arrayInteriorCells[0].item = &interior;
    firstMap.items[1] = &duplicate;
    secondMap.items[2] = &exterior;
    char name[] = "ouTSiDe";
    assert(!nativeHandler.LookupCellByEditorID(nullptr));
    assert(nativeHandler.LookupCellByEditorID(name) == &exterior);
    Main_InitStartCell("foRcED", &pos);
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
