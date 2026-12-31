"""Win32 form reconstruction: dispatch by file, not by the type of a map alias."""
from x86_doors import block, edit
from x86_save_maps import FOLDER, SAVE

OWNER = FOLDER + 'bgsreconstructformsinallfilesmap.cpp'
ALL = 'include/BGSReconstructFormsInAllFilesMap.h'
FILE = 'include/BGSReconstructFormsInFileMap.h'

MEMBERS = '''    void AddForm(TESForm*, unsigned);
    void AddReference(TESObjectCELL*, unsigned, unsigned);
    void AddReference(TESWorldSpace*, int, int, unsigned, unsigned);
    TESFile* GetFileForFormID(BSSimpleList<TESFile*>*, unsigned);
    BGSReconstructFormsInFileMap* GetOrCreateFileMap(TESFile*);
    void BuildMap();'''

FILE_MEMBERS = '''    void AddForm(TESForm*, unsigned);
    void ProcessCell(TESObjectCELL*, TESForm*, unsigned, unsigned);
    void ProcessWorld(TESWorldSpace*, int, int, TESForm*, unsigned, unsigned);
    BGSReconstructFormsInFileMap();'''

LOOKUP = '''void SaveGameWarning(const char*, ...);
static_assert(sizeof(BGSReconstructFormsInAllFilesMap) == 0x34);
static_assert(offsetof(BGSReconstructFormsInAllFilesMap, iCount) == 0x30);
static_assert(sizeof(BGSReconstructFormsInFileMap) == 0x1c);
static_assert(offsetof(BGSReconstructFormsInFileMap, iCount) == 0x18);

// @fnv 0x00843fe0
TESFile* BGSReconstructFormsInAllFilesMap::GetFileForFormID(BSSimpleList<TESFile*>*, unsigned id)
{
    // The PC receives a list, but only consults the ID.
    if (auto* form = TESForm::GetFormByID(id))
        return form->GetFile(-1);
    if (auto* owner = TESFile::GetTempIDOwnerFile(id))
        return owner;
    return g_dataHandler->GetCompiledFileByIndex(id >> 24);
}

BGSReconstructFormsInFileMap* BGSReconstructFormsInAllFilesMap::GetOrCreateFileMap(TESFile* file)
{
    BGSReconstructFormsInFileMap* map = nullptr;
    if (!GetAt(file, map))
    {
        map = new BGSReconstructFormsInFileMap;
        SetAt(file, map);
    }
    return map;
}

'''

ENTRIES = '''#undef AddForm // Winspool macro introduced by layout headers.
// @fnv 0x00843630
void BGSReconstructFormsInAllFilesMap::AddForm(TESForm* form, unsigned flags)
{
    if (!form)
        return;
    TESFile* file = form->GetFile(-1);
    if (!file)
    {
        SaveGameWarning("Form %08X %s with type %s and no file passed to BGSReconstructFormsInAllFilesMap::AddForm()",
                        form->GetFormID(), form->GetName(), form->TESForm_GetFormTypeString());
        return;
    }
    GetOrCreateFileMap(file)->AddForm(form, flags);
    ++iCount;
}

// @fnv 0x00843750
void BGSReconstructFormsInAllFilesMap::AddReference(TESObjectCELL* cell, unsigned id, unsigned flags)
{
    if (!cell)
        return;
    auto* list = cell->IsInterior() ? cell->GetSourceFiles() : cell->GetParentWorldSpace()->GetSourceFiles();
    auto* file = GetFileForFormID(list, id);
    if (!file)
    {
        SaveGameWarning("Cell %08X %s with no file passed to BGSReconstructFormsInAllFilesMap::AddReference()",
                        cell->GetFormID(), cell->GetName());
        return;
    }
    GetOrCreateFileMap(file)->ProcessCell(cell, nullptr, id, flags);
    ++iCount;
}

// @fnv 0x008438b0
void BGSReconstructFormsInAllFilesMap::AddReference(TESWorldSpace* world, int x, int y, unsigned id, unsigned flags)
{
    if (!world)
        return;
    auto* file = GetFileForFormID(world->GetSourceFiles(), id);
    if (!file)
    {
        SaveGameWarning("Worldspace %08X %s with no file passed to BGSReconstructFormsInAllFilesMap::AddReference()",
                        world->GetFormID(), world->GetName());
        return;
    }
    GetOrCreateFileMap(file)->ProcessWorld(world, x, y, nullptr, id, flags);
    ++iCount;
}

'''

