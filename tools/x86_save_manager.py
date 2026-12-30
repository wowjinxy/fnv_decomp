"""Share the PC save manager, its three countdowns and its actual storage."""
from x86_doors import block, edit
from x86_loading_query import SAVE

MANAGER = 'include/BGSSaveLoadManager.h'
STAGE = 'src/staging/blk_00840000_od.cpp'
BOX = 'src/fallout/interface/listbox.cpp'
START = 'src/fallout/interface/menus/startmenu.cpp'
FILE = 'src/fallout/misc/saveload/bgssaveloadfile.cpp'
LIST = 'src/bscore/bssimplelist_h_unit.cpp'
INCLUDE = '#include "fnv_win32_save_manager.h"\n'


def save_manager(s, path):
    if path == MANAGER:
        s = edit(s, '#pragma once', '#pragma once\n#include "BSStringT.h"')
        s = edit(s, '    bool bShouldSystemSave;', '    unsigned char bShouldSystemSave; // +11 is a countdown')
        s = edit(s, '    unsigned char sSystemSaveName[8];', '''    BSStringT<char> sSystemSaveName;

    BGSSaveLoadManager();
    ~BGSSaveLoadManager();''')
        return edit(s, '    void ResetAndUpdate();\n', '')
    if path == LIST:
        marker = 'template class BSSimpleList<unsigned int>;'
        return edit(s, marker, marker + '''

class BGSSaveLoadFileEntry;
template BSSimpleList<BGSSaveLoadFileEntry*>::BSSimpleList();
template BSSimpleList<BGSSaveLoadFileEntry*>::~BSSimpleList();
template void BSSimpleList<BGSSaveLoadFileEntry*>::RemoveAll();''')
    if path == START:
        # 007D3190 repeatedly fetches the first entry, including after setup.
        s = block(s, 'struct SaveEntryNode\n', 'void __cdecl nullsub_330();',
                  '#include "BSSimpleList.h"\n')
        s = edit(s, '*((SaveEntryNode*)*DAT_011de134)->FUN_006815c0()',
                 '::DAT_011de134->pSaveGameList->m_item', 4)
        s = edit(s, '(SaveEntryNode*)*DAT_011de134', '::DAT_011de134->pSaveGameList', 2)
        s = block(s, '// BGSSaveLoadManager.h does not yet declare the cleanup',
                  'extern FloatOptionAccess g_011d9774;', '')
        return INCLUDE + edit(s, 'static_cast<fnv_007cb5b0::StartMenuSaveLoadCleanup*>(fnv_007cb5b0::DAT_011de134)',
                              '::DAT_011de134')
    if path == FILE:
        return block(s, '// Deletes the objects stored at indices 0, 6, 5, 3 and 4',
                     'struct FUN_008467b0_shell', '''static_assert(offsetof(BGSSaveLoadFileEntry, pFileName) == 0);
static_assert(offsetof(BGSSaveLoadFileEntry, m_pStringBeforeSaveFileName) == 0x0c);
static_assert(offsetof(BGSSaveLoadFileEntry, m_pSaveFileName) == 0x10);
static_assert(offsetof(BGSSaveLoadFileEntry, pLocation) == 0x14);
static_assert(offsetof(BGSSaveLoadFileEntry, m_pStringAfterLocation) == 0x18);
// @fnv 0x00846690
void __fastcall Bgssaveloadfile_ReleaseStorage_00846690(BGSSaveLoadFileEntry* entry)
{
    ::operator delete(entry->pFileName);
    ::operator delete(entry->m_pStringAfterLocation);
    ::operator delete(entry->pLocation);
    ::operator delete(entry->m_pStringBeforeSaveFileName);
    ::operator delete(entry->m_pSaveFileName);
}

''')
    if path == BOX:
        return block(s, 'struct OwnedRecord\n', '// These game helpers have C++ linkage;',
                     '#include "fnv_win32_save_list.inl"\n\n')
    if path == STAGE:
        return stage(s)
    if path != SAVE:
        return s
    s = block(s, '// pdb: class FaderManager, size 0x8 (here 0x1)', 'class ChallengeManager\n',
              '#include "fnv_win32_fader.h"\n' + INCLUDE + '\n')
    s = edit(s, 'reinterpret_cast<FaderManager*>(DAT_011d8804)', 'DAT_011d8804', 7)
    s = edit(s, '->BeginFade((FADER_ENUM)1,', '->AddFader(FADER_ENUM_FADER_TO_BLACK,')
    for index, color in enumerate(('BLACK', 'WHITE'), 1):
        s = edit(s, f'HasFader((FADER_ENUM){index})', f'HasFader(FADER_ENUM_FADER_TO_{color})', 3)
    s = edit(s, 'reinterpret_cast<unsigned char&>(bShouldSystemSave)', 'bShouldSystemSave', 3)
    s = edit(s, 'void BGSSaveLoadManager::ResetAndUpdate()', 'void BGSSaveLoadManager::Autosave()')
    s = edit(s, 'extern const char DAT_0107fae0[];', 'extern const char DAT_0107fae0[] = "autosave";')
    s = edit(s, 'extern const char DAT_01012058[];', 'extern const char DAT_01012058[] = "%s %s";')
    s = edit(s, 'extern "C" const char g_quicksaveName[];',
             'extern "C" const char g_quicksaveName[] = "quicksave"; // 0107FAD4')
    s = edit(s, 'extern "C" const char g_autosaveName[];',
             'static const char systemSavePrefix[] = "systemsave"; // 0107FAEC')
    s = edit(s, 'g_autosaveName', 'systemSavePrefix', 4)
    s = block(s, 'struct S7010\n', 'float __cdecl Main_QFrameAnimTime(void);', '')
    s = edit(s, 'reinterpret_cast<S7010*>(reinterpret_cast<char*>(this) + 0x30)->Length()',
             'sSystemSaveName.Length()')
    return edit(s, 'reinterpret_cast<::BSStringT<char>*>(reinterpret_cast<char*>(this) + 0x30)->Set(',
                'sSystemSaveName.Set(')


def stage(s):
    # All of these fragments belong to the same 38h object. Do not
    # instantiate the empty 84FDA0 stand-in in the create path.
    s = block(s, 'struct FUN_0084fe50_class\n', 'struct FUN_0084fec0_shell\n', '')
    s = block(s, 'extern void* DAT_011de134;\n', 'namespace fnv_00850720 {',
              '#include "fnv_win32_save_lifetime.inl"\n\n')
    s = block(s, 'struct FUN_0084fda0_SubObj\n', 'struct FUN_008531b0_base\n', '')
    s = block(s, 'namespace fnv_0084fd30 {', '// Members the file\'s BaseProcess/HighProcess', '')
    s = edit(s, 'extern BGSSaveLoadManager* DAT_011de134;\n', '')
    s = edit(s, 'void __fastcall Bgssaveloadfile_ReleaseStorage_00846690(void** self);',
             'void __fastcall Bgssaveloadfile_ReleaseStorage_00846690(BGSSaveLoadFileEntry*);')
    return edit(s, 'Bgssaveloadfile_ReleaseStorage_00846690((void**)this);',
                'Bgssaveloadfile_ReleaseStorage_00846690(reinterpret_cast<BGSSaveLoadFileEntry*>(this));')
