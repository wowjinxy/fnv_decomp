"""PC save records: own unloaded data, reduce change masks and retain forced flags."""
from x86_doors import block, edit

FOLDER = 'src/fallout/misc/saveload/'
RECORD = '#include "fnv_win32_save_change_record.h"\n'

FLAGS = '''
// 0044DEE0 / 004280F0 / 00559450
BGSChangeFlags::BGSChangeFlags() : iFlags(0) {}
bool BGSChangeFlags::Test(unsigned bits) { return (iFlags & bits) != 0; }
unsigned BGSChangeFlags::GetFlags() { return iFlags; }

// 00841120 GetUnrevertibleChanges: exclude loaded flags and the
// upper half; load but not revert removes bit 10 for ACHR and ACRE.
FormChangeMask FormChangeMask::HasFormChanged(FormChangeMask changes, FormChangeMask forced,
                                             int type, bool enabled)
{
    changes.flags &= ~forced.flags;
    changes.flags &= 0xFFFF;
    if (enabled && (type == 59 || type == 60))
        changes.flags &= ~0x400u;
    return changes;
}

'''

CELL = '''
extern TES* g_TES;
static_assert(offsetof(TESObjectREFR, pParentCell) == 0x40);
// 0057B790
bool TESObjectREFR::TESObjectREFR_IsCellLoaded()
{
    if (!pParentCell)
        return false;
    return g_TES->IsCellBuffered(pParentCell, false);
}
'''

RECORD_METHODS = '''
FormChangeRecord::FormChangeRecord() : buffer(nullptr) {}
FormChangeRecord::~FormChangeRecord()
{
    ::operator delete(buffer);
}

// 009A4250 and 00853130; do not borrow CombatTargetMap's value type.
FormChangeRecord* BGSSaveLoadChangesMap::FUN_009a4250(unsigned id)
{
    FormChangeRecord* found = nullptr;
    return GetAt(id, found) ? found : nullptr;
}
void BGSSaveLoadChangesMap::SetAt(unsigned id, FormChangeRecord* record)
{
    NiTPointerMap<unsigned, FormChangeRecord*>::SetAt(id, record);
}
bool BGSSaveLoadChangesMap::RemoveAt(unsigned id)
{
    return NiTPointerMap<unsigned, FormChangeRecord*>::RemoveAt(id);
}
'''


def change_map(text):
    text = edit(text, '#include "bgssaveloadchangesmap_decls.h"',
                '#include "bgssaveloadchangesmap_decls.h"\n#include "NiTMapStorage.inl"\n#include "TESDataHandler.h"')
    text = edit(text, 'FormChangeRecord::FormChangeRecord()\n{}', RECORD_METHODS)
    text = edit(text, '((FormChangeMask*)changes)->ContainsAnyFlags(aiChangeFlags.Modelloader_GetReferencedThis())',
                'changes->changes.Test(aiChangeFlags.flags)')
    text = edit(text, '((FormChangeMask*)((char*)changes + 4))->Modelloader_GetReferencedThis()', 'changes->buffer')
    text = edit(text, 'changes->FUN_00841100((char*)aiChangeFlags.Modelloader_GetReferencedThis());',
                'changes->changes.AddFlags(aiChangeFlags.flags);')
    text = edit(text, '((QuantityData*)changes)->SetQuantity(aiChangeFlags.Modelloader_GetReferencedThis());',
                'changes->changes.iFlags = aiChangeFlags.flags;')
    text = edit(text, 'changes && !changes->flags.Modelloader_GetReferencedThis()', 'changes && !changes->buffer')
    text = edit(text, 'changes->FUN_00562210(aiChangeFlags.Modelloader_GetReferencedThis());',
                'changes->changes.iFlags &= ~aiChangeFlags.flags;')
    text = edit(text, 'if (((FormChangeMask*)changes)->Modelloader_GetReferencedThis())', 'if (changes->changes.iFlags)')
    return block(text, '    BSSimpleArray<Actor*, 1024>* array = ((CombatTargetMap*)this)', '\n}',
                 '''    FormChangeRecord* record = FUN_009a4250(aiFormID);
    if (!record)
    {
        record = new FormChangeRecord;
        SetAt(aiFormID, record);
    }
    record->changes.iFlags = aiChangeFlags;
    record->buffer = reinterpret_cast<char*>(aUnloadedFormBuffer);''')


