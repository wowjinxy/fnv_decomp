"""PC 00848E70: saved form IDs, wire records and original cell placement."""
from x86_doors import block, edit
from x86_save_maps import FOLDER, SAVE

SHARED = '#include "fnv_win32_save_initial.h"\n'

ID_READ = '''// @fnv 0x00853500
unsigned __fastcall BGSNumericIDIndex_GetNumericID(void* bytes)
{
    const auto* p = static_cast<unsigned char*>(bytes);
    const unsigned index = (p[0] << 16) | (p[1] << 8) | p[2];
    if (index & 0x800000)
        return 0xff000000 | (index & 0x7fffff);
    return g_BGSSaveLoadGame->pFormIDMap->GetFormID(index);
}

'''

ID_BUFFER = '''// @fnv 0x008648a0
unsigned int BGSLoadGameBuffer::ReadFormIdentifier()
{
    unsigned char raw[3] = {};
    LoadData(raw, sizeof(raw));
    return BGSNumericIDIndex_GetNumericID(raw);
}

// @fnv 0x008648e0
bool BGSLoadGameBuffer::ReadFormIdentifier(unsigned int* aiFormID)
{
    unsigned char raw[3] = {};
    LoadData(raw, sizeof(raw));
    *aiFormID = BGSNumericIDIndex_GetNumericID(raw);
    return (raw[0] || raw[1] || raw[2]) && !*aiFormID;
}

'''


def id_readers(text):
    text = block(text, 'namespace fnv_008648a0 {', 'struct FUN_00864940_shell', ID_BUFFER)
    text = block(text, 'struct PackedFormID\n', 'void* __cdecl operator new(size_t);', ID_READ)
    text = edit(text, 'extern "C" void* __cdecl __memcpy(void*, const void*, unsigned int);',
                '#include <string.h>')
    text = edit(text, '__memcpy(', 'memcpy(', 2)
    text = edit(text, 'void __cdecl _fnv_call_845cc0(const char*);', 'void __cdecl SaveGameWarning(const char*, ...);')
    text = edit(text, '_fnv_call_845cc0("SAVELOAD:', 'SaveGameWarning("SAVELOAD:')
    return SHARED + '#include "FormIDConverter.h"\n' + text


def id_map(text):
    text = block(text, 'struct BGSSaveLoadFormIDMap;\nstruct FUN_00846d20_shell', '// @fnv 0x00846d20',
                 'static_assert(sizeof(BGSSaveLoadFormIDMap) == 0x24);\n'
                 'static_assert(offsetof(BGSSaveLoadFormIDMap, IndexToFormIDMap) == 0x10);\n')
    text = edit(text, 'FUN_00846d20_shell::BGSSaveLoadFormIDMap_GetFormID(', 'BGSSaveLoadFormIDMap::GetFormID(')
    text = edit(text, '((NiTPointerMap<unsigned int, unsigned int>*)((char*)this + 0x10))->GetAt(',
                'IndexToFormIDMap.GetAt(')
    text = block(text, 'struct FUN_00846d20_shell : public BGSSaveLoadFormIDMap', 'void __cdecl ReadFileIntoBuffer(', '')
    return edit(text, '((FUN_00846d20_shell*)this)->BGSSaveLoadFormIDMap_GetFormID(i)', 'GetFormID(i)')