def game(text):
    text = block(text, 'struct ReconstructFormsH\n', 'void __cdecl LogWarning(', '')
    text = block(text, 'struct FormQueue\n', 'struct ReferenceMap\n', '')
    text = block(text, 'namespace fnv_00848e70 {', '// Iterates pMap,', '')
    text = edit(text, '    using namespace fnv_00848e70;', '    static_assert(offsetof(BGSSaveLoadGame, pReconstructForms) == 0x20);')
    text = edit(text, '    const char* TESForm_GetFormTypeString();\n', '')
    text = edit(text, '((RevertFormChangesView*)pReconstructForms)->BGSReconstructFormsInAllFilesMap_Add', 'pReconstructForms->Add', 2)
    text = edit(text, '((FormQueue*&)pReconstructForms)->BGSReconstructFormsInAllFilesMap_AddForm(form_, false)',
                'pReconstructForms->AddForm(form_, 0)')
    text = edit(text, '(*(ReconstructFormsH**)((char*)this + 0x20))->BGSReconstructFormsInAllFilesMap_AddReference(pcell, iformID, false)',
                'pReconstructForms->AddReference(pcell, iformID, 0)', 2)
    return edit(text, '(*(ReconstructFormsH**)((char*)this + 0x20))\n'
                '                        ->BGSReconstructFormsInAllFilesMap_AddReference_008438b0(pworld, refData.m_iCellX, refData.m_iCellY, iformID, false)',
                'pReconstructForms->AddReference(pworld, refData.m_iCellX, refData.m_iCellY, iformID, 0)')


# The two outer tables use the scalar Gamebryo vtable. 0107E930 uses
# the same hash, equality and clear, but copies both fields at +8/+C.
PAIR = '''class TESForm;
class ReconstructFormData {
public:
    TESForm* form = nullptr;
    unsigned flags = 0;
};
static_assert(sizeof(ReconstructFormData) == 8);
static_assert(sizeof(NiTMapItem<unsigned, ReconstructFormData>) == 16);
'''

# Instantiate only the PC reconstruction key/value pairs in this unit.
POLICIES = '''#include "NiTMapStorage.inl"
// 00844310 is also called from 00841250 in the TESFile unit.
template void NiTMapBase<DFALL<NiTMapItem<unsigned, ReconstructFormData>>, unsigned, ReconstructFormData>::SetAt(
    unsigned, ReconstructFormData);

template<>
void NiTMap<unsigned, ReconstructFormData>::DeleteItem(NiTMapItem<unsigned, ReconstructFormData>* node)
{
    node->m_val = {};
    delete node;
}

'''

PER_FILE = '''#include "fnv_form_record_start.h"
TESObjectCELL* GetReconstructionNavCell(TESForm*);
bool GetCellAndWorldspaceForForm(TESForm*, TESObjectCELL*&, TESWorldSpace*&);

// @fnv 0x00842310
void BGSReconstructFormsInFileMap::AddForm(TESForm* form, unsigned flags)
{
    const auto type = form->GetTypeID();
    if (form->GetIsReference())
    {
        auto* ref = static_cast<TESObjectREFR*>(form);
        NiPoint3 pos, angle;
        TESForm* location = nullptr;
        TESObjectCELL* cell = nullptr;
        TESWorldSpace* world = nullptr;
        if (ref->GetStartingPosition(&pos, &angle, &location, nullptr))
            GetCellAndWorldspaceForForm(location, cell, world);
        else if ((world = ref->GetParentWorldSpace()) != nullptr)
            pos = *static_cast<const TESObjectREFR*>(ref)->GetPos();
        else
            cell = ref->GetParentCell();
        if (world)
            ProcessWorld(world, FloatToInt(pos.x) >> 12, FloatToInt(pos.y) >> 12, form, 0, flags);
        else if (cell)
            ProcessCell(cell, form, 0, flags);
    }
    else if (type == 0x43)
    {
        auto* cell = GetReconstructionNavCell(form);
        if (auto* world = cell ? cell->GetParentWorldSpace() : nullptr)
            ProcessWorld(world, cell->GetCellGridX(), cell->GetCellGridY(), form, 0, flags);
        else if (cell)
            ProcessCell(cell, form, 0, flags);
    }
    else if (type == 0x39)
        ProcessCell(static_cast<TESObjectCELL*>(form), form, 0, flags);
    else if (type != 0x41)
    {
        const unsigned index = form->GetTypeID();
        const unsigned tag = index ? FnvTES::FormTag(index) : 0x454e4f4e; // NONE
        BGSReconstructFormsMap* records = nullptr;
        if (!GetAt(tag, records))
        {
            records = new BGSReconstructFormsMap;
            SetAt(tag, records);
        }
        records->AddForm(form, 0, flags);
        ++iCount;
    }
}

'''

