"""Wire the script initialization and activation loops to their Win32 owners."""
from x86_doors import SHARED, edit, block


def port_cell_scripts(s, path):
    if path == 'include/TESDataHandler.h':
        return edit(s, '    void FixAllScriptIDs();', '    void FixAllScriptIDs();\n    void InitializeCellData();')
    if path == 'include/TESObjectREFR.h':
        return edit(s, '    void TESObjectREFR_RunScript();',
                    '    bool TESObjectREFR_RunScript();\n    bool UpdateChildActivates();')
    if path == 'include/ExtraActivateRefChildren.h':
        return edit(s, 'BSSimpleList<TESObjectREFR*> ChildList;',
                    'BSSimpleList<struct ReferenceFloatEntry*> ChildList;')
    if path == SHARED + 'tesdatahandler.cpp':
        s = edit(s, '    void InitializeCellData();\n', '')
        s = edit(s, 'void __fastcall FUN_00462fb0(TESDataHandler*);\n', '')
        s = edit(s, 'then calls FUN_00462fb0 on this TESDataHandler.', 'then initializes cell scripts.')
        s = edit(s, '    FUN_00462fb0(this);', '    InitializeCellData();')
        s = edit(s, 'pOtherInventory->InventoryChanges_RunScripts(changes);',
                 'reinterpret_cast<InventoryChanges*>(pOtherInventory)->RunScripts(changes);')
        start = s.index('// Calls FUN_0054c740(1, 1) on each camera path')
        end = s.index('\n}', s.index('void TESDataHandlerUnitOperations::InitializeCellData()', start)) + 2
        return s[:start] + '''static_assert(offsetof(TESWorldSpace, pPersistentCell) == 0x34);
// @fnv 0x00462fb0
void TESDataHandler::InitializeCellData()
{
    const unsigned count = arrayInteriorCells->GetSize();
    for (unsigned i = 0; i < count; ++i)
        if (auto* cell = arrayInteriorCells->GetAt(i))
            cell->RunScripts(true, true);
    for (auto* node = GetTESWorldSpaceList(); node; node = node->m_pkNext)
        if (auto* world = node->m_item)
            if (auto* cell = world->pPersistentCell)
                cell->RunScripts(true, true);
}''' + s[end:]
    if path == SHARED + 'tesobjectcell.cpp':
        start = s.index('namespace fnv_0054c740 {')
        tail = '}  // namespace fnv_0054c740'
        end = s.index(tail, start) + len(tail)
        s = s[:start] + s[end:]
        return s + '\n#include "fnv_win32_cell_scripts.inl"\n'
    if path == SHARED + 'tesobjectrefr.cpp':
        s = block(s, 'namespace fnv_00565870 {', '}  // namespace fnv_00565870', '')
        s = edit(s, '}  // namespace fnv_00565870', '')
        s = block(s, 'struct TimedAction\n', 'class B56B250BoundObject\n', '')
        s = block(s, 'namespace s55d310 {', 'extern unsigned int DAT_01187020;', '')
        return s + '\n#include "fnv_win32_reference_scripts.inl"\n'
    if path == SHARED + 'extradatalist.cpp':
        s = block(s, 'struct FUN_00418800_shell : public ExtraDataList\n',
                  '// Returns the Script pointer stored in the extra data of type 0x0D',
                  'static_assert(offsetof(ExtraScript, pScript) == 0xc);\n')
        s = edit(s, 'Script* FUN_00418800_shell::ExtraDataList_GetScript()', 'Script* ExtraDataList::ExtraDataList_GetScript()')
        s = edit(s, '((FUN_00418800_shell*)apCopy)->ExtraDataList_GetScript()', 'apCopy->ExtraDataList_GetScript()', 2)
        return edit(s, 'return *(Script**)((char*)pScript + 0x0C);', 'return static_cast<ExtraScript*>(pScript)->pScript;')
    if path == SHARED + 'inventorychanges.cpp':
        return inventory(s)
    return s


def inventory(s):
    s = block(s, 'struct C004d2480\n', '// Locks g_011c64e0,',
              'static_assert(offsetof(InventoryChanges, pListofChanges) == 0);\n'
              'static_assert(offsetof(InventoryChanges, bcountdirty) == 0x10);\n'
              'static_assert(offsetof(InventoryStackRecord, pContainerObj) == 8);\n')
    start = s.index('bool C004d2480::InventoryChanges_RunScripts(')
    end = s.index('\n}', start) + 2
    body = edit(s[start:end], 'C004d2480::InventoryChanges_RunScripts', 'InventoryChanges::RunScripts')
    body = edit(body, 'm_bChanged', 'bcountdirty', 4)
    body = edit(body, 'm_pEntryList', 'pListofChanges', 2)
    body = edit(body, 'void* pScript = ((Sh00418800*)pExtra)->ExtraDataList_GetScript();',
                'auto* pScript = pExtra->ExtraDataList_GetScript();')
    body = edit(body, '((Sh004013e0*)pScript)->GetInitialized()', 'static_cast<const TESForm&>(*pScript).GetInitialized()')
    body = edit(body, 'FNV_GetFormType((TESForm*)pScript)', 'static_cast<const TESForm&>(*pScript).GetFormType()')
    body = edit(body, '(void*)FUN_0044ddc0((InventoryItemEntry*)pItem)', 'pItem->pContainerObj')
    body = edit(body, 'reinterpret_cast<Script*>(pScript)->FUN_005ac1e0(', 'pScript->Run(')
    body = edit(body, 'reinterpret_cast<ScriptLocals*>(((Sh00418830*)pExtra)->ExtraDataList_GetScriptLocals())',
                'pExtra->ExtraDataList_GetScriptLocals()')
    return s[:start] + body + s[end:]
