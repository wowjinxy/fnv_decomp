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


# These PC callers load the handler at 011C3F2C and pass one ID to
# 00469860. Keep their original argument expressions and branch polarity.
ID_CHECKS = {
    'src/fallout/ai/combat/projectile.cpp': {
        '009b41b0': '((DataHandler*)DAT_011c3f2c)->FUN_00469860',
    },
    'src/fallout/interface/menus/hudmainmenu.cpp': {
        '0077eac0': 'g_dataHandler->FormIDExists',
    },
    'src/fallout_shared/bgsprojectile.cpp': {
        '004fd510': 'g_dataHandler->IsValid',
    },
    'src/fallout_shared/extradatalist.cpp': {
        '00424960': 'DAT_011c3f2c->FUN_00469860',
        '00426a30': 'DAT_011c3f2c->FUN_00469860',
        '0042dae0': '(*(Manager42**)&DAT_011c3f2c)->FUN_00469860',
        '00422c40': 'DAT_011c3f2c->FUN_00469860',
    },
    'src/fallout_shared/extradatalist_rtti2_variant.cpp': {
        '004235e0': 'DAT_011c3f2c->FUN_00469860',
        '00426020': 'DAT_011c3f2c->FUN_00469860',
    },
    'src/fallout_shared/extradatalist_rtti_variant.cpp': {
        '00428150': 'DAT_011c3f2c->Check',
    },
    'src/fallout_shared/tesobjectcell.cpp': {
        '00552bd0': 'DAT_011c3f2c->FUN_00469860',
        '00585e00': 'DAT_011c3f2c->Test',
    },
    'src/fallout_shared/tesobjectrefr.cpp': {
        '0084e730': 'g_dataHandler->FormIDExists',
    },
    'src/fallout_shared/tessaveloadgame.cpp': {
        '00861820': 'g_pkList->FUN_00469860',
    },
    'src/fallout_shared/tesscriptfunctions.cpp': {
        '005c05f0': 'g_dataHandler->FormIDExists',
        '005ccf50': '((DataHandler5ccf50*)g_dataHandler)->FormIDExists',
        '005cd0e0': '(*(ManagerCD**)&DAT_011c3f2c)->FUN_00469860',
        '009bc8f0': '((HandlerAccess*)g_dataHandler)->FUN_00469860',
        '005c09c0': 'FUN_005c09c0_ns::DAT_011c3f2c->FUN_00469860',
    },
    'src/staging/blk_00440000_od.cpp': {
        '00459490': 'g_dataHandler->IsValidRefID',
    },
    'src/staging/blk_00840000_od.cpp': {
        '00859120': 'DAT_011c3f2c->FUN_00469860',
    },
    'src/staging/blk_009a0000_od.cpp': {
        '009beb00': 'g_dataHandler->CheckForm',
    },
}

# The other consumers of these global declarations were checked separately.
# In particular 00450770 still uses ShutdownDataHandler's own methods.
HANDLER_VIEWS = {
    'src/fallout/interface/menus/hudmainmenu.cpp': 'DataHandler',
    'src/fallout_shared/bgsprojectile.cpp': 'ProjDataHandler',
    'src/fallout_shared/tesscriptfunctions.cpp': 'DataHandler',
    'src/staging/blk_00440000_od.cpp': 'DataHandlerStub',
    'src/staging/blk_009a0000_od.cpp': 'PDataHandler',
}


def handler_checks(s, path):
    if path not in ID_CHECKS:
        return s
    if path == 'src/fallout/ai/combat/projectile.cpp':
        s = edit(s, 'if (!g_dataHandler->TESDataHandler_GetClearingData())',
                 'if (!fnv_009bc470::g_dataHandler->TESDataHandler_GetClearingData())')
    if path in HANDLER_VIEWS:
        s = edit(s, f'extern {HANDLER_VIEWS[path]}* g_dataHandler;', 'extern TESDataHandler* g_dataHandler;')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        s = edit(s, 'extern HandlerView* g_dataHandler;', 'extern TESDataHandler* g_dataHandler;')
        s = edit(s, 'AddonView* geometry = g_dataHandler->FUN_004617e0(',
                 'AddonView* geometry = reinterpret_cast<HandlerView*>(g_dataHandler)->FUN_004617e0(')
    for address, method in ID_CHECKS[path].items():
        start = s.index('// @fnv 0x' + address)
        end = s.index('\n}', start)
        count = 2 if address == '00861820' else 1
        body = edit(s[start:end], method + '(', '::g_dataHandler->FormIDExists(', count)
        if address == '00426a30':
            # The save path stores AL in a byte, not a promoted int.
            body = edit(body, '? ::g_dataHandler->FormIDExists(',
                        '? (unsigned char)::g_dataHandler->FormIDExists(')
        s = s[:start] + body + s[end:]
    # Keep this unit's original class tags ahead of the handler's forward
    # declarations; otherwise MSVC changes two unrelated decorated names.
    tags = ('class BGSMusicType;\nclass BGSEncounterZone;\n'
            if path == 'src/fallout_shared/tesscriptfunctions.cpp' else '')
    return tags + '#include "TESDataHandler.h"\nextern TESDataHandler* g_dataHandler;\n' + s


def form_identifiers(s, path):
    s = handler_checks(s, path)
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