def storage(text):
    # 0107EA74, 0107E9D0, 0107E950, 0107E970, 0107E990, 0107E9B0:
    # scalar DFALL slots, not the 01031FAC pool variant.
    special = '''(std::is_same<K, TESFile*>::value && std::is_same<V, BGSReconstructFormsInFileMap*>::value) ||
                   (std::is_same<K, unsigned>::value &&
                    (std::is_same<V, TESObjectREFR*>::value || std::is_same<V, ReconstructFormData>::value ||
                     std::is_same<V, BGSReconstructFormsMap*>::value || std::is_same<V, BGSReconstructCellsMap*>::value ||
                     std::is_same<V, BGSReconstructCellSubBlocksMap*>::value || std::is_same<V, BGSReconstructCellBlocksMap*>::value))'''
    return '''class TESFile;
class BGSReconstructFormsInFileMap;
class ReconstructFormData;
class BGSReconstructFormsMap;
class BGSReconstructCellsMap;
class BGSReconstructCellSubBlocksMap;
class BGSReconstructCellBlocksMap;
''' + edit(text, '(std::is_same<K, unsigned>::value && std::is_same<V, TESObjectREFR*>::value)', special)


def dispatch(text):
    text = block(text, 'template <typename T> class BSSimpleList;\nTESForm* __cdecl _ref_004839c0(',
                 'namespace fnv_00844040 {', LOOKUP)
    text = edit(text, '_ref_004839c0(', 'TESForm::GetFormByID(', 2)
    text = block(text, 'namespace fnv_00843630 {', 'namespace fnv_00844c90 {', ENTRIES)
    text = block(text, 'struct ExtendedForm : TESForm\n{\n    BSSimpleList<TESFile*>* GetSourceFiles();', 'namespace fnv_00843c90 {', '')
    text = block(text, 'struct CellSaveParentLookup : TESObjectCELL\n', 'struct ReconstructMapDeletingView', '')
    text = block(text, 'struct ScrapHeapBuffer\n', 'extern unsigned int DAT_010a2720;', '')
    text = edit(text, 'struct ChangedFormRecord\n', POLICIES + 'struct ChangedFormRecord\n')
    text = block(text, 'struct FileCellReconstructionOperations :', '// @fnv 0x00842600', '}  // namespace fnv_00842600\n')
    text = edit(text, 'void FileCellReconstructionOperations::ProcessCell(TESObjectCELL* apCell, int apForm, int aiFormID, int aiFlags)\n{',
                '''void BGSReconstructFormsInFileMap::ProcessCell(TESObjectCELL* apCell, TESForm* form, unsigned aiFormID, unsigned aiFlags)
{
    using namespace fnv_00842600;
    const int apForm = reinterpret_cast<int>(form);''')
    text = edit(text, '}\n}  // namespace fnv_00842600\n\nnamespace fnv_00842730', '}\n\nnamespace fnv_00842730')
    text = block(text, 'struct FileWorldReconstructionOperations :', '// @fnv 0x00842730', '}  // namespace fnv_00842730\n')
    text = edit(text, 'void FileWorldReconstructionOperations::EnsureObjectAndCall(int apWorldSpace, int aiCellX, int aiCellY, int apForm, int aiFormID, int aiFlags)\n{',
                '''void BGSReconstructFormsInFileMap::ProcessWorld(TESWorldSpace* world, int aiCellX, int aiCellY,
                                                    TESForm* form, unsigned aiFormID, unsigned aiFlags)
{
    using namespace fnv_00842730;
    const int apWorldSpace = reinterpret_cast<int>(world);
    const int apForm = reinterpret_cast<int>(form);''')
    text = edit(text, '}\n}  // namespace fnv_00842730\n', '}\n')
    text = block(text, 'struct RegPoint\n', 'void SaveGameWarning(const char* fmt, ...);', PER_FILE)
    text = block(text, 'struct FNV_ValuePair\n', 'struct Base00844660\n', '')
    text = edit(text, 'reinterpret_cast<NiTPointerMap<unsigned int, unsigned int>*>(this)->RemoveAll();', 'RemoveAll();')
    text = edit(text, 'delete reinterpret_cast<BGSCellNumericIDArrayMap*>(map);', 'delete map;')
    text = block(text, '    void* pPos = reinterpret_cast<NiTPointerMap<unsigned int, BGSCellNumericIDArrayMap*>*>(this)->GetFirstPos();',
                 '\n}', '''    void* pos = GetFirstPos();
    while (pos)
    {
        unsigned key;
        BGSReconstructFormsMap* item;
        GetNext(pos, key, item);
        delete item;
    }
    delete pInteriorCells;
    delete pWorldSpaces;''')
    # The header also declares a non-template GetNext used by unrelated casts.
    # Call the actual NiTMap iterator only on verified reconstruction receivers.
    text = edit(text, '        GetNext(state.position, state.file, state.map);',
                '        NiTMap<TESFile*, BGSReconstructFormsInFileMap*>::GetNext(state.position, state.file, state.map);')
    text = edit(text, '        GetNext(position, file, map);',
                '        NiTMap<TESFile*, BGSReconstructFormsInFileMap*>::GetNext(position, file, map);')
    return text


