"""Bind the PC conversion callbacks to NiDevImageConverter's shared layout."""

from x86_doors import block, edit


def replace_converter(text, address, name, descriptor, replacement):
    # The staging file also holds unrelated functions. Verify each boundary.
    if descriptor:
        start = text.index('struct ' + descriptor + '\n{')
    else:
        # These three packers share the descriptor removed with 00A77590.
        start = text.rindex('\n\n// ', 0, text.index('// @fnv 0x' + address)) + 2
    marker = text.index('// @fnv 0x' + address, start)
    end = text.index('\n}', marker) + 2
    if (text[start:marker].count('};') != int(bool(descriptor)) or text[start:marker].count('// @fnv') or
            name + '(' not in text[marker:end] or (descriptor or 'PackedPixelChannelLayout') not in text[marker:end]):
        raise ValueError('Unexpected converter definition: ' + name)
    return text[:start] + replacement + text[end:]


def pixel_converters(text, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/niimageconverter.cpp':
        start = text.index('struct Fmt\n{')
        end = text.index('void __cdecl BuildFullPath(void);', start)
        if text[start:end].count('// @fnv') != 2 or '00a76d70' not in text[start:end] or '00a76e90' not in text[start:end]:
            raise ValueError('Unexpected 16-bit converter pair')
        return text[:start] + '#include "fnv_pixel_remap.inl"\n\n' + text[end:]
    if path != 'src/staging/blk_00a60000_o2.cpp':
        return text
    text = replace_converter(text, '00a77110', 'NiDevImageConverter_ConvertRGBA32To24',
                             'FUN_00a77110_info', '')
    for address, name, descriptor in (
        ('00a76ea0', 'ConvertPixelsTo16Bit', 'PixelConvertFormat'),
        ('00a76f80', 'ConvertRGBToFormat', None),
        ('00a77040', 'ConvertRGBAToPacked', None),
        ('00a771d0', 'Runtime_PackRgbaPixelsByFormat', None),
        ('00a772b0', 'UnpackPixels', 'BitPackLayout'),
        ('00a77330', 'ConvertPixelsToBytes', 'FnvPixelFormat'),
        ('00a773d0', 'NiDevImageConverter_Convert16NoAlphaToRGBA32', 'NiPixelChannelsA773'),
        ('00a77510', 'ConvertPixelsToRgb', 'NiPixelChannelsA77'),
        ('00a77590', 'ConvertPixelFormat', 'PackedPixelChannelLayout'),
        ('00a77630', 'ConvertPackedPixelsToRGBA', 'PixelChannels'),
    ):
        text = replace_converter(text, address, name, descriptor,
                                 '#include "fnv_pixel_packed.inl"' if address == '00a772b0' else '')
    text = block(text, '// Convert a 16-bit-per-pixel surface into 32-bit RGBA.',
                 'namespace fnv_00a77460 {', '')
    text = block(text, 'namespace fnv_00a77460 {', '}  // namespace fnv_00a77460', '')
    text = edit(text, '}  // namespace fnv_00a77460', '')
    for address, kind, descriptor in (
        ('00a77740', 'BUMPLUMA32To16', 'A77740Format'),
        ('00a77800', 'BUMP16To32', 'S_00a77800_Layout'),
        ('00a776b0', 'BUMPLUMA32To32', 'NiPixelChannelsA776'),
        ('00a77880', 'BUMP16To16', 'BitPackDesc'),
    ):
        text = replace_converter(text, address, 'NiDevImageConverter_Convert' + kind, descriptor,
                                 '#include "fnv_pixel_bump.inl"' if address == '00a77740' else '')
    return text
