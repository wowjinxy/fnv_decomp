"""Restore the PC cell reference list and separate process change flag."""
from x86_cell_eviction import WORLD, HANDLER
from x86_doors import block, edit

CELL = 'src/fallout_shared/tesobjectcell.cpp'
MOBILE = 'src/fallout/ai/mobileobject.cpp'


def cell_process(text, path):
    if path == 'include/ProcessLists.h':
        return edit(text, '    void AddMobileObjectToList(MobileObject*);',
                    '    void AddMobileObjectToList(MobileObject*);\n'
                    '    void ChangeProcessLevel(BSSimpleList<TESObjectREFR*>*, bool);')
    if path == 'include/MobileObject.h':
        return edit(text, '    unsigned int GetCurrentProcessLevel();',
                    '    unsigned int GetCurrentProcessLevel();\n    void ClearCurrentProcess();')
    if path == 'include/TESObjectCELL.h':
        return edit(text, '    void* GetRefList_009604f0(unsigned char flag);\n', '')
    if path == MOBILE:
        return block(text, 'struct FUN_00931e80_shell : public MobileObject\n', 'struct FUN_00931fb0_shell',
                     'extern PlayerCharacter* _g_thePlayer;\n#include "fnv_win32_cell_process.inl"\n\n')
    if path == HANDLER:
        text = block(text, 'struct DeletionGameState\n', 'struct DeletionQueueMethods\n',
                     'extern PlayerCharacter* _g_thePlayer;\n')
        text = edit(text, '    void ChangeProcessLevel(bool);\n', '')
        return edit(text, 'apCell->ChangeProcessLevel(!DAT_011dea3c->FUN_0094df60());',
                    'cell->ChangeProcessLevel(!::_g_thePlayer->IsSleepingOrResting());')
    if path == WORLD:
        return edit(text, 'sceneTmp->ChangeProcessLevel(true);',
                    'reinterpret_cast<::TESObjectCELL*>(sceneTmp)->ChangeProcessLevel(true);')
    if path == CELL:
        text = block(text, 'struct WorkerMobile\n', 'struct TESObjectSTAT;',
                     '#include "../../include/ProcessLists.h"\nextern ProcessLists g_processLists;\n\n')
        text = block(text, 'struct FUN_0096e150_shell\n', '// @fnv 0x0054af40', '')
        start = text.index('void TESObjectCELL::ChangeProcessLevel(')
        end = text.index('\n}', start)
        text = text[:start] + '''void TESObjectCELL::ChangeProcessLevel(unsigned char abChangeLevel)
{
    CellRefLockEnter();
    ::g_processLists.ChangeProcessLevel(&references, abChangeLevel != 0);
    CellRefLockLeave();''' + text[end:]
        text = edit(text, '            ChangeProcessLevel(true);',
                    '            reinterpret_cast<::TESObjectCELL*>(this)->ChangeProcessLevel(true);')
        return edit(text, '    ChangeProcessLevel(false);',
                    '    reinterpret_cast<::TESObjectCELL*>(this)->ChangeProcessLevel(false);')
    return text