def staged(text):
    # Keep the original unit's six field initializers. Do not emulate
    # 0084E3A0 using an unrelated named getter with a different receiver.
    text = block(text, 'struct FUN_00846d20_shell\n', 'void __fastcall Object_ProcessState_008462c0(',
                 '''extern BGSSaveLoadGame* g_BGSSaveLoadGame;
static_assert(offsetof(BGSSaveLoadGame, pFormIDMap) == 8);
static_assert(offsetof(BGSSaveLoadGame, pWorldspaceFormIDMap) == 12);

// @fnv 0x0084e340
void CellDetachTimeData::Initialize(const FnvSave::SmallCell& data)
{
    x = data.x;
    y = data.y;
    m_uiDetachTime = data.detachTime;
    worldID = g_BGSSaveLoadGame->pWorldspaceFormIDMap->GetFormID(data.world);
}

// @fnv 0x0084e420
void CellDetachTimeData::Initialize(const unsigned& detachTime)
{
    x = y = 0;
    m_uiDetachTime = detachTime;
    worldID = 0;
}

''')
    text = block(text, 'struct SaveEntryData\n', 'struct FNVU64Pair\n', '''// @fnv 0x0084e3c0
void CellDetachTimeData::Initialize(const FnvSave::LargeCell& data)
{
    x = data.x;
    y = data.y;
    m_uiDetachTime = data.detachTime;
    worldID = g_BGSSaveLoadGame->pWorldspaceFormIDMap->GetFormID(data.world);
}

// @fnv 0x0084e4f0
void ReferencePlacementData::InitializeCreated(void* bytes)
{
    auto* p = static_cast<unsigned char*>(bytes);
    m_uiLocationFormID = BGSNumericIDIndex_GetNumericID(p);
    m_uiBaseFormID = BGSNumericIDIndex_GetNumericID(p + 28);
    originalLocationID = 0;
    m_iCellX = m_iCellY = 0;
    memcpy(&Location, p + 3, 12);
    memcpy(&Angle, p + 15, 12);
    m_ucFlags = p[27];
}

''')
    text = block(text, 'struct FUN_0084e460_t\n', '#pragma function(memcpy)', '''// @fnv 0x0084e460
void ReferencePlacementData::InitializeLocation(void* bytes)
{
    auto* p = static_cast<unsigned char*>(bytes);
    m_uiLocationFormID = BGSNumericIDIndex_GetNumericID(p);
    m_uiBaseFormID = originalLocationID = 0;
    m_iCellX = m_iCellY = 0;
    memcpy(&Location, p + 3, 12);
    memcpy(&Angle, p + 15, 12);
    m_ucFlags = 0;
}

// @fnv 0x0084e580
void ReferencePlacementData::InitializeMoved(void* bytes)
{
    auto* p = static_cast<unsigned char*>(bytes);
    m_uiLocationFormID = BGSNumericIDIndex_GetNumericID(p);
    m_uiBaseFormID = 0;
    originalLocationID = BGSNumericIDIndex_GetNumericID(p + 27);
    short x, y;
    memcpy(&x, p + 30, sizeof(x));
    memcpy(&y, p + 32, sizeof(y));
    m_iCellX = x;
    m_iCellY = y;
    memcpy(&Location, p + 3, 12);
    memcpy(&Angle, p + 15, 12);
    m_ucFlags = 0;
}

''')
    return SHARED + '#include "../fallout/misc/saveload/FormIDConverter.h"\n' + text


SCHEMA = '''// 011A2230: length excludes the separator. The other columns
// correspond to PC 0084F840 and 0084F860.
struct InitialSchema { unsigned char size; bool reference, cell; };
static_assert(sizeof(InitialSchema) == 3);
static constexpr InitialSchema initialSchema[] = {
    {0, false, false}, {8, false, true}, {10, false, true}, {4, false, true},
    {27, true, false}, {31, true, false}, {34, true, false}
};
'''

WIRE_CTORS = '''static_assert(sizeof(RefLocData) == 27);
static_assert(sizeof(CreatedRefInitialData) == 31 && offsetof(CreatedRefInitialData, bound0) == 28);
static_assert(sizeof(MovedRefInitialData) == 34 && offsetof(MovedRefInitialData, orig0) == 27);

// @fnv 0x0084eac0
RefLocData* RefLocData::ReferenceLocationInitialData_ReferenceLocationInitialData()
{
    id0 = id1 = id2 = 0;
    return this;
}
// @fnv 0x0084eb20
CreatedRefInitialData* CreatedRefInitialData::CreatedReferenceInitialData_CreatedReferenceInitialData()
{
    base.ReferenceLocationInitialData_ReferenceLocationInitialData();
    bound0 = bound1 = bound2 = 0;
    return this;
}
// @fnv 0x0084eb50
MovedRefInitialData* MovedRefInitialData::MovedReferenceInitialData_MovedReferenceInitialData()
{
    base.ReferenceLocationInitialData_ReferenceLocationInitialData();
    orig0 = orig1 = orig2 = 0;
    return this;
}

'''


