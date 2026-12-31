"""Exercise the generated Win32 initial-record readers and ID conversions."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from test_x86_save_maps import FIXTURE as MAP_FIXTURE
from x86_save_maps import FOLDER


def run():
    storage = source('include/NiTMapStorage.inl')
    parts = [MAP_FIXTURE[:MAP_FIXTURE.index('struct Actor {')],
             MAP_FIXTURE[MAP_FIXTURE.index('static unsigned allocs, clears, frees;'):]]
    for operation in ('void NiTMapBase<A, K, V>::SetAt(', 'bool NiTMapBase<A, K, V>::GetAt(',
                      'void NiTMapBase<A, K, V>::RemoveAll('):
        parts.append('template <class A, class K, class V>\n' + method(storage, operation))

    packet = source(FOLDER + 'bgssaveloadinitialdata_packet.h')
    ids = source(FOLDER + 'bgssaveloadformidmap.cpp')
    reader = source(FOLDER + 'bgsloadgamebuffer.cpp')
    initial = source(FOLDER + 'bgssaveloadinitialdata.cpp')
    stage = source('src/staging/blk_00840000_od.cpp')
    enum = packet.index('enum INITIAL_DATA_TYPE')
    parts += [
        packet[enum:packet.index('\n};', enum) + 3],
        source(FOLDER + 'FormIDConverter.h').replace('../../../../include/NiTPointerMap.h', 'NiTPointerMap.h')
        .replace('#include "../../../../include/TESDataHandler.h"',
                 'class TESDataHandler { public: bool FormIDExists(unsigned); };'),
        FIXTURE,
        method(ids, 'BGSSaveLoadFormIDMap::BGSSaveLoadFormIDMap(unsigned'),
        method(ids, 'BGSSaveLoadFormIDMap::~BGSSaveLoadFormIDMap()\n{'),
        method(ids, 'unsigned int BGSSaveLoadFormIDMap::AddFormID('),
        method(ids, 'unsigned int BGSSaveLoadFormIDMap::GetFormID('),
        method(reader, 'unsigned __fastcall BGSNumericIDIndex_GetNumericID(void* bytes)'),
        method(source(FOLDER + 'bgssaveloadstructs.cpp'), 'void FUN_00853570_shell::BGSNumericIDIndex_SetNumericID('),
        method(reader, 'void BGSLoadGameBuffer::ReadTypedData(NiQuaternion'),
        method(reader, 'void BGSLoadGameBuffer::LoadData(void*'),
        method(reader, 'unsigned int BGSLoadGameBuffer::ReadFormIdentifier()'),
        method(reader, 'bool BGSLoadGameBuffer::ReadFormIdentifier(unsigned int*'),
        method(source(FOLDER + 'bgssaveloaddefines.cpp'), 'bool GetCellAndWorldspaceForForm('),
        initial[initial.index('struct InitialSchema'):initial.index('struct BGSNumericIDIndex3\n')],
        initial[initial.index('struct Byte4\n'):initial.index('struct TESObjectREFRSaveAccess :')],
        method(initial, 'unsigned int BGSSaveLoadInitialData_GetInitialDataTypeSize(int aiIndex)'),
        method(initial, 'unsigned int __cdecl BGSSaveLoadInitialData_GetInitialDataTypeDataSize(int aeType)'),
        initial[initial.index('ReferencePlacementData::ReferencePlacementData()'):initial.index('// @fnv 0x0084e610')],
        method(initial, 'bool ReferencePlacementData::GetOriginalLocationCellAndWorld('),
        method(initial, 'bool ReferencePlacementData::GetLocationCellAndWorld('),
    ]
    for signature in ('CellDetachTimeData::Initialize(const FnvSave::SmallCell',
                      'CellDetachTimeData::Initialize(const FnvSave::LargeCell',
                      'CellDetachTimeData::Initialize(const unsigned&',
                      'ReferencePlacementData::InitializeLocation(',
                      'ReferencePlacementData::InitializeCreated(',
                      'ReferencePlacementData::InitializeMoved('):
        parts.append(method(stage, 'void ' + signature))
    parts += [
        method(initial, 'int __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct(void* apBuffer'),
        method(initial, 'unsigned int __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct_0(SaveLoadFile* apFile'),
        method(initial, 'int __cdecl LoadFormData(BGSLoadFormBuffer* apLoadGameBuffer'),
        TEST,
    ]
    check('save_initial', '\n'.join(parts), headers=('include/NiTMapIteration.inl', 'include/NiPoint3.h',
                                                     'tools/x64/fnv_win32_save_initial.h'))


FIXTURE = r'''
#include <cstring>
#include "fnv_win32_save_initial.h"
#include "fnv_x86_form_id.inl"

TESDataHandler handler, *g_dataHandler = &handler;
struct Game {
    void *a, *b;
    BGSSaveLoadFormIDMap *pFormIDMap, *pWorldspaceFormIDMap;
} game, *g_BGSSaveLoadGame = &game;
struct FUN_00853570_shell {
    unsigned char id[3];
    void BGSNumericIDIndex_SetNumericID(unsigned);
};

class NiQuaternion;
static int warnings;
void SaveGameWarning(const char*, ...) { ++warnings; }
class BGSLoadGameBuffer {
public:
    void* v;
    unsigned char* pBuffer;
    unsigned iBufferSize, iBufferPosition;
    void ReadTypedData(NiQuaternion*, unsigned);
    void LoadData(void*, unsigned);
    unsigned ReadFormIdentifier();
    bool ReadFormIdentifier(unsigned*);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class SaveLoadFile {
public:
    unsigned char* bytes;
    unsigned pos;
    unsigned Read(void* out, unsigned count) {
        memcpy(out, bytes + pos, count);
        pos += count;
        return count;
    }
};

class TESForm {
public:
    int type;
    int GetFormType() const { return type; }
    static TESForm* GetFormByID(unsigned id);
};
class TESObjectCELL : public TESForm {} cell;
class TESWorldSpace : public TESForm {
public:
    int x, y;
    TESObjectCELL* result;
    TESObjectCELL* GetCellAtGridPosition(int a, int b) {
        x = a; y = b;
        return result;
    }
} space;
TESForm* TESForm::GetFormByID(unsigned id) {
    if (id == 10) return &cell;
    if (id == 20) return &space;
    return nullptr;
}
int FloatToInt(float x) { return static_cast<int>(x); } // integral fixtures only
'''

TEST = r'''
static void testIDs(BGSSaveLoadFormIDMap& ids) {
    FUN_00853570_shell wire;
    wire.BGSNumericIDIndex_SetNumericID(10);
    assert(wire.id[0] == 0 && wire.id[1] == 0 && wire.id[2] == 1);
    assert(ids.AddFormID(10) == 1 && ids.AddFormID(20) == 2);
    wire.BGSNumericIDIndex_SetNumericID(0xff001234);
    assert(wire.id[0] == 0x80 && wire.id[1] == 0x12 && wire.id[2] == 0x34);
    assert(BGSNumericIDIndex_GetNumericID(&wire) == 0xff001234);
    unsigned char raw[] = {0,0,0,'|', 0,0,8,'|', 0,0,1,'!', 0xff,0xff,0xff,'|'};
    BGSLoadGameBuffer b{nullptr,raw,sizeof(raw),0};
    unsigned id = ~0u;
    assert(!b.ReadFormIdentifier(&id) && id == 0);
    assert(b.ReadFormIdentifier(&id) && id == 0);
    assert(!b.ReadFormIdentifier(&id) && id == 10 && warnings == 1);
    assert(b.ReadFormIdentifier() == 0xff7fffff && b.iBufferPosition == sizeof(raw));
    b.iBufferSize = 0;
    assert(!b.ReadFormIdentifier(&id) && !id && b.iBufferPosition == sizeof(raw));
}

static void testCells() {
    unsigned char raw[] = {1,0,0x80,0x7f, 1,2,3,4, '|',0x73};
    BGSLoadFormBuffer b{};
    b.pBuffer = raw;
    b.iBufferSize = sizeof(raw);
    CellDetachTimeData info{};
    assert(LoadFormData(&b,0,&info) == 0 && b.iBufferPosition == 0);
    assert(LoadFormData(&b,1,&info) == 9 && b.iBufferPosition == 9 && warnings == 1);
    assert(info.worldID == 30 && info.x == -128 && info.y == 127 && info.m_uiDetachTime == 0x04030201);
    unsigned char large[] = {1,0,0,0x80,0xff,0x7f, 9,8,7,6, '|',0x73};
    SaveLoadFile file{large,0};
    assert(BGSSaveLoadInitialData_LoadInitialDataStruct_0(&file,0,&info) == 0 && file.pos == 0);
    assert(BGSSaveLoadInitialData_LoadInitialDataStruct_0(&file,2,&info) == 11 && file.pos == 11);
    assert(info.worldID == 30 && info.x == -32768 && info.y == 32767 && info.m_uiDetachTime == 0x06070809);
    assert(BGSSaveLoadInitialData_LoadInitialDataStruct(raw+4,3,&info) == 5);
    assert(!info.worldID && !info.x && !info.y && info.m_uiDetachTime == 0x04030201);
    assert(BGSSaveLoadInitialData_LoadInitialDataStruct(raw,0,&info) == 1 && info.m_uiDetachTime == 0x04030201);
}

static void testPlacement(BGSSaveLoadFormIDMap& old) {
    float values[] = {-4097,8192,14,4,5,6};
    unsigned char raw[35] = {0,0,1};
    memcpy(raw+3,values,sizeof(values));
    ReferencePlacementData p;
    memset(&p,0xcc,sizeof(p));
    auto decode = BGSSaveLoadInitialData_LoadInitialDataStruct;
    assert(decode(raw,4,&p) == 28 && p.m_uiLocationFormID == 10 && p.m_ucFlags == 0);
    assert(!p.m_uiBaseFormID && !p.originalLocationID && !p.m_iCellX && !p.m_iCellY);
    raw[27] = 0xa7; raw[28] = 0x80; raw[29] = 0x12; raw[30] = 0x34;
    assert(decode(raw,5,&p) == 32 && p.m_uiBaseFormID == 0xff001234 && p.m_ucFlags == 0xa7);
    assert(!p.originalLocationID && !p.m_iCellX && !p.m_iCellY);
    unsigned char tail[] = {0,0,2,0,0x80,0xff,0x7f,'|'};
    memcpy(raw+27,tail,sizeof(tail));
    assert(decode(raw,6,&p) == 35 && p.m_uiLocationFormID == 10 && p.originalLocationID == 20);
    assert(!p.m_uiBaseFormID && !p.m_ucFlags && p.m_iCellX == -32768 && p.m_iCellY == 32767);
    assert(!memcmp(&p.Location,values,12) && !memcmp(&p.Angle,values+3,12));
    assert(reinterpret_cast<unsigned char*>(&p)[45] == 0xcc);
    TESObjectCELL* c = nullptr;
    TESWorldSpace* w = nullptr;
    assert(p.GetLocationCellAndWorld(c,w) && c == &cell && !w);
    assert(p.GetOriginalLocationCellAndWorld(c,w) && !c && w == &space);
    assert(space.x == -32768 && space.y == 32767);
    space.result = &cell;
    auto* current = game.pFormIDMap;
    game.pFormIDMap = &old;
    assert(decode(raw,6,&p) == 35 && p.m_uiLocationFormID == 20 && p.originalLocationID == 10);
    game.pFormIDMap = current;
    w = nullptr;
    assert(p.GetLocationCellAndWorld(c,w) && c == &cell && w == &space);
    assert(space.x == -2 && space.y == 2);
    w = nullptr;
    p.originalLocationID = 0;
    assert(!p.GetOriginalLocationCellAndWorld(c,w) && !w && c == &cell);
}

int main() {
    for (int i = 0; i < 7; ++i) {
        assert(BGSSaveLoadInitialData_IsInitialDataRefType(i) == (i >= 4));
        assert(BGSSaveLoadInitialData_IsInitialDataCellType(i) == (i >= 1 && i <= 3));
    }
    cell.type = 0x39;
    space.type = 0x41;
    {
        BGSSaveLoadFormIDMap ids(3), worlds(3), old(3);
        game.pFormIDMap = &ids;
        game.pWorldspaceFormIDMap = &worlds;
        assert(worlds.AddFormID(30) == 1 && old.AddFormID(20) == 1 && old.AddFormID(10) == 2);
        testIDs(ids);
        testCells();
        testPlacement(old);
    }
    assert(allocs && allocs == frees && !clearing);
}
'''


if __name__ == '__main__':
    run()
