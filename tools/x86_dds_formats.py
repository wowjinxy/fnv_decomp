"""Bind the native DDS conversion calls to the PC-format providers."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
HEADER = '#include "fnv_dds_formats.h"\n'


def dds_formats(text, path):
    if path == MAIN + 'nipixelformat.cpp':
        return block(text, 'struct NiPixelFormatMasks : public NiPixelFormat', '// @fnv 0x00a7cd20', HEADER)
    if path == MAIN + 'niddsreader_decl_variant.cpp':
        text = block(text, 'struct ReadCtx\n', '// @fnv 0x00a8c6e0', HEADER + '''#include "NiBinaryStream.h"
#include "NiDevImageConverter.h"
#include "NiPixelData.h"
''')
        text = block(text, 'void __cdecl NiDDSReader_Read24Bit(', '    if (fmtA != fmtB', '''void __cdecl FnvDds::Read24(NiBinaryStream* stream, NiPixelData* data, NiPixelFormat fmtA,
                            NiPixelFormat fmtB, unsigned idx, unsigned face, unsigned char)
{
    auto* base = data->m_pucPixels + data->m_puiOffsetInBytes[data->m_uiMipmapLevels] * face
               + data->m_puiOffsetInBytes[idx];
    stream->Read(base, data->GetSizeInBytes(idx));
    NiDevImageConverter::PixelFormatBitLayout info(fmtA);
    unsigned w = data->m_puiWidth[idx], h = data->m_puiHeight[idx];
''')
        return edit(text, 'info.mask0 ==', 'info.m_uiRedMask ==')
    if path != MAIN + 'niddsreader.cpp':
        return text
    text = block(text, 'NiPixelFormat __cdecl CreateFromMasks(', 'inline void NiSwap32(', HEADER)
    text = edit(text, 'kFormat = CreateFromMasks(uiRGBBitCount,',
                'kFormat = NiPixelFormatMasks::CreateFromMasks(static_cast<unsigned char>(uiRGBBitCount),')
    text = edit(text, 'NiPixelFormat __stdcall NormalizePixelFormat(',
                'NiPixelFormat NiDDSReader::NormalizePixelFormat(')

    # 00A8C7FA and 00A8CCA6 use the same mask layout. Move the expansion
    # helper above both readers and keep its namespace local to this unit.
    begin = text.index('namespace fnv_00a8cc40 {')
    end = text.index('// Reads packed pixel data from stream', begin)
    shared = text[begin:end]
    text = text[:begin] + text[end:]
    text = edit(text, '}  // namespace fnv_00a8cc40', '')
    text = block(text, 'struct MaskData\n', '// Reads one mip level from a stream',
                 shared + '}  // namespace fnv_00a8cc40\n\n')
    text = edit(text, '    MaskData masks;\n    masks.FUN_00a779b0(source);',
                '    using namespace fnv_00a8cc40;\n    ChannelInfo masks(source);')
    text = edit(text, '((FormatCompare&)source).FUN_00a765c0(dest)', 'source != dest')
    text = edit(text, '((FormatView&)source).GetPixelBitData(3) != 0', 'FnvDds::HasAlpha(source)')
    for i in range(4):
        call = f'masks.ExpandChannel(*input, {i})' if i else 'masks.ExpandChannel0(*input)'
        text = edit(text, call, f'Expand<{i}>(*input, masks)', 1 if i == 3 else 2)
    text = block(text, 'void __cdecl Convert32(', 'inline bool ReadDDSHeader(', '')
    for bits in (16, 24, 32):
        text = edit(text, f'Convert{bits}(stream,', f'FnvDds::Read{bits}(stream,')
        if bits != 24:
            text = edit(text, f'void __cdecl NiDDSReader_Read{bits}Bit(', f'void __cdecl FnvDds::Read{bits}(')
    text = edit(text, 'unsigned int face)\n{', 'unsigned int face, unsigned char)\n{', 2)
    return edit(text, '    ChannelInfo ci(srcFmt);', '    using namespace fnv_00a8cc40;\n    ChannelInfo ci(srcFmt);')
