"""Bind the PC image converter's DXT codec to its native pixel storage."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'


def texture_codec(text, path):
    if path == 'include/PixelDataExpander.h':
        return edit(text, '''class PixelDataExpander
{
public:
    NiPixelData* ExpandPixelData(const NiPixelData&) throw();
};''', '#include "fnv_pixel_expander.h"')
    if path == 'include/NiDevImageConverter.h':
        # The generic native pass removes the original layout padding.
        # 00A7B11B and 00A7A2C8 take the address of self + 0x780.
        return edit(text, '    PixelDataExpander m_kPixelDataExpander;',
                    '    unsigned char m_base[0x780 - sizeof(NiImageConverter)];\n'
                    '    PixelDataExpander m_kPixelDataExpander;')
    if path == MAIN + 'nidevimageconverter.cpp':
        text = edit(text, 'void __fastcall InitializeConverterCodec(void*) throw();', '')
        text = edit(text, 'InitializeConverterCodec(&self->m_kPixelDataExpander);',
                    '::new (&self->m_kPixelDataExpander) PixelDataExpander;')
        # 00A7B086 passes the embedded codec to 00A29680 (a bare ret).
        text = block(text, '    typedef void(__fastcall * InitCapsFn)(void*);',
                     '    FUN_00a76680(this);', '    m_kPixelDataExpander.~PixelDataExpander();\n')
        return text + '''
static_assert(offsetof(NiDevImageConverter, m_kPixelDataExpander) == 0x780);
static_assert(offsetof(NiDevImageConverter, m_kImageReaderList) == 0x990);
'''
    if path == MAIN + 'nitexturecodec.cpp':
        return expand(text)
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return decoders(text)
    return text


def decoders(text):
    text = block(text, 'struct DecodePair {', '// Reads two 16-bit words into four RGB colors', '''
// 00A8B4B0: output points to the first alpha byte, not an aligned word.
void PixelDataExpander::DecodeToOutput(unsigned char* output)
{
    for (unsigned i = 0; i < 8; ++i) {
        Pair pair = table[*cursor++];
        output[i * 8] = pair.first;
        output[i * 8 + 4] = pair.second;
    }
}

''')
    text = block(text, 'extern const double runtimeInitializationDouble5;',
                 '// Assigns the renderer data, releasing the previous reference', '''
// 00A8BD20: PC doubles 01015A38 and 0101E568 are 15 and 255.
PixelDataExpander::PixelDataExpander()
    : decodeA(nullptr), decodeB(&PixelDataExpander::DecodeBlockColors), cursor(nullptr), stride(0)
{
    for (unsigned i = 0; i < 256; ++i) {
        table[i].first = static_cast<unsigned char>((i & 15) / 15.0 * 255.0);
        table[i].second = static_cast<unsigned char>((i >> 4) / 15.0 * 255.0);
    }
}

// 00A8BDF0: consume a complete block even for a clipped edge.
void PixelDataExpander::CopyGeneratedRows(unsigned char* dst, unsigned width, unsigned height)
{
    unsigned char block[64];
    if (decodeA)
        (this->*decodeA)(block + 3);
    (this->*decodeB)(block);
    for (unsigned y = 0; y < height; ++y)
        std::memmove(dst + y * stride, block + y * 16, width * 4);
}

''')
    text = block(text, 'struct AlphaBlockDecoder {', '// @fnv 0x00a8b5e0', '')
    text = block(text, 'struct CustomBlockDecoder {', '// Reads two 16-bit colors, builds', '')
    for name in ('AlphaBlockDecoder', 'CustomBlockDecoder', 'BlockColorDecoder'):
        text = edit(text, 'void ' + name + '::', 'void PixelDataExpander::')
    return '#include "PixelDataExpander.h"\n#include <cstring>\n' + text


def expand(text):
    text = block(text, 'struct NiPixelFormat;', '    case 4:', '''
#include "fnv_pixel_formats.h"
#include "PixelDataExpander.h"
#include "NiPixelData.h"
#include <cstring>

// 00A8BE70: source is borrowed, result has not yet been retained.
NiPixelData* PixelDataExpander::ExpandPixelData(const NiPixelData& source) throw()
{
    switch (source.m_kPixelFormat.m_eFormat)
    {
''')
    for num, kind in enumerate(('DXT1', 'DXT3', 'DXT5'), 4):
        text = edit(text, f'case {num}:', f'case NiPixelFormat::FORMAT_{kind}:')
    text = edit(text, '&Conv::', '&PixelDataExpander::', 5)
    text = block(text, '    PixelData* out =', '                unsigned int w = uiWidth', '''
    const unsigned mips = source.m_uiMipmapLevels;
    const unsigned faces = source.m_uiFaces;
    auto* out = new NiPixelData(source.GetWidth(), source.GetHeight(), FnvPixel::Rgba32, mips, faces);
    {
        unsigned face = 0;
        while (face < faces)
        {
            for (unsigned mip = 0; mip < mips; ++mip)
            {
                cursor = source.GetPixels(mip, face);
                unsigned char* dst = out->GetPixels(mip, face);
                unsigned uiWidth = source.GetWidth(mip);
                unsigned h = source.GetHeight(mip);
''')
    return block(text, '                        Row* d =', '                        dst += 16;', '''
                        unsigned char rowBuf[64];
                        if (decodeA)
                            (this->*decodeA)(rowBuf + 3);
                        (this->*decodeB)(rowBuf);
                        for (unsigned y = 0; y < 4; ++y)
                            std::memcpy(dst + y * stride, rowBuf + y * 16, 16);
''')
