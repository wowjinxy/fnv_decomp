"""Win32 Gamebryo stream readers shared by the image and GPU cache code."""
from x86_doors import block, edit

CORE = 'src/gamebryo2.2/corelibs/'
MAIN = CORE + 'nimain/'
READS = '#include "fnv_ni_stream_reads.h"\n'
ORIGIN = '#include "fnv_file_origin.h"\n'


def port_stream_reads(text, path):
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
