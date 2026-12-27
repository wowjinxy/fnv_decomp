"""Win32 Gamebryo stream readers shared by the image and GPU cache code."""
from x86_doors import block, edit

CORE = 'src/gamebryo2.2/corelibs/'
MAIN = CORE + 'nimain/'
READS = '#include "fnv_ni_stream_reads.h"\n'
ORIGIN = '#include "fnv_file_origin.h"\n'


def archive_transfers(text):
    text = edit(text, 'extern int DAT_010a2480;\n', '', 2)
    text = edit(text, 'extern int DAT_010a2484;\n', '', 2)
    text = edit(text, 'DAT_010a2480', 'FnvFileOrigin::Begin', 2)
    text = edit(text, 'DAT_010a2484', 'FnvFileOrigin::Current', 2)
    text = block(text, '// 0x00afb7a0: the three low-level NiFile calls', '    int GetCurrentPos()',
                 '''static_assert(offsetof(NiFile, m_uiFilePos) == 0x1c && offsetof(NiFile, m_pBuffer) == 0x20);
static_assert(offsetof(NiFile, m_pFile) == 0x24 && offsetof(BSFile, m_uiBufferSize) == 0x150);
struct ArchiveRead : Archive
{
''')
    # The two directory seeks remain virtual. AFB9B8 explicitly calls
    # NiFile::Seek after clearing the archive's read size and position.
    view = 'reinterpret_cast<ArchiveRead*>(GetArchive())->'
    text = edit(text, view + 'NiFile_Seek(end, FnvFileOrigin::Current);',
                'GetArchive()->NiFile::Seek(end, FnvFileOrigin::Current);')
    text = edit(text, view + 'NiFile_GetBuffer()', 'GetArchive()->m_pBuffer', 3)
    text = edit(text, view + 'FUN_00aa1570(', 'GetArchive()->NiFile::FileRead(', 2)
    return ORIGIN + edit(text, '    FUN_00ec44d0(dest, source, size);',
                         '    ::memmove(dest, source, size);')


def port_stream_reads(text, path):
    if path == 'src/bssystem/archive.cpp':
        return archive_transfers(text)
    if path == 'src/bssystem/bsfile_ob1_variant.cpp':
        text = edit(text, '    unsigned int FUN_00aa1570(void* pBuffer, unsigned int uiBytes);\n', '')
        return edit(text, 'uiRead = FUN_00aa1570(m_pBuffer, m_uiBufferAllocSize);',
                    '''static_assert(offsetof(FileObject, unk1c) == offsetof(NiFile, m_uiFilePos));
                static_assert(offsetof(FileObject, m_pFile) == offsetof(NiFile, m_pFile));
                uiRead = reinterpret_cast<NiFile*>(this)->FileRead(m_pBuffer, m_uiBufferAllocSize);''')
    if path == 'src/fallout/misc/saveload/bgssaveloadfile.cpp':
        text = edit(text, 'extern int DAT_010a2484;\n', '')
        return ORIGIN + edit(text, 'file->Seek(aiPosition, DAT_010a2484);',
                             'file->Seek(aiPosition, FnvFileOrigin::Current);')
    if path == 'src/staging/blk_00ae0000_od.cpp':
        text = edit(text, 'extern int DAT_010a2484;\n', '')
        return edit(text, 'originX = DAT_010a2484;', 'originX = FnvFileOrigin::Current;')
    if path == 'src/staging/blk_00a40000_o2.cpp':
        return block(text, 'struct FUN_00a57580_cls\n', 'struct FUN_00a59c60_target\n', READS + '''
// @fnv 0x00a57580
void __cdecl ReadStreamBool(NiBinaryStream& stream, bool& value)
{
    FnvStream::Read(stream, &value, 1, 1);
}

// @fnv 0x00a575b0
void __cdecl NiStreamLoadBinary_00a575b0(NiBinaryStream& stream, unsigned int& value)
{
    FnvStream::Read(stream, &value, 4, 4);
}

''')
    if path == MAIN + 'nigpuprogramcache.cpp':
        text = edit(text, '// @fnv 0x00a8d8b0', READS + '// @fnv 0x00a8d8b0')
        text = block(text, '    unsigned int tmp = 1;\n    *(int*)((char*)apState + 4)',
                     '\n}', '    FnvStream::Read(*apState, b, c, 1);')
        text = edit(text, 'void __cdecl AdvancePosition(NiFile* pkFile, char* pcBuffer, unsigned int uiLen);\n', '')
        text = edit(text, 'void __cdecl InvokeAndAccumulate(NiFile* pkFile, bool* pbValue);\n', '')
        text = edit(text, 'void __cdecl NiStreamLoadBinary_00a575b0(NiFile* pkFile, unsigned int* puiValue);\n', '')
        text = edit(text, 'InvokeAndAccumulate(pkFile, &bLittleEndian);',
                    'ReadStreamBool(*pkFile, bLittleEndian);')
        return edit(text, 'NiStreamLoadBinary_00a575b0(pkFile, &uiVersion);',
                    'NiStreamLoadBinary_00a575b0(*pkFile, uiVersion);')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = edit(text, 'void __cdecl AdvancePosition(S_00a8d8b0*, void*, unsigned int);', READS)
        # Keep the converter's reconstructed external name. Only its four
        # transfers at 00A8DB18/DB6D/DBEE/DC55 need the typed stream.
        return edit(text, 'AdvancePosition(stream, in, pixelCount',
                    'AdvancePosition(reinterpret_cast<NiBinaryStream*>(stream), in, pixelCount', 4)
    if path == MAIN + 'niddsreader.cpp':
        text = edit(text, 'void __cdecl NiStreamLoadBinary_00a575b0(NiBinaryStream& kStream, unsigned int& uiValue);',
                    READS)
        text = edit(text, 'extern int DAT_010a2484;\n', '', 2)
        return ORIGIN + edit(text, ', DAT_010a2484);', ', FnvFileOrigin::Current);', 4)
    if path in (CORE + 'nisystem/nifile_iso_variant.cpp', 'src/staging/blk_00a80000_o2_noehsc_variant.cpp'):
        text = edit(text, 'extern int DAT_010a2484;\n', '')
        count = 1 if path.startswith(CORE) else 2
        return ORIGIN + edit(text, ', DAT_010a2484);', ', FnvFileOrigin::Current);', count)
    return text