def save_game(text):
    text = edit(text, '!state.changes->savedFlags.Modelloader_GetReferencedThis()', '!state.changes->buffer')
    text = block(text, 'struct ChangeFlagsT\n', 'struct FormBufferContext\n', '')
    text = edit(text, 'ChangeFlagsT iunrevertibleChanges =', 'FormChangeMask iunrevertibleChanges =')
    text = edit(text, 'ChangeFlagsT::HasFormChanged(', 'FormChangeMask::HasFormChanged(')
    text = edit(text, 'iunrevertibleChanges.Modelloader_GetReferencedThis()', 'iunrevertibleChanges.flags')
    text = edit(text, 'UnloadFlags __cdecl FUN_00841120(UnloadFlags, FormChangeMask, unsigned int, bool);\n', '')
    text = edit(text, 'UnloadFlags combined = FUN_00841120(currentVal, changed, typeX, true);',
                'FormChangeMask combined = FormChangeMask::HasFormChanged(currentVal.flags, changed, typeX, true);')
    text = edit(text, 'combined.Modelloader_GetReferencedThis()', 'combined.flags')
    text = edit(text, '((SaveLoadGameLoadStages*)this)->RevertReference((FormExtra**)&form_, combined, false)',
                'FindFormByID(reinterpret_cast<TESForm**>(&form_), combined.flags, false)')
    text = block(text, 'class CF845\n', 'extern int __cdecl BGSSaveLoadInitialData_GetInitialDataType(', '')
    text = edit(text, 'extern void __cdecl FUN_00841120(unsigned int*, unsigned int, CF845, int, int);\n', '')
    text = block(text, '            unsigned int name;\n            fnv_00848e70::', '                {\n                    if (current)',
                 '''            FormChangeMask remaining = FormChangeMask::HasFormChanged(
                key->changes.iFlags, 0, static_cast<const TESForm*>(current)->GetFormType(), false);
            if (remaining.flags)
            {
                if (!FindFormByID(&current, remaining.flags, true))
''')
    text = block(text, 'class RevertFormChangesView\n', 'class ReconstructScratch\n',
                 '''class RevertFormChangesView
{
  public:
    void BGSReconstructFormsInAllFilesMap_AddForm(TESForm*, int);
    void BGSReconstructFormsInAllFilesMap_AddReference(TESForm*, unsigned int, int);
};
''')
    text = edit(text, 'RevertFormChangesView* key = 0;', 'FormChangeRecord* key = nullptr;')
    text = edit(text, 'pChangesMap->GetNext(pos, form, reinterpret_cast<FormChangeRecord*&>(key));',
                'pChangesMap->GetNext(pos, form, key);')
    text = edit(text, 'reinterpret_cast<FormChangeMask&>(key->unk00)', 'key->changes.iFlags')
    text = edit(text, 'key->unk00', 'key->changes.iFlags', 2)
    text = edit(text, 'key->TestFormChangeFlags(current)', 'key->changes.TestFormChangeFlags(current)')
    text = edit(text, '    const char* String() const;\n    char* BGSUnloadedFormBuffer_GetFormType();',
                '    char* BGSUnloadedFormBuffer_GetFormType();')
    text = edit(text, 'name.pString = key->unk04;\n            if (name.String())',
                'name.pString = key->buffer;\n            if (name.pString)')
    text = edit(text, '((RevertFormChangesView*)pReconstructForms)->FUN_008439e0();', 'pReconstructForms->BuildMap();')
    text = edit(text, '((RevertFormChangesView*)pReconstructForms)->Clear();', 'pReconstructForms->Clear();')
    return text


def form_changes(text, path):
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        # Both private declarations are 011DEA10. Preserve the copy
        # routine's water/attachment view, not a second world pointer.
        text = edit(text, 'extern WorldManager* g_TES;', '')
        for member, count in (('DetailedActorPathHandler_GetCurrentNodeIndex()', 4),
                              ('TES_AttachModel(this, FUN_008d6f30(), 0, 0)', 1)):
            text = edit(text, 'g_TES->' + member,
                        'reinterpret_cast<WorldManager*>(g_TES)->' + member, count)
        text = edit(text, 'g_TES->FUN_004511e0(FUN_008d6f30(), false)',
                    'g_TES->IsCellBuffered(reinterpret_cast<TESObjectCELL*>(FUN_008d6f30()), false)')
        return block(text, 'namespace fnv_0057b790 {', '// FUN_00413f90:', CELL + '\n')
    if path == FOLDER + 'bgssaveloadgame_decls.h':
        return edit(text, 'class FormChangeRecord\n{\n  public:\n    FormChangeMask flags;\n    FormChangeMask savedFlags;\n};\n', RECORD)
    if path == FOLDER + 'bgssaveloadchangesmap_decls.h':
        return block(text, 'class FormChangeRecord : public FormChangeMask', 'class TESDataHandlerAccess', RECORD)
    if path == FOLDER + 'bgschangeflags.cpp':
        text = edit(text, '#include "bgschangeflags_decls.h"', '#include "bgschangeflags_decls.h"\n#include "FormChangeMask.h"')
        return block(text, '// @fnv 0x00841120', '// @fnv 0x00841100', FLAGS)
    if path == FOLDER + 'bgschangeflags_decls.h':
        return block(text, '// Shared FormChangeMask declares', 'class BGSChangeFlagsState', '')
    if path == FOLDER + 'bgssaveloadchangesmap.cpp':
        return change_map(text)
    if path == FOLDER + 'bgssaveloadgame.cpp':
        return save_game(text)
    return text
