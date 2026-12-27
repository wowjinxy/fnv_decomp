"""Win32 TGA scanline callbacks, 00A8DCE0 -> +170 -> 00A8E120."""
from x86_doors import block, edit

HEADER = '#include "fnv_tga_reader.h"\n'


def tga_rows(text, path):
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = block(text, 'struct RleDecoder {', '// @fnv 0x00a8d8e0', HEADER)
        text = block(text, 'struct ByteDecoder {', '// Subtracts bias from each', '')
        text = edit(text, 'void __cdecl _memmove(void*,const void*,unsigned int);', '#include <string.h>')
        start = text.index('void RleDecoder::Decode(')
        end = text.index('\n}', start)
        body = text[start:end].replace('RleDecoder::', 'ClsReader::').replace('count', 'w10e')
        body = body.replace('stride', 'b114').replace('&value0', 'value').replace('_memmove(', '::memmove(')
        text = text[:start] + body + text[end:]
        text = edit(text, 'void ByteDecoder::DecodeBytes(unsigned char* src, unsigned char* dst)',
                    'void ClsReader::PackedIndices(const unsigned char* src, unsigned char* dst)')
        text = edit(text, '(count >> 1); i++)', '(w10e >> 1); i++)')
        return edit(text, '*src++ - bias;', '*src++ - static_cast<unsigned char>(w104);')
    if path != 'src/gamebryo2.2/corelibs/nimain/niddsreader.cpp':
        return text

    # Retain original converter bodies; replace local byte-offset views of
    # the same receiver with checked members, and use real thiscall methods.
    text = block(text, 'struct ClsReader : NiImageReader', 'bool Slot3(', '')
    text = block(text, '    void ReadPixels(NiBinaryStream* stream);', 'static_assert(offsetof(ClsReader, w106)', '\n')
    text = edit(text, 'bool Slot3(', 'inline bool ClsReader::Slot3(')
    text = edit(text, 'offsetof(ClsReader, b17c) == 0x17c', 'offsetof(ClsReader, value) + 3 == 0x17c')
    text = edit(text, 'Decode(stream, m_buffer, inputCapacity);', 'Decode(*stream, m_buffer, inputCapacity);')
    text = edit(text, 'int iOffset = (int)*image->m_puiOffsetInBytes + (int)image->m_pucPixels;',
                'unsigned char* iOffset = image->m_pucPixels + *image->m_puiOffsetInBytes;')
    text = block(text, 'namespace fnv_00a8dce0 {', '// Seeks to the start, reads fields', '')
    text = edit(text, '}  // namespace fnv_00a8dce0', '')
    text = edit(text, 'bool DDSReader::NiTGAReader_ReadHeader', 'bool ClsReader::NiTGAReader_ReadHeader')
    text = edit(text, '    b178 = 0;\n    d174 = 0;', '    repeat = 0;\n    run = 0;')

    for tag in ('00a8d670', '00a8d6c0'):
        text = block(text, 'struct FUN_' + tag + '_obj', '// @fnv 0x' + tag, '')
    cast = '(void(__fastcall*)(char*, int, unsigned char*, unsigned char*))'
    text = edit(text, cast, '', 6)
    for old, new in (
        ('DecodeBytes', 'PackedIndices'),
        ('Object_CopyBytesWithOffset', 'ByteIndices'),
        ('ExpandGrayToRgb', 'Gray'),
        ('ConvertRgb565ToRgb888', 'PackedRgb'),
        ('NiDDSReader_ProcessEntries_00a8d590', 'PaletteRgb'),
        ('Object_ProcessEntries_00a8d600', 'PaletteRgba'),
        ('NiDDSReader_SwapRedBlue24BitPixels', 'Bgr'),
        ('Object_ProcessEntries_00a8d6c0', 'Bgra'),
    ):
        text = edit(text, 'm_pfnPixelConverter = ' + old + ';', 'm_fn170 = &ClsReader::' + new + ';')
        if new == 'PackedIndices':
            continue
        sig = 'void __fastcall ' + old + '('
        line = text[text.index(sig):].splitlines()[0]
        args = line.split(', ')[-2:]
        text = edit(text, line, 'void ClsReader::' + new + '(const ' + args[0].removeprefix('const ') + ', ' + args[1])
    for receiver in ('(char*)thisPtr', 'pThis', 'this_ptr', 'self'):
        text = edit(text, '*(unsigned short*)(' + receiver + ' + 0x10e)', 'w10e', 2 if receiver == 'self' else 1)
    text = edit(text, 'self->width', 'w10e', 2)
    text = edit(text, '*(unsigned char*)(self + 0x104)', 'static_cast<unsigned char>(w104)')
    for receiver in ('self', 'this_ptr'):
        text = edit(text, '*(unsigned short*)(' + receiver + ' + 0x104)', 'w104')
        text = edit(text, '*(unsigned char**)(' + receiver + ' + 0x16c)', 'palette')
    return HEADER + text
