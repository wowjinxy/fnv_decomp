"""Use the same Win32 file object in the console wrappers and PC operations."""

from x86_doors import block, edit

HEADER = '#include "fnv_system_file.h"\n'


def platform_io(text):
    # This staging unit has its own Win32 declarations, not windows.h.
    text = block(text, 'struct S_00aff060_Class', '// @fnv 0x00aff060',
                 HEADER + 'extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void*);\n')
    text = edit(text, 'S_00aff060_Class::BSSystemFile_DoFlush()', 'BSSystemFile::DoFlush()')
    text = edit(text, 'DAT_00fdf138(this->unk10)', 'FlushFileBuffers(handle)')
    text = block(text, 'struct S_008785e0\n', '// @fnv 0x00afeac0', '')
    text = edit(text, 'S_008785e0::OpenFile', 'BSSystemFile::OpenFile')
    text = edit(text, '__int64 fileSize;', 'Size fileSize;')
    text = edit(text, 'this->BSSystemFile_DoSeek(0, 0, 2, (int)&fileSize)', 'DoSeek(0, 2, &fileSize)')
    for suffix, field, count in (('04', 'accessMode', 1), ('08', 'openMode', 3),
                                 ('0c', 'allowAsync', 2), ('10', 'handle', 4)):
        text = edit(text, 'this->m_unk' + suffix, field, count)
    # 00AFECD0/00AFEDE0 take four stack words, but Win32 sees only the
    # low word of the byte count. Both output words are set on success.
    text = block(text, 'struct Win32ReadFile\n', '// @fnv 0x00afecd0', '')
    text = edit(text, 'Win32ReadFile::Read(void* apBuffer, unsigned int auiSize, int aiUnused, unsigned __int64* apuiRead)',
                'BSSystemFile::DoRead(void* apBuffer, Size auiSize, Size* apuiRead)')
    text = edit(text, 'dwSize6 = auiSize;', 'dwSize6 = static_cast<DWORD>(auiSize);')
    text = edit(text, 'ReadFile(hFile, apBuffer, dwSize6', 'ReadFile(handle, apBuffer, dwSize6')
    text = block(text, 'class FUN_00aff090_cls\n', '// @fnv 0x00aff090', '')
    text = edit(text, 'FUN_00aff090_cls::CloseHandleWrapper()', 'BSSystemFile::Close()')
    text = edit(text, 'CloseHandle(m_hHandle);', 'CloseHandle(handle);')
    text = block(text, 'struct SystemFileWriter : Win32ReadFile', '// @fnv 0x00afede0', '')
    text = edit(text, 'SystemFileWriter::BSSystemFile_DoWrite(void* buf, DWORD len, int unused, unsigned __int64* outRead)',
                'BSSystemFile::DoWrite(const void* buf, Size len, Size* outRead)')
    text = edit(text, 'n = len;\n        status = WriteFile(hFile, buf, n, &nRead, 0);',
                'n = static_cast<DWORD>(len);\n        status = WriteFile(handle, buf, n, &nRead, 0);')
    return edit(text, 'if (bInvalid)', 'if (allowAsync)', 2)


def system_file(text, path):
    if path == 'src/bssystem/console/bssystemfile_console.cpp':
        return block(text, 'struct FUN_008526d0_shell', '// @fnv 0x00aff0b0',
                     '#include <windows.h>\n#include "fnv_system_file_ops.inl"\n\n')
    if path == 'src/staging/blk_00ae0000_od.cpp':
        return platform_io(text)
    if path == 'src/staging/blk_00b00000_od.cpp':
        text = block(text, 'struct FUN_00b00950\n', 'struct FUN_00b01bc0_class',
                     HEADER + '''// @fnv 0x00b00950
BSSystemFile::~BSSystemFile()
{
    Close();
}

''')
        return block(text, 'struct FUN_00afeac0_shell\n', 'struct FUN_00b12b50_class',
                     '''// @fnv 0x00b00900
BSSystemFile::BSSystemFile(const char* path, int access, int mode, bool async)
    : result(0), accessMode(access), openMode(mode), allowAsync(async)
{
    result = OpenFile(path);
}

''')
    if path == 'src/unmapped/setfilepointerex.cpp':
        text = block(text, 'class O\n', '// @fnv 0x00afeef0', HEADER)
        text = edit(text, 'O::BSSystemFile_DoSeek(__int64 auiOffset, DWORD aeWhence, LARGE_INTEGER* auiPos)',
                    'BSSystemFile::DoSeek(__int64 auiOffset, DWORD aeWhence, Size* auiPos)')
        text = edit(text, 'if (m_bFlag)', 'if (allowAsync)')
        text = edit(text, 'SetFilePointerEx(m_hFile,', 'SetFilePointerEx(handle,')
        return edit(text, '*auiPos = newPos;', '*auiPos = newPos.QuadPart;')
    if path == 'src/unmapped/getfilesizeex.cpp':
        text = block(text, 'extern "C"\n', '// @fnv 0x00aff000', '#include <windows.h>\n' + HEADER)
        text = edit(text, 'unsigned int FUN_00aff000_tbl::GetValue(unsigned int* param)',
                    'int BSSystemFile::DoGetSize(Size* param)')
        text = edit(text, 'unsigned __int64 local;', 'LARGE_INTEGER local;')
        text = edit(text, 'GO(this->m10, &local)', '::GetFileSizeEx(handle, &local)')
        text = edit(text, '*(unsigned __int64*)param = local;', '*param = local.QuadPart;')
        return edit(text, '*(unsigned __int64*)param = 0;', '*param = 0;')
    if path == 'src/fallout_shared/facegen/bsfacegenmodel.cpp':
        text = block(text, 'struct FileSizeInfo\n', '// @fnv 0x0065c1f0', HEADER)
        text = edit(text, 'FileSizeInfo::ErrorCode FileSizeInfo::GetFileSize', 'int BSSystemFile::GetFileSize')
        return block(text, '    FileSizeInfo::ErrorCode eError;', '    return eError;',
                     '''    BSSystemFile file(apcPath, 0, 0, false);
    int eError = file.result;
    if (!eError)
        eError = file.GetSize(auiSize);
    else
        auiSize = 0;
''')
    if path == 'src/staging/blk_00860000_od.cpp':
        text = block(text, 'class SSFile\n', '// BITMAPFILEHEADER + BITMAPINFOHEADER', HEADER)
        text = edit(text, 'SSFile kFileLast(acPathCur, 2, 2, 0);', 'BSSystemFile kFileLast(acPathCur, 2, 2, false);')
        text = edit(text, '!kFileLast.Modelloader_GetReferencedThis()', '!kFileLast.result')
        return edit(text, 'kFileLast.SetAndReturnPointer(', 'kFileLast.Write(', 2)
    return text