RECORD = '''#include "BGSReconstructFormsMap.h"
// @fnv 0x00841250
void BGSReconstructFormsMap::AddForm(TESForm* form, unsigned id, unsigned flags)
{
    SetAt(form ? form->GetFormID() : id, {form, flags});
    if (!form)
        iFlags |= 6;
    else if (form->GetIsReference())
        iFlags |= (form->iFormFlags & 0x400) ? 2 : 4;
    else if (static_cast<const TESForm*>(form)->GetFormType() == 0x43)
        iFlags |= 4;
}

'''

def reconstruct(text, path):
    if path == SAVE:
        return game(text)
    if path == OWNER:
        return dispatch(text)
    if path == 'include/NiTMapStorage.inl':
        return storage(text)
    if path == 'src/staging/blk_00840000_od.cpp':
        # 00844940 and 00844870 call AA10F0/AA1070. Let the typed owner
        # instantiate both instead of the old private free alias here.
        for address in ('00844940', '00844870'):
            start = 'template <>\n// @fnv 0x' + address
            end = text.index('\n}', text.index(start)) + 2
            body = text[text.index(start):end]
            if 'BGSReconstructCellSubBlocksMap*' not in body:
                raise ValueError('Wrong map at ' + address)
            text = edit(text, body, '')
        return text
    if path == 'src/gamebryo2.2/corelibs/nimain/nitmap.inl':
        # 00844A70 -> 006F99E0 allocates a 12-byte node with game new.
        return block(text, 'template<>\n// @fnv 0x00844a70\nNiTMapItem<unsigned int, BGSReconstructCellSubBlocksMap*>*',
                     '// @fnv 0x00975cf0', '')
    if path in (ALL, FILE):
        text = '#undef AddForm\nclass TESForm;\nclass TESWorldSpace;\nclass TESObjectCELL;\ntemplate<class T> class BSSimpleList;\n' + text
        if path == ALL:
            return edit(text, '    void BuildMap();', MEMBERS)
        return edit(text, '    BGSReconstructFormsInFileMap();', FILE_MEMBERS)
    if path == 'include/BGSReconstructFormsMap.h':
        text = edit(text, 'class ReconstructFormData;\n', '#undef AddForm\n' + PAIR)
        return edit(text, '    BGSReconstructFormsMap();',
                    '    void AddForm(TESForm*, unsigned, unsigned);\n    BGSReconstructFormsMap();')
    if path == 'src/fallout_shared/tesfile.cpp':
        return block(text, 'struct TESFormReferenceAccess : TESForm\n', 'struct FormPointReader\n', RECORD)
    if path == 'src/fallout_shared/pathfinding/navmesh.cpp':
        return text + '''
// 0059BB30 also serves unrelated +24 reads, including ActorMover.
TESObjectCELL* NavMesh::GetParentCell()
{
    static_assert(offsetof(NavMesh, pParentCell) == 0x24);
    return pParentCell;
}

// Keep the NavMesh downcast beside the complete class. Its POV table
// does not use the reconstruction unit's scalar map implementations.
TESObjectCELL* GetReconstructionNavCell(TESForm* form)
{
    return static_cast<NavMesh*>(form)->GetParentCell();
}
'''
    if path == 'src/fallout_shared/tesform.cpp':
        return edit(text, '#include "fnv_native_tes_form_types.inl"', '''#include "fnv_native_tes_form_types.inl"
// @fnv 0x00440e30
const char* TESForm::TESForm_GetFormTypeString()
{
    return kFormNames[cFormType];
}''')
    return text
