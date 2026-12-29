"""Win32 TESSound::PickRandomFilename, 005E3630, and its file-finder boundary."""
from x86_doors import block, edit
from x86_sound_settings import MAIN, MASK

FINDER = 'src/bssystem/filefinder.cpp'
HEADER = '#include "fnv_win32_file_matches.h"'


def random_sound(s, path):
    if path == MAIN:
        return edit(s, 'void __cdecl FindDialogueFile();', HEADER + '''
static_assert(offsetof(BSAudio, pfnRandomFilenameCallback) == 0x28);''')
    if path == FINDER:
        return block(s, 'struct FileMatchList\n{', 'FileMatchList* FileFinder_BuildSingleFileList(',
                     HEADER + '\n')
    if path != MASK:
        return s
    s = edit(s, '''int strcpy_s(char* dst, size_t size, const char* src);
int strcat_s(char* dst, size_t size, const char* src);''', HEADER + '''
#include "BSGameSound.h"''')
    # FootIK and LookIK use the same CRT helper at 005ECC89 / 005ED129.
    s = '#include <cstring>\n' + edit(s, 'int strcpy_s(char* dst, size_t size, const char* src);\n', '', 2)
    s = edit(s, 'strcpy_s(str, len,', '::strcpy_s(str, len,')
    s = edit(s, 'strcpy_s(str, len3,', '::strcpy_s(str, len3,')
    s = edit(s, 'BSSimpleList<char*>* __cdecl FileFinder_BuildFileList(const char*, char*, int, int);\n', '')
    s = edit(s, 'unsigned int __cdecl FUN_00ae9d80(const char*);\n', '')
    s = edit(s, '''extern unsigned int DAT_011caf04[10];
extern char DAT_011caf2c[10];
extern char DAT_011caf36;''', '''// PC BSS 011CAF04..011CAF36. Only PickRandomFilename references these.
static unsigned int directoryHashes[10];
static signed char lastSelections[10];
static signed char historySlot;

// 005AE380 counts occupied nodes, including those after a null item.
static unsigned CountSoundMatches(const FileMatchList* node)
{
    unsigned count = 0;
    for (; node; node = node->next)
        if (node->data)
            ++count;
    return count;
}''')
    begin = s.index('bool FindDialogueFile(char* apPath)\n{')
    end = s.index('\n}', begin)
    body = s[begin:end]
    body = edit(body, 'BSSimpleList<char*>*', 'FileMatchList*', 2)
    body = edit(body, 'pFileList->ItemsInList()', 'CountSoundMatches(pFileList)')
    body = edit(body, 'FUN_00ae9d80(apPath)', 'BSGameSound::ComputeSoundNameHash(apPath)')
    body = edit(body, 'DAT_011caf04', 'directoryHashes', 2)
    body = edit(body, 'DAT_011caf2c', 'lastSelections', 2)
    body = edit(body, 'DAT_011caf36', 'historySlot', 3)
    body = edit(body, 'historySlot %= 10;', 'historySlot %= 10; // 005E3852: no increment before idiv.')
    body = edit(body, 'strcpy_s(apPath, 260, pNode->GetItem());',
                'strcpy_s(apPath, 260, static_cast<const char*>(pNode->data));')
    body = edit(body, 'pNode->GetItem()', 'pNode->data', 2)
    body = edit(body, 'pNode->GetNext()', 'pNode->next')
    return s[:begin] + body + s[end:]
