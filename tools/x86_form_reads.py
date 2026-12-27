"""Expose the existing PC TESForm reads to Win32 callers (integration E404)."""
from x86_doors import edit

# Only audited TESForm/TESObject member expressions. Private record views
# (SavedForm, FNVHelper, etc.) and free __fastcall functions are separate.
CALLS = {
    'src/fallout/misc/saveload/bgssaveloadstructs.cpp': (3, 0),
    'src/fallout_shared/bgsworldlocation.cpp': (3, 0),
    'src/fallout_shared/pathfinding/pathfind.cpp': (0, 1),
    'src/fallout_shared/tes.cpp': (1, 0),
    'src/fallout_shared/tesconditionfunctions.cpp': (1, 7),
    'src/fallout_shared/tesfile.cpp': (2, 0),
    'src/fallout_shared/testopic.cpp': (0, 1),
    'src/staging/blk_00480000_od.cpp': (2, 0),
    'src/staging/blk_004a0000_od.cpp': (1, 0),
    'src/staging/blk_00500000_od.cpp': (1, 0),
    'src/staging/blk_00880000_od.cpp': (1, 0),
    'src/unmapped/as_object.cpp': (1, 0),
}


def form_identifiers(s, path):
    # 0084E3A0 reads one unsigned word at +0xC. This is the form ID only
    # on forms. The TES grid's two loop bounds are dimensions instead.
    if path == 'src/fallout_shared/tes.cpp':
        s = edit(s, '_ref_0084e3a0(this->field_08)',
                 'static_cast<::GridCellArray*>(this->field_08)->GetGridDimension()', 2)
    elif path == 'src/fallout/ai/trespasspackage.cpp':
        for off in ('0x88', '0x8c'):
            field = f'*(TESForm**)((char*)this + {off})'
            s = edit(s, f'_ref_0084e3a0({field})', f'({field})->GetFormID()')
    elif path in ('src/fallout_shared/package.cpp', 'src/fallout_shared/tesobjectcell.cpp'):
        s = edit(s, '_ref_0084e3a0(this)', 'reinterpret_cast<::TESForm*>(this)->GetFormID()', 4)
        if path.endswith('/tesobjectcell.cpp'):
            s = edit(s, '_ref_0084e3a0(worldSpace)', 'reinterpret_cast<::TESForm*>(worldSpace)->GetFormID()')

    if path == 'src/fallout_shared/tesdatahandler.cpp':
        s = edit(s, 'if (FUN_00469860(b->GetFormID()))',
                 'if (reinterpret_cast<::TESDataHandler*>(this)->FormIDExists(b->GetFormID()))')
        return s + '\n#include "fnv_x86_form_id.inl"\n'
    if path == 'src/fallout/audio/falloutradio.cpp':
        return edit(s, 'g_pDataHandlerStub->IsModLoaded(pRef->GetModIndex())',
                    '::g_dataHandler->FormIDExists(pRef->GetModIndex())')
    if path == 'src/fallout/misc/saveload/bgssaveloadchangesmap.cpp':
        return edit(s, '((TESDataHandlerAccess*)g_dataHandler)->FormIDExists(aiFormID)',
                    'g_dataHandler->FormIDExists(aiFormID)')
    if path == 'src/fallout/misc/saveload/bgssaveloadgame.cpp':
        s = edit(s, 'reinterpret_cast<TESDataHandlerSaveLoad*>(g_dataHandler)->FormIDExists(formID)',
                 'g_dataHandler->FormIDExists(formID)')
        for view, arg in [('HandlerMethods', 'index'), ('DH84', 'fm'), ('DataHandlerOps', 'form')]:
            s = edit(s, f'(({view}*)g_dataHandler)->FUN_00469860({arg})', f'g_dataHandler->FormIDExists({arg})')
    if path == 'src/fallout/misc/saveload/bgssaveloadinitialdata.cpp':
        s = edit(s, 'g_dataHandler->FUN_00469860(apReferenceInitialData->m_uiBaseFormID)',
                 'g_dataHandler->FormIDExists(apReferenceInitialData->m_uiBaseFormID)')
    if path == 'src/fallout_shared/tesobjectcell_iso_variant.cpp':
        s = edit(s, '((DHShell*)g_dataHandler)->FUN_00469860(', 'g_dataHandler->FormIDExists(')
    if path == 'src/fallout_shared/package.cpp':
        for arg, count in [('GetHavokWorldObjectCountInSceneGraph_0084e3a0()', 2), ('_ref_0084e3a0()', 1)]:
            s = edit(s, f'!g_dataHandler->FormIDExists({arg})', f'!::g_dataHandler->FormIDExists({arg})', count)
        s = edit(s, '!DAT_011c3f2c->FUN_00469860(GetHavokWorldObjectCountInSceneGraph_0084e3a0())',
                 '!::g_dataHandler->FormIDExists(reinterpret_cast<::TESForm*>(this)->GetFormID())')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        s = edit(s, 'g_dataHandler->FUN_00469860(((Refr*)this)->GetHavokWorldObjectCountInSceneGraph_0084e3a0())',
                 'g_dataHandler->FormIDExists(reinterpret_cast<::TESForm*>(this)->GetFormID())')
    return s


def port_form_reads(s, path):
    s = form_identifiers(s, path)
    # 00401170 zero-extends +4; 00440DA0 tests the 0x800 flag at +8.
    # Both are nonvirtual. Remove declarations that hide their definitions.
    if path == 'include/TESForm.h':
        return edit(s, '    bool GetDisabled();\n', '')
    if path == 'include/TESBoundObject.h':
        return edit(s, '    int GetFormType() const;\n', '')
    if path == 'include/TESObject.h':
        return edit(s, '    int GetFormType() const;\n    unsigned int GetFormType();\n', '')
    if path == 'src/staging/blk_00460000_od.cpp':
        return edit(s, 'return form && form->FNV_GetFormType()', 'return form && form->GetFormType()')
    if path == 'src/staging/blk_00940000_od.cpp':
        return edit(s, 'apObject->FNV_GetFormType()', 'apObject->GetFormType()', 2)
    if path in CALLS:
        for prefix, count in zip(('FNV_', '_FNV_'), CALLS[path]):
            if count:
                s = edit(s, '->' + prefix + 'GetFormType()', '->GetFormType()', count)
    return s