def packet(text):
    text = block(text, '#ifndef FNV_REFERENCEINITIALDATA_H', '#undef INITIAL_DATA_ASSERT', SHARED)
    text = edit(text, 'int TruncateFloatToInt(float afValue);\n', '')
    text = edit(text, 'unsigned int LoadFormData(BGSLoadFormBuffer*, INITIAL_DATA_TYPE, void*);',
                'int LoadFormData(BGSLoadFormBuffer*, int, void*);')
    for kind in ('Cell', 'Ref'):
        text = edit(text, f'IsInitialData{kind}Type(INITIAL_DATA_TYPE);', f'IsInitialData{kind}Type(int);')
    return block(text, 'struct CellDetachTimeData\n', '#endif', '')


def decoder(text):
    text = block(text, 'struct ExtCellCharData\n', '// @fnv 0x0084e930', '')
    text = edit(text, 'void BGSSaveLoadInitialData_LoadInitialDataStruct(BGSLoadFormBuffer* apBuffer, INITIAL_DATA_TYPE aeType,',
                'int __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct(void* apBuffer, int aeType,')
    for old, record, owner, method in (
            ('ExtCellCharData', 'FnvSave::SmallCell', 'CellDetachTimeData', 'Initialize'),
            ('ExtCellShortData', 'FnvSave::LargeCell', 'CellDetachTimeData', 'Initialize'),
            ('IntCellData', 'unsigned', 'CellDetachTimeData', 'Initialize'),
            ('RefLocData', 'RefLocData', 'ReferencePlacementData', 'InitializeLocation'),
            ('CreatedRefData', 'CreatedRefInitialData', 'ReferencePlacementData', 'InitializeCreated'),
            ('MovedRefData', 'MovedRefInitialData', 'ReferencePlacementData', 'InitializeMoved')):
        start = '        ' + old + ' kData;'
        setup = text[text.index(start):text.index('        memcpy(&kData', text.index(start))]
        arg = 'kData' if method == 'Initialize' else '&kData'
        text = block(text, start, '        break;', setup.replace(old, record) +
                     f'        memcpy(&kData, apBuffer, uiSize);\n'
                     f'        static_cast<{owner}*>(apInitialDataBuffer)->{method}({arg});\n')
    return edit(text, '\n    BGSSaveLoadInitialData_GetInitialDataTypeDataSize(aeType);\n}',
                '\n    return BGSSaveLoadInitialData_GetInitialDataTypeDataSize(aeType);\n}')


def initial(text):
    text = edit(text, 'return DetermineInitialDataType(apForm->GetFormID(), ((const TESForm*)apForm)->GetFormType(), eChangeFlags);',
                'return static_cast<INITIAL_DATA_TYPE>(fnv_0084e730::BGSSaveLoadInitialData_GetInitialDataType(\n'
                '        apForm->GetFormID(), static_cast<const TESForm*>(apForm)->GetFormType(), eChangeFlags.iFlags));')
    text = edit(text, 'TruncateFloatToInt(', 'FloatToInt(', 4)
    text = edit(text, 'apLoadGameBuffer->ReadTypedData(pbuffer, isize);', 'apLoadGameBuffer->LoadData(pbuffer, isize);')
    text = edit(text, 'extern bool DAT_011a2231[];', SCHEMA)
    text = edit(text, 'extern bool DAT_011a2232[];\n', '')
    text = edit(text, 'DAT_011a2231[aeType * 3]', 'initialSchema[aeType].reference')
    text = edit(text, 'DAT_011a2232[aeType * 3]', 'initialSchema[aeType].cell')
    text = edit(text, 'extern "C" char DAT_011a2230[];\n', '')
    text = edit(text, '(unsigned char)DAT_011a2230[aiIndex * 3]', 'initialSchema[aiIndex].size')
    text = block(text, 'namespace fnv_0084eb20 {', '// @fnv 0x0084f880', '')
    text = block(text, 'struct FUN_0084e6a0_shell\n', '// @fnv 0x0084e6a0', '')
    text = edit(text, 'FUN_0084e6a0_shell::ReferenceInitialData_GetOriginalLocationCellAndWorld(',
                'ReferencePlacementData::GetOriginalLocationCellAndWorld(')
    text = edit(text, 'TESForm::GetFormByID(f8)', 'TESForm::GetFormByID(originalLocationID)')
    text = edit(text, 'GetCellAtGridPosition(fC, f10)', 'GetCellAtGridPosition(m_iCellX, m_iCellY)')
    text = edit(text, 'kRefData.m_uiOriginalBaseFormID', 'kRefData.originalLocationID')
    text = block(text, 'struct Dummy84eaf0\n{\n    void ClearNumericIDIndex();\n    char _pad[3];', '// @fnv 0x0084e850', '')
    text = edit(text, '_LoadInitialDataStruct_0(GameFileBuf* apFile,', '_LoadInitialDataStruct_0(SaveLoadFile* apFile,')
    text = edit(text, 'apFile->FUN_00846300(acBuffer, uiModule3);', 'apFile->Read(acBuffer, uiModule3);')
    text = edit(text, 'struct TESObjectREFRSaveAccess :', WIRE_CTORS + 'struct TESObjectREFRSaveAccess :')
    text = edit(text, '((BGSSaveLoadGame_SubAccessor*)g_BGSSaveLoadGame->GetHavokWorldObjectCountInSceneGraph_0084e3a0())\n'
                '                           ->AddFormID(cell->GetParentWorldSpace()->GetFormID());',
                'static_cast<unsigned short>(g_BGSSaveLoadGame->pWorldspaceFormIDMap->AddFormID(\n'
                '            cell->GetParentWorldSpace()->GetFormID()));', 2)
    text = block(text, 'struct BGSSaveLoadGame_SubAccessor\n', 'struct FUN_00853570_shell\n', '')
    return ('#include "fnv_win32_unloaded_form.h"\n#include "FormIDConverter.h"\n'
            '#include "bgssaveloadfile_types_BGSSaveLoadFile.h"\n' + decoder(text))


