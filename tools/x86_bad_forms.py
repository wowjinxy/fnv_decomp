"""Native Win32 invalid form warning state, disposal and the clearing flag."""
from x86_doors import SHARED, block, edit


def bad_forms(s, path):
    if path == 'include/TESDataHandler.h':
        s = edit(s, '        ~BadFormList();', '''        ~BadFormList();
        void AddHead(TESForm*);
        void ReleaseNodes();''')
        return edit(s, '    void SetClearingData(bool);',
                    '    void SetClearingData(bool);\n    void CleanUpBadForms();')
    if path == SHARED + 'tesform.cpp':
        # Native SetRefID replaces the recovered shell. The PC's sole
        # true write at 00485CD5 is behind a null test of a literal zero.
        return edit(s, 'extern unsigned char DAT_011c54b9;', '')
    if path == SHARED + 'tesdatahandler.cpp':
        # 00468656 calls 004700D0, which prepends via 0049FA20.
        s = edit(s, '(*reinterpret_cast<NiTPointerList<TESForm*>*>(listBadForms)).FindPos(pRef, 0)',
                 'listBadForms[0].FindPos(pRef, nullptr)')
        s = edit(s, '(*reinterpret_cast<NiTPointerList<TESForm*>*>(listBadForms)).AddTail(pRef);',
                 'listBadForms[0].AddHead(pRef);')
        start = s.index('void* NiTPointerListBase<NiTPointerAllocator<unsigned int>, TESForm*>::FindPos(')
        end = s.index('\n}', start)
        s = s[:start] + edit(edit(s[start:end], 'position = GetHeadPos();', 'position = m_pkHead;'),
                             'if (item == GetNext(position))', '''auto* node = static_cast<NiTListItem<TESForm*>*>(position);
        position = node->m_pkNext;
        if (item == node->m_element)''') + s[end:]
        s = '#include "NiTListItem.h"\n' + s
        # Both image bytes are zero-filled, outside .data's raw extent.
        s = edit(s, 'extern "C" unsigned char DAT_01202d63;',
                 'extern "C" { unsigned char DAT_01202d63 = 0; }\nbool DAT_011c54b9 = false;')
        s = edit(s, '    void SetCellQueueProcessing(bool);\n    void ClearPendingReferences();\n', '')
        s = edit(s, '    void FUN_00464e50();\n', '')
        s = edit(s, '    FUN_00464e50();', '    CleanUpBadForms();')
        return block(s, 'struct FUN_00464e50_list\n', 'typedef void* HANDLE;',
                     '#include "fnv_win32_bad_forms.inl"\n\n')
    if path == 'src/staging/blk_00440000_od.cpp':
        s = block(s, 'struct FUN_00450b40_Class\n', 'struct List_009e03e0\n', '''\
// 00450B40, shared by form cleanup, script file close and shutdown.
static_assert(offsetof(TESDataHandler, bClearingData) == 0x61D);
void TESDataHandler::SetClearingData(bool value)
{
    bClearingData = value;
}

''')
        s = edit(s, '    void TESDataHandler_SetClearingData(unsigned char);\n', '')
        return edit(s, '((ShutdownDataHandler*)g_dataHandler)->TESDataHandler_SetClearingData(1);',
                    '::g_dataHandler->SetClearingData(true);', 2)
    if path == SHARED + 'tesscriptfunctions.cpp':
        s = block(s, 'namespace fnv_005bfd50 {', 'struct TLSData\n',
                  'extern TESDataHandler* g_dataHandler;\nnamespace fnv_005bfd50 {\n')
        s = edit(s, 'pfile = g_dataHandler->GetListFile(pfilename);',
                 'pfile = ::g_dataHandler->GetListFile(pfilename);')
        for value, state in enumerate(('false', 'true')):
            s = edit(s, f'g_dataHandler->TESDataHandler_SetClearingData({value});',
                     f'::g_dataHandler->SetClearingData({state});')
    return s
