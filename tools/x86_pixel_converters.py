"""Bind the PC conversion callbacks to NiDevImageConverter's shared layout."""


def replace_converter(text, address, name, descriptor, replacement):
    # The staging file also holds unrelated functions. Verify each boundary.
    start = text.index('struct ' + descriptor + '\n{')
    marker = text.index('// @fnv 0x' + address, start)
    end = text.index('\n}', marker) + 2
    if (text[start:marker].count('};') != 1 or text[start:marker].count('// @fnv') or
            name + '(' not in text[marker:end] or descriptor not in text[marker:end]):
        raise ValueError('Unexpected converter definition: ' + name)
    return text[:start] + replacement + text[end:]


def pixel_converters(text, path):
    if path != 'src/staging/blk_00a60000_o2.cpp':
        return text
    for address, kind, descriptor in (
        ('00a77740', 'BUMPLUMA32To16', 'A77740Format'),
        ('00a77800', 'BUMP16To32', 'S_00a77800_Layout'),
        ('00a776b0', 'BUMPLUMA32To32', 'NiPixelChannelsA776'),
        ('00a77880', 'BUMP16To16', 'BitPackDesc'),
    ):
        text = replace_converter(text, address, 'NiDevImageConverter_Convert' + kind, descriptor,
                                 '#include "fnv_pixel_bump.inl"' if address == '00a77740' else '')
    return text