def game(text):
    text = block(text, 'struct ReferencePlacementData\n', 'struct TESFormH\n', '')
    text = block(text, 'unsigned int __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct_0(', 'void __cdecl LogWarning(', '')
    text = edit(text, '(fnv_00849d00::SaveLoadFile*)apFile', 'apFile')
    for old, new, count in (('iBaseFormID', 'm_uiBaseFormID', 1), ('cFlags', 'm_ucFlags', 1),
                            ('m_iGridPositionX', 'm_iCellX', 1), ('m_iGridCoordinateY', 'm_iCellY', 1),
                            ('iLocationFormID', 'm_uiLocationFormID', 3), ('kTargetPoint', 'Location', 1),
                            ('ReferenceInitialData_GetOriginalLocationCellAndWorld', 'GetOriginalLocationCellAndWorld', 2)):
        text = edit(text, 'refData.' + old, 'refData.' + new, count)
    text = block(text, 'class ReconstructScratch\n', '}  // namespace fnv_00848e70', '')
    text = edit(text, 'else if (!current && ((TESFile*)apOldFormIDMap))', 'else if (!current && apOldFormIDMap)')
    text = block(text, '                    TESFile* source = ((TESFile*&)pFormIDMap);', '                    auto more =',
                 '''                    auto* currentMap = pFormIDMap;
                    pFormIDMap = reinterpret_cast<BGSSaveLoadFormIDMap*>(apOldFormIDMap);
''')
    text = block(text, '                        ReconstructScratch scratch;', '                        if (reconstructed)',
                 '''                        ReferencePlacementData scratch;
                        BGSSaveLoadInitialData_LoadInitialDataStruct(more.Payload(), type, &scratch);
                        TESObjectCELL* reconstructed = nullptr;
                        TESWorldSpace* originalWorld = nullptr;
                        scratch.GetOriginalLocationCellAndWorld(reconstructed, originalWorld);
''')
    text = edit(text, 'g_TES->FUN_004511e0(reconstructed, 0)', 'g_TES->IsCellBuffered(reconstructed, false)')
    text = edit(text, '((TESFile*&)pFormIDMap) = source;', 'pFormIDMap = currentMap;')
    text = block(text, 'struct S84\n', 'struct Calendar\n', '')
    text = edit(text, 'S84mini mini;', 'CellDetachTimeData mini;')
    for old, new in zip('abcd', ('worldID', 'x', 'y', 'm_uiDetachTime')):
        text = edit(text, f'mini.{old};', f'mini.{new};')
    text = edit(text, 'S84 info;', 'ReferencePlacementData info;')
    text = edit(text, 'S84 info2;', 'ReferencePlacementData info2;')
    text = edit(text, '                        info.FUN_00849280();\n', '')
    text = edit(text, '                    info2.FUN_00849280();\n', '')
    text = edit(text, 'info.f00', 'info.m_uiLocationFormID')
    text = edit(text, 'info.pt.', 'info.Location.', 2)
    text = edit(text, 'info2.f00', 'info2.m_uiLocationFormID', 3)
    text = edit(text, 'info2.pt);', 'Pt3f{info2.Location.x, info2.Location.y, info2.Location.z});')
    text = edit(text, 'int __cdecl FloatToInt(float);\n', '')
    text = edit(text, 'unsigned int __cdecl BGSSaveLoadInitialData_GetInitialDataTypeDataSize(int);\n', '')
    text = edit(text, 'int __cdecl BGSSaveLoadInitialData_LoadInitialDataStruct(void*, int, void*);\n', '')
    text = edit(text, 'fnv_0084ab20::BGSSaveLoadInitialData_LoadInitialDataStruct(', 'BGSSaveLoadInitialData_LoadInitialDataStruct(', 3)
    return SHARED + text


