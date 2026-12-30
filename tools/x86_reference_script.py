"""Win32 00565730: publish the reference script before cloning locals."""
from x86_doors import block, edit
from x86_ref_orientation import MAIN, REF, SHARED

INIT = SHARED + 'tesobjectrefr_ctx_variant.cpp'
INVENTORY = SHARED + 'inventorychanges.cpp'
DECL = '    void TESObjectREFR_InitScript();\n'


def reference_script(s, path):
    if path == INVENTORY:
        # Four spellings point to the same PC 01020778 string.
        s = edit(s, 'extern const char g_inventoryChangesSourceFilename[];', '', 9)
        s = edit(s, 'fnv_004be5a0::g_inventoryChangesSourceFilename', '::g_inventoryChangesSourceFilename', 2)
        return (r'extern const char g_inventoryChangesSourceFilename[] = '
                r'"D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\InventoryChanges.cpp";' + '\n' + s)
    if path == INIT:
        s = block(s, 'struct FUN_00565730_shell : public TESObjectREFR', 'struct FUN_00419ed0_shell', '')
        s = edit(s, 'TESBoundObject* __fastcall _FNV_GetObjectReference(TESObjectREFR*);\n', '')
        s = block(s, 'struct VRefStandin\n', '// @fnv 0x00565730', '')
        s = edit(s, 'void FUN_00565730_shell::TESObjectREFR_InitScript()', 'void TESObjectREFR::TESObjectREFR_InitScript()')
        s = edit(s, '((RefH*)this)->IsDeleted()', 'IsDeleted()')
        s = edit(s, '((BaseExtraList*)((XActor*)this)->GetExtra())->GetExtraData(0xd)',
                 'GetExtraData()->BaseExtraList::GetExtraData(0xd)')
        s = edit(s, '((XActor*)this)->GetExtra()', 'GetExtraData()', 2)
        s = edit(s, '((VRefStandin*)this)->GetBaseObj()', 'reinterpret_cast<TESBoundObject*>(GetActorUnk0148())')
        return edit(s, '_FNV_GetObjectReference(this)', 'GetObjectReference()')
    if path == MAIN:
        s = edit(s, 'struct FUN_00565730_S\n{\n' + DECL + '};\n', '')
        return edit(s, '((FUN_00565730_S*)::_g_thePlayer)->TESObjectREFR_InitScript()',
                    '::_g_thePlayer->TESObjectREFR_InitScript()')
    if path == SHARED + 'tes.cpp':
        return edit(edit(s, DECL, ''), 'apRef->TESObjectREFR_InitScript()',
                    'reinterpret_cast<::TESObjectREFR*>(apRef)->TESObjectREFR_InitScript()')
    if path == SHARED + 'tesactorbasedata.cpp':
        return edit(edit(s, DECL, ''), '((RefShell*)apRef)->TESObjectREFR_InitScript()',
                    'apRef->TESObjectREFR_InitScript()')
    if path == REF:
        return edit(edit(s, DECL, ''), '    TESObjectREFR_InitScript();',
                    '    reinterpret_cast<::TESObjectREFR*>(this)->TESObjectREFR_InitScript();')
    return s
