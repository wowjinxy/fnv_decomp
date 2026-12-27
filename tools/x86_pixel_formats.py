"""Win32 views of the Gamebryo pixel descriptors at 011AA180..011AA32B."""
import re

from x86_doors import edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
USERS = {
    'src/bsshader/bsshadermanager_nogf_variant.cpp',
    'src/fallout/misc/saveload/bgssaveloadheader.cpp',
    'src/fallout_shared/facegen/bsfacegenmanager.cpp',
    'src/fallout_shared/region system/tesregiondatalandscape.cpp',
    'src/fallout_shared/speedtree/bstreemanager.cpp',
    MAIN + 'niddsreader.cpp', MAIN + 'nidevimageconverter.cpp',
    MAIN + 'nifixedstring_h_unit.cpp', MAIN + 'nipixelformat.cpp',
    'src/staging/blk_00640000_o2_od_oy_noo2_variant.cpp',
    'src/staging/blk_00a80000_o2.cpp',
    'src/staging/blk_00a80000_o2_noehsc_variant.cpp',
}
NAMES = {
    'DAT_011aa180': 'Pal4', 'DAT_011aa1c8': 'Pal4Alpha',
    'DAT_011aa210': 'Pal8', 'DAT_011aa258': 'Pal8Alpha',
    'DAT_011aa2a0': 'Rgba32', 'DAT_011aa2e8': 'Rgb24',
    'kPAL8': 'Pal8', 'kPALA8': 'Pal8Alpha',
    'kBGRA32': 'Rgba32', 'kBGR888': 'Rgb24',
    'gNiPoint3StartupSrc': 'Rgba32', 'SOURCE_FORMAT_RGB': 'Rgba32',
    'kScreenshotPixelFormat': 'Rgb24',
}


def pixel_formats(text, path):
    if path == 'include/NiPixelFormat.h':
        return edit(text, '    NiPixelFormat() throw();', '''    NiPixelFormat() throw();
    constexpr NiPixelFormat(Format fmt, unsigned char bpp, NiComponentSpec c0,
                            NiComponentSpec c1, NiComponentSpec c2, NiComponentSpec c3) noexcept
        : m_uiObjectFlags(1), m_ucBitsPerPixel(bpp), unk02(0), m_eFormat(fmt),
          m_eTiling(TILE_NONE), m_uiRendererHint(0xffffffffu), m_uiExtraData(0),
          m_akComponents{c0, c1, c2, c3} {}''')
    if path in (MAIN + 'nidevimageconverter_decls.h', MAIN + 'nifixedstring_facegen.h'):
        text = edit(text, 'struct NiPoint3StartupTable;\nextern NiPoint3StartupTable gNiPoint3StartupSrc;\n', '')
        if path.endswith('converter_decls.h'):
            text = edit(text, '#define SOURCE_FORMAT_RGB reinterpret_cast<const NiPixelFormat&>(gNiPoint3StartupSrc)\n', '')
    elif path not in USERS and path != MAIN + 'nifixedstring.inl':
        return text
    for old, new in NAMES.items():
        if old in text:
            text = text.replace(f'extern const NiPixelFormat {old};\n', '')
            text = re.sub(rf'\b{old}\b', 'FnvPixel::' + new, text)
    return ('#include "fnv_pixel_formats.h"\n' if path in USERS else '') + text