def references(text):
    text = block(text, 'struct Change2e40\n', 'struct Forms2e40\n', '''#include "BGSSaveLoadGame.h"
#include "BGSSaveLoadChangesMap.h"
#include "fnv_win32_save_change_record.h"
extern BGSSaveLoadGame* g_BGSSaveLoadGame;
void __cdecl SaveGameWarning(const char*, ...);
''')
    text = edit(text, 'Change2e40* change = DAT_011ddf38->Modelloader_GetReferencedThis()->FUN_009a4250(aiRefID);',
                'auto* change = g_BGSSaveLoadGame->pChangesMap->FUN_009a4250(aiRefID);')
    text = edit(text, '0x3a, change->key);', '0x3a, change->changes.iFlags);')
    text = edit(text, 'if (!change->loader.data)', 'if (!change->buffer)')
    text = edit(text, 'Info2e40 changeInfo;', 'ReferencePlacementData changeInfo;')
    text = edit(text, 'change->loader.Payload()', 'FnvSave::Unloaded(change->buffer).Payload()')
    text = block(text, '            TESObjectCELL* cell = BGSSaveLoadInitialData_CreateReference(', '\n        }',
                 '''            if (TESForm* created = BGSSaveLoadInitialData_CreateReference(aiRefID, &changeInfo, nullptr))
                g_BGSSaveLoadGame->LoadForm(created);''')
    text = edit(text, 'changeInfo.ReferenceInitialData_GetOriginalLocationCellAndWorld(&interior, &world)',
                'changeInfo.GetOriginalLocationCellAndWorld(interior, world)')
    text = edit(text, 'changeInfo.x, changeInfo.y,', 'changeInfo.m_iCellX, changeInfo.m_iCellY,')
    return SHARED + edit(text, 'changeInfo.cellID, aiRefID', 'changeInfo.originalLocationID, aiRefID')


def save_initial(text, path):
    if path == FOLDER + 'FormIDConverter.h':
        return edit(text, '    unsigned int AddFormID(', '    unsigned int GetFormID(unsigned index);\n    unsigned int AddFormID(')
    if path == FOLDER + 'bgssaveloadformidmap.cpp':
        return id_map(text)
    if path == FOLDER + 'bgsloadgamebuffer.cpp':
        return id_readers(text)
    if path == FOLDER + 'bgssaveloadstructs.cpp':
        text = block(text, 'struct FormIDConverter\n', 'extern BGSSaveLoadGame* g_BGSSaveLoadGame;', '#include "FormIDConverter.h"\n')
        return block(text, 'unsigned int iElementIndex = reinterpret_cast<FormIDConverter*>', '    unsigned int ifileIndex =',
                     'unsigned int iElementIndex = g_BGSSaveLoadGame->pFormIDMap->AddFormID(aiNumericID);\n')
    if path == 'src/staging/blk_00840000_od.cpp':
        return staged(text)
    if path == FOLDER + 'bgssaveloadinitialdata_packet.h':
        return packet(text)
    if path == FOLDER + 'bgssaveloadinitialdata.cpp':
        return initial(text)
    if path == FOLDER + 'bgssaveloadreferencesmap.cpp':
        return references(text)
    if path == SAVE:
        return game(text)
    return text
